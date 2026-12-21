"""Generate low-poly GLB models for the Aviassembly browser game."""

from __future__ import annotations

import json
import math
import struct
from pathlib import Path

OUT = Path(__file__).resolve().parents[1] / "web" / "models"


class Mesh:
    def __init__(self, material: str):
        self.material = material
        self.positions: list[float] = []
        self.normals: list[float] = []
        self.indices: list[int] = []

    def tri(self, a, b, c):
        ax, ay, az = a
        bx, by, bz = b
        cx, cy, cz = c
        ux, uy, uz = bx - ax, by - ay, bz - az
        vx, vy, vz = cx - ax, cy - ay, cz - az
        nx = uy * vz - uz * vy
        ny = uz * vx - ux * vz
        nz = ux * vy - uy * vx
        length = math.sqrt(nx * nx + ny * ny + nz * nz) or 1.0
        nx, ny, nz = nx / length, ny / length, nz / length
        base = len(self.positions) // 3
        for p in (a, b, c):
            self.positions.extend(p)
            self.normals.extend((nx, ny, nz))
        self.indices.extend((base, base + 1, base + 2))

    def quad(self, a, b, c, d):
        self.tri(a, b, c)
        self.tri(a, c, d)


def box(mesh: Mesh, cx, cy, cz, sx, sy, sz):
    x0, x1 = cx - sx / 2, cx + sx / 2
    y0, y1 = cy - sy / 2, cy + sy / 2
    z0, z1 = cz - sz / 2, cz + sz / 2
    p = [
        (x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
        (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1),
    ]
    mesh.quad(p[0], p[1], p[2], p[3])
    mesh.quad(p[5], p[4], p[7], p[6])
    mesh.quad(p[4], p[0], p[3], p[7])
    mesh.quad(p[1], p[5], p[6], p[2])
    mesh.quad(p[3], p[2], p[6], p[7])
    mesh.quad(p[4], p[5], p[1], p[0])


def cylinder(mesh: Mesh, cx, cy, cz, radius, length, axis="x", segments=16, radius2=None):
    r2 = radius if radius2 is None else radius2
    rings = []
    for i, r in ((-0.5, radius), (0.5, r2)):
        ring = []
        for s in range(segments):
            ang = (s / segments) * math.tau
            ca, sa = math.cos(ang), math.sin(ang)
            if axis == "x":
                ring.append((cx + i * length, cy + ca * r, cz + sa * r))
            elif axis == "y":
                ring.append((cx + ca * r, cy + i * length, cz + sa * r))
            else:
                ring.append((cx + ca * r, cy + sa * r, cz + i * length))
        rings.append(ring)
    for s in range(segments):
        n = (s + 1) % segments
        mesh.quad(rings[0][s], rings[0][n], rings[1][n], rings[1][s])
    c0 = (cx, cy, cz) if axis != "x" else (cx - length / 2, cy, cz)
    c1 = (cx, cy, cz) if axis != "x" else (cx + length / 2, cy, cz)
    if axis == "y":
        c0 = (cx, cy - length / 2, cz)
        c1 = (cx, cy + length / 2, cz)
    if axis == "z":
        c0 = (cx, cy, cz - length / 2)
        c1 = (cx, cy, cz + length / 2)
    for s in range(segments):
        n = (s + 1) % segments
        mesh.tri(c0, rings[0][n], rings[0][s])
        mesh.tri(c1, rings[1][s], rings[1][n])


def cone(mesh: Mesh, cx, cy, cz, radius, height, segments=10):
    tip = (cx, cy + height, cz)
    ring = []
    for s in range(segments):
        ang = (s / segments) * math.tau
        ring.append((cx + math.cos(ang) * radius, cy, cz + math.sin(ang) * radius))
    base = (cx, cy, cz)
    for s in range(segments):
        n = (s + 1) % segments
        mesh.tri(tip, ring[s], ring[n])
        mesh.tri(base, ring[n], ring[s])


def wing(mesh: Mesh, span, chord, thickness, taper=0.62):
    # Span along Z, chord along X, thickness along Y. Root at z=0, tip at +span or centered.
    z0, z1 = -span / 2, span / 2
    def section(z, scale):
        c = chord * scale
        t = thickness * scale
        return [
            (-c * 0.45, 0.0, z),
            (c * 0.15, t * 0.55, z),
            (c * 0.5, 0.0, z),
            (c * 0.1, -t * 0.35, z),
        ]
    thickness = thickness * 1.7
    root = section(z0, 1.0)
    tip = section(z1, taper)
    for i in range(4):
        j = (i + 1) % 4
        mesh.quad(root[i], root[j], tip[j], tip[i])
    mesh.quad(root[0], root[3], root[2], root[1])
    mesh.quad(tip[0], tip[1], tip[2], tip[3])


def lathe_x(mesh: Mesh, profile, segments=16):
    rings = []
    for x, r in profile:
        ring = []
        for s in range(segments):
            ang = (s / segments) * math.tau
            ring.append((x, math.cos(ang) * r, math.sin(ang) * r))
        rings.append(ring)
    for i in range(len(rings) - 1):
        for s in range(segments):
            n = (s + 1) % segments
            mesh.quad(rings[i][s], rings[i][n], rings[i + 1][n], rings[i + 1][s])
    if profile[0][1] > 0.001:
        center = (profile[0][0], 0.0, 0.0)
        for s in range(segments):
            n = (s + 1) % segments
            mesh.tri(center, rings[0][n], rings[0][s])
    if profile[-1][1] > 0.001:
        center = (profile[-1][0], 0.0, 0.0)
        for s in range(segments):
            n = (s + 1) % segments
            mesh.tri(center, rings[-1][s], rings[-1][n])


def write_glb(path: Path, parts: list[tuple[str, Mesh, tuple | None]]):
    materials = []
    mat_index = {}
    meshes_json = []
    nodes = []
    accessors = []
    views = []
    blob = bytearray()

    def align():
        while len(blob) % 4:
            blob.append(0)

    def add_view(data: bytes, target: int):
        align()
        offset = len(blob)
        blob.extend(data)
        views.append({"buffer": 0, "byteOffset": offset, "byteLength": len(data), "target": target})
        return len(views) - 1

    for name, mesh, translation in parts:
        if mesh.material not in mat_index:
            color = {
                "paint": [0.86, 0.84, 0.78, 1],
                "glass": [0.35, 0.68, 0.86, 0.82],
                "metal": [0.55, 0.58, 0.62, 1],
                "paintmetal": [0.42, 0.44, 0.48, 1],
                "dark": [0.08, 0.08, 0.09, 1],
                "door": [0.45, 0.32, 0.22, 1],
                "rubber": [0.07, 0.07, 0.07, 1],
                "wood": [0.42, 0.28, 0.18, 1],
                "leaf": [0.22, 0.42, 0.24, 1],
                "wall": [0.78, 0.74, 0.66, 1],
                "roof": [0.55, 0.24, 0.18, 1],
                "glassblue": [0.42, 0.66, 0.76, 1],
            }[mesh.material]
            mat_index[mesh.material] = len(materials)
            materials.append({
                "name": mesh.material,
                "pbrMetallicRoughness": {
                    "baseColorFactor": color,
                    "metallicFactor": 0.55 if mesh.material in ("metal", "paintmetal") else 0.05,
                    "roughnessFactor": 0.28 if mesh.material == "glass" else 0.38 if mesh.material == "paintmetal" else 0.62,
                },
                "alphaMode": "BLEND" if mesh.material == "glass" else "OPAQUE",
                "doubleSided": True,
            })
        pos = struct.pack("<" + "f" * len(mesh.positions), *mesh.positions)
        nrm = struct.pack("<" + "f" * len(mesh.normals), *mesh.normals)
        idx = struct.pack("<" + "H" * len(mesh.indices), *mesh.indices)
        pv = add_view(pos, 34962)
        nv = add_view(nrm, 34962)
        iv = add_view(idx, 34963)
        xs = mesh.positions[0::3]
        ys = mesh.positions[1::3]
        zs = mesh.positions[2::3]
        accessors.append({"bufferView": pv, "componentType": 5126, "count": len(mesh.positions) // 3, "type": "VEC3", "min": [min(xs), min(ys), min(zs)], "max": [max(xs), max(ys), max(zs)]})
        accessors.append({"bufferView": nv, "componentType": 5126, "count": len(mesh.normals) // 3, "type": "VEC3"})
        accessors.append({"bufferView": iv, "componentType": 5123, "count": len(mesh.indices), "type": "SCALAR"})
        meshes_json.append({
            "name": name,
            "primitives": [{
                "attributes": {"POSITION": len(accessors) - 3, "NORMAL": len(accessors) - 2},
                "indices": len(accessors) - 1,
                "material": mat_index[mesh.material],
            }],
        })
        node = {"name": name, "mesh": len(meshes_json) - 1}
        if translation:
            node["translation"] = list(translation)
        nodes.append(node)

    # Parent propeller under the first node when present.
    scene_nodes = list(range(len(nodes)))
    prop = next((i for i, n in enumerate(nodes) if n["name"] == "propeller"), None)
    if prop is not None:
        nodes[0].setdefault("children", []).append(prop)
        scene_nodes = [i for i in scene_nodes if i != prop]

    gltf = {
        "asset": {"version": "2.0", "generator": "Aviassembly model builder"},
        "scene": 0,
        "scenes": [{"nodes": scene_nodes}],
        "nodes": nodes,
        "meshes": meshes_json,
        "materials": materials,
        "accessors": accessors,
        "bufferViews": views,
        "buffers": [{"byteLength": len(blob)}],
    }
    json_bytes = json.dumps(gltf, separators=(",", ":")).encode("utf-8")
    while len(json_bytes) % 4:
        json_bytes += b" "
    while len(blob) % 4:
        blob.append(0)
    total = 12 + 8 + len(json_bytes) + 8 + len(blob)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("wb") as fh:
        fh.write(struct.pack("<4sII", b"glTF", 2, total))
        fh.write(struct.pack("<I4s", len(json_bytes), b"JSON"))
        fh.write(json_bytes)
        fh.write(struct.pack("<I4s", len(blob), b"BIN\x00"))
        fh.write(blob)


def mesh(material):
    return Mesh(material)


def build():
    models = {}

    cockpit = mesh("paint")
    lathe_x(cockpit, [(-0.42, 0.2), (-0.24, 0.34), (0.16, 0.36), (0.34, 0.24), (0.44, 0.1)])
    glass = mesh("glass")
    lathe_x(glass, [(-0.16, 0.12), (0.0, 0.24), (0.2, 0.16)], 14)
    models["cockpit_basic"] = [("body", cockpit, None), ("canopy", glass, (0.04, 0.26, 0))]

    cargo = mesh("paint")
    lathe_x(cargo, [(-0.9, 0.22), (-0.68, 0.36), (0.48, 0.38), (0.74, 0.26), (0.92, 0.1)])
    glass2 = mesh("glass")
    lathe_x(glass2, [(-0.18, 0.12), (0.0, 0.24), (0.2, 0.16)], 14)
    models["cockpit_cargo"] = [("body", cargo, None), ("canopy", glass2, (-0.42, 0.28, 0))]

    fuse = mesh("paint")
    lathe_x(fuse, [(-0.46, 0.3), (-0.3, 0.34), (0.3, 0.34), (0.46, 0.3)])
    models["fuselage"] = [("body", fuse, None)]

    fuse2 = mesh("paint")
    lathe_x(fuse2, [(-0.95, 0.3), (-0.75, 0.35), (0.75, 0.35), (0.95, 0.3)])
    models["fuselage_long"] = [("body", fuse2, None)]

    wing_s = mesh("paint")
    wing(wing_s, 1.9, 0.72, 0.1, 0.7)
    models["wing_small"] = [("wing", wing_s, None)]

    wing_l = mesh("paint")
    wing(wing_l, 2.85, 0.86, 0.12, 0.64)
    models["wing_large"] = [("wing", wing_l, None)]

    tail = mesh("paint")
    wing(tail, 0.98, 0.4, 0.055, 0.78)
    models["tail"] = [("tail", tail, None)]

    fin = mesh("paint")
    fin.quad((-0.28, -0.15, -0.03), (0.22, -0.15, -0.03), (0.05, 0.85, -0.03), (-0.22, 0.7, -0.03))
    fin.quad((-0.28, -0.15, 0.03), (-0.22, 0.7, 0.03), (0.05, 0.85, 0.03), (0.22, -0.15, 0.03))
    fin.quad((-0.28, -0.15, -0.03), (-0.28, -0.15, 0.03), (0.22, -0.15, 0.03), (0.22, -0.15, -0.03))
    fin.quad((-0.22, 0.7, -0.03), (0.05, 0.85, -0.03), (0.05, 0.85, 0.03), (-0.22, 0.7, 0.03))
    fin.quad((0.22, -0.15, -0.03), (0.05, 0.85, -0.03), (0.05, 0.85, 0.03), (0.22, -0.15, 0.03))
    fin.quad((-0.28, -0.15, -0.03), (-0.22, 0.7, -0.03), (-0.22, 0.7, 0.03), (-0.28, -0.15, 0.03))
    models["fin"] = [("fin", fin, None)]

    def engine(kind):
        body = mesh("paintmetal")
        length = 0.72 if kind == "engine_prop" else 0.88 if kind == "engine_turbo" else 0.96
        radius = 0.23 if kind != "engine_jet" else 0.2
        cylinder(body, 0, 0, 0, radius, length, "x", 16, radius * 0.82)
        intake = mesh("dark")
        cylinder(intake, length / 2 - 0.02, 0, 0, radius * 0.72, 0.06, "x", 14, radius * 0.55)
        parts = [("nacelle", body, None), ("intake", intake, None)]
        if kind != "engine_jet":
            prop = mesh("dark")
            blade = 0.46 if kind == "engine_prop" else 0.56
            # Two tapered blades in the YZ plane, spun around X by the game.
            prop.quad((0.0, 0.06, -0.035), (0.0, blade, -0.02), (0.0, blade, 0.02), (0.0, 0.06, 0.035))
            prop.quad((0.0, -0.06, 0.035), (0.0, -blade, 0.02), (0.0, -blade, -0.02), (0.0, -0.06, -0.035))
            prop.quad((0.02, 0.06, -0.03), (0.02, 0.06, 0.03), (0.02, blade, 0.018), (0.02, blade, -0.018))
            prop.quad((-0.02, 0.06, 0.03), (-0.02, 0.06, -0.03), (-0.02, blade, -0.018), (-0.02, blade, 0.018))
            prop.quad((0.02, -0.06, 0.03), (0.02, -0.06, -0.03), (0.02, -blade, -0.018), (0.02, -blade, 0.018))
            prop.quad((-0.02, -0.06, -0.03), (-0.02, -0.06, 0.03), (-0.02, -blade, 0.018), (-0.02, -blade, -0.018))
            hub = mesh("metal")
            cylinder(hub, 0, 0, 0, 0.065, 0.08, "x", 10)
            parts.append(("propeller", prop, (length / 2 + 0.05, 0, 0)))
            parts.append(("hub", hub, (length / 2 + 0.03, 0, 0)))
        else:
            nozzle = mesh("dark")
            cylinder(nozzle, -length / 2 - 0.05, 0, 0, 0.13, 0.14, "x", 12, 0.18)
            parts.append(("nozzle", nozzle, None))
        return parts

    models["engine_prop"] = engine("engine_prop")
    models["engine_turbo"] = engine("engine_turbo")
    models["engine_jet"] = engine("engine_jet")

    fuel = mesh("paint")
    cylinder(fuel, 0, 0, 0, 0.22, 0.7, "x", 14)
    models["fuel_small"] = [("tank", fuel, None)]
    fuel2 = mesh("paint")
    cylinder(fuel2, 0, 0, 0, 0.24, 1.5, "x", 14)
    models["fuel_large"] = [("tank", fuel2, None)]

    bay = mesh("paint")
    box(bay, 0, 0, 0, 0.9, 0.55, 0.78)
    door = mesh("dark")
    box(door, 0, -0.02, 0.4, 0.7, 0.38, 0.03)
    models["cargo_bay"] = [("bay", bay, None), ("door", door, None)]

    def gear(retract):
        strut = mesh("metal")
        cylinder(strut, 0, 0.02, 0, 0.035, 0.42 if not retract else 0.34, "y", 8)
        tire = mesh("rubber")
        cylinder(tire, 0, -0.22, 0, 0.2, 0.12, "z", 16)
        hub = mesh("metal")
        cylinder(hub, 0, -0.22, 0, 0.08, 0.13, "z", 10)
        return [("strut", strut, None), ("tire", tire, None), ("hub", hub, None)]

    models["wheel"] = gear(False)
    models["wheel_retract"] = gear(True)

    pontoon = mesh("paint")
    lathe_x(pontoon, [(-0.95, 0.08), (-0.7, 0.18), (0.55, 0.2), (0.95, 0.06)])
    models["pontoon"] = [("hull", pontoon, None)]

    cam = mesh("dark")
    box(cam, 0, 0, 0, 0.22, 0.16, 0.16)
    lens = mesh("glass")
    cylinder(lens, 0.14, 0, 0, 0.06, 0.08, "x", 10)
    models["camera"] = [("body", cam, None), ("lens", lens, None)]

    hangar_wall = mesh("wall")
    box(hangar_wall, 0, 4.2, 0, 22, 8.4, 14)
    roof = mesh("roof")
    # Simple gable from two slabs.
    roof.quad((-11.4, 8.2, -7.4), (11.4, 8.2, -7.4), (11.4, 11.4, 0), (-11.4, 11.4, 0))
    roof.quad((11.4, 8.2, 7.4), (-11.4, 8.2, 7.4), (-11.4, 11.4, 0), (11.4, 11.4, 0))
    roof.tri((-11.4, 8.2, -7.4), (-11.4, 11.4, 0), (-11.4, 8.2, 7.4))
    roof.tri((11.4, 8.2, 7.4), (11.4, 11.4, 0), (11.4, 8.2, -7.4))
    door = mesh("door")
    box(door, 0, 2.6, 7.05, 8, 5.2, 0.12)
    frame = mesh("wall")
    box(frame, 0, 5.35, 7.12, 8.6, 0.28, 0.18)
    box(frame, -4.2, 2.6, 7.12, 0.28, 5.5, 0.18)
    box(frame, 4.2, 2.6, 7.12, 0.28, 5.5, 0.18)
    models["hangar"] = [("walls", hangar_wall, None), ("roof", roof, None), ("door", door, None), ("frame", frame, None)]

    shaft = mesh("wall")
    cylinder(shaft, 0, 6, 0, 1.5, 12, "y", 12, 1.2)
    cab = mesh("glassblue")
    box(cab, 0, 12.6, 0, 4.6, 2.2, 4.6)
    cap = mesh("roof")
    cone(cap, 0, 13.7, 0, 3.2, 1.6, 8)
    models["tower"] = [("shaft", shaft, None), ("cab", cab, None), ("cap", cap, None)]

    trunk = mesh("wood")
    cylinder(trunk, 0, 1.1, 0, 0.28, 2.2, "y", 7, 0.2)
    crown = mesh("leaf")
    cone(crown, 0, 1.8, 0, 1.5, 2.4, 8)
    cone(crown, 0, 3.1, 0, 1.15, 2.1, 8)
    models["tree"] = [("trunk", trunk, None), ("crown", crown, None)]

    for name, parts in models.items():
        write_glb(OUT / f"{name}.glb", parts)
        print(name, (OUT / f"{name}.glb").stat().st_size)


if __name__ == "__main__":
    build()
