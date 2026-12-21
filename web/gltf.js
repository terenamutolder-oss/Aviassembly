(() => {
  function readAccessor(gltf, bin, index) {
    const acc = gltf.accessors[index];
    const view = gltf.bufferViews[acc.bufferView];
    const offset = (view.byteOffset || 0) + (acc.byteOffset || 0);
    const comps = { SCALAR: 1, VEC2: 2, VEC3: 3, VEC4: 4 }[acc.type];
    const count = acc.count * comps;
    if (acc.componentType === 5126) return new Float32Array(bin, offset, count);
    if (acc.componentType === 5123) return new Uint16Array(bin, offset, count);
    if (acc.componentType === 5125) return new Uint32Array(bin, offset, count);
    throw new Error("Unsupported accessor");
  }

  async function loadGlb(url) {
    const buffer = await fetch(url).then((r) => {
      if (!r.ok) throw new Error("Missing model " + url);
      return r.arrayBuffer();
    });
    const view = new DataView(buffer);
    if (view.getUint32(0, true) !== 0x46546c67) throw new Error("Not a GLB");
    let offset = 12;
    let json = null;
    let bin = null;
    while (offset < buffer.byteLength) {
      const length = view.getUint32(offset, true);
      const type = view.getUint32(offset + 4, true);
      const start = offset + 8;
      if (type === 0x4e4f534a) json = JSON.parse(new TextDecoder().decode(new Uint8Array(buffer, start, length)));
      if (type === 0x004e4942) bin = buffer.slice(start, start + length);
      offset = start + length;
    }
    const group = new THREE.Group();
    const nodes = json.nodes || [];
    const made = nodes.map((node) => {
      const obj = new THREE.Group();
      obj.name = node.name || "";
      if (node.translation) obj.position.fromArray(node.translation);
      if (node.mesh !== undefined) {
        const prim = json.meshes[node.mesh].primitives[0];
        const geo = new THREE.BufferGeometry();
        geo.setAttribute("position", new THREE.BufferAttribute(readAccessor(json, bin, prim.attributes.POSITION).slice(), 3));
        if (prim.attributes.NORMAL !== undefined) {
          geo.setAttribute("normal", new THREE.BufferAttribute(readAccessor(json, bin, prim.attributes.NORMAL).slice(), 3));
        } else {
          geo.computeVertexNormals();
        }
        if (prim.indices !== undefined) geo.setIndex(new THREE.BufferAttribute(readAccessor(json, bin, prim.indices).slice(), 1));
        const matDef = json.materials[prim.material] || {};
        const color = (matDef.pbrMetallicRoughness && matDef.pbrMetallicRoughness.baseColorFactor) || [1, 1, 1, 1];
        const material = new THREE.MeshStandardMaterial({
          color: new THREE.Color(color[0], color[1], color[2]),
          metalness: (matDef.pbrMetallicRoughness && matDef.pbrMetallicRoughness.metallicFactor) || 0.05,
          roughness: (matDef.pbrMetallicRoughness && matDef.pbrMetallicRoughness.roughnessFactor) || 0.6,
          transparent: matDef.alphaMode === "BLEND",
          opacity: color[3] == null ? 1 : color[3],
          side: THREE.DoubleSide,
        });
        material.name = matDef.name || "";
        const mesh = new THREE.Mesh(geo, material);
        mesh.name = node.name || "";
        mesh.castShadow = true;
        mesh.receiveShadow = true;
        obj.add(mesh);
      }
      return obj;
    });
    nodes.forEach((node, i) => {
      (node.children || []).forEach((child) => made[i].add(made[child]));
    });
    (json.scenes[0].nodes || []).forEach((i) => group.add(made[i]));
    return group;
  }

  window.AviModels = { loadGlb };
})();
