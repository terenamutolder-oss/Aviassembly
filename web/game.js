(() => {
  const PARTS = [
    { id: "cockpit_basic", name: "Basic Cockpit", kind: "cockpit", tier: 0, cost: 0, mass: 90, size: [1, 1, 1], color: 0xc5d2e0, cargo: 50 },
    { id: "cockpit_cargo", name: "Cargo Cockpit", kind: "cockpit", tier: 1, cost: 450, mass: 120, size: [2, 1, 1], color: 0x8ea0b4, cargo: 120 },
    { id: "fuselage", name: "Fuselage", kind: "fuselage", tier: 0, cost: 40, mass: 35, size: [1, 1, 1], color: 0xd2c8ae },
    { id: "fuselage_long", name: "Long Fuselage", kind: "fuselage", tier: 1, cost: 110, mass: 55, size: [2, 1, 1], color: 0xc8bea4 },
    { id: "wing_small", name: "Small Wing", kind: "wing", tier: 0, cost: 80, mass: 22, size: [1, 2, 1], color: 0xeeeff2, area: 5.5 },
    { id: "wing_large", name: "Large Wing", kind: "wing", tier: 1, cost: 220, mass: 40, size: [1, 3, 1], color: 0xdde2e8, area: 11 },
    { id: "tail", name: "Tail Plane", kind: "tail", tier: 0, cost: 55, mass: 14, size: [1, 1, 1], color: 0xd24a3c, area: 1.4 },
    { id: "fin", name: "Tail Fin", kind: "fin", tier: 0, cost: 45, mass: 10, size: [1, 1, 1], color: 0xc43c32, area: 0.6 },
    { id: "engine_prop", name: "Propeller Engine", kind: "engine", tier: 0, cost: 160, mass: 70, size: [1, 1, 1], color: 0x333338, thrust: 9200, burn: 0.55, optimal: 32 },
    { id: "engine_turbo", name: "Turboprop", kind: "engine", tier: 1, cost: 520, mass: 95, size: [1, 1, 1], color: 0x484c54, thrust: 15000, burn: 0.9, optimal: 55 },
    { id: "engine_jet", name: "Turbojet", kind: "engine", tier: 2, cost: 1400, mass: 130, size: [1, 1, 1], color: 0x737a84, thrust: 24000, burn: 1.8, optimal: 90, afterburner: true },
    { id: "fuel_small", name: "Fuel Tank", kind: "fuel", tier: 0, cost: 70, mass: 18, size: [1, 1, 1], color: 0xd8b226, fuel: 45 },
    { id: "fuel_large", name: "Long Range Tank", kind: "fuel", tier: 1, cost: 190, mass: 30, size: [2, 1, 1], color: 0xcc9e1e, fuel: 110 },
    { id: "cargo_bay", name: "Cargo Bay", kind: "cargo", tier: 0, cost: 130, mass: 28, size: [1, 1, 1], color: 0x735233, cargo: 90 },
    { id: "wheel", name: "Wheel", kind: "gear", tier: 0, cost: 35, mass: 12, size: [1, 1, 1], color: 0x141414, friction: 0.7 },
    { id: "wheel_retract", name: "Retractable Gear", kind: "gear", tier: 1, cost: 170, mass: 16, size: [1, 1, 1], color: 0x202024, friction: 0.85, retract: true },
    { id: "pontoon", name: "Pontoon", kind: "pontoon", tier: 2, cost: 260, mass: 26, size: [2, 1, 1], color: 0x3373b2 },
    { id: "camera", name: "Camera", kind: "utility", tier: 1, cost: 90, mass: 4, size: [1, 1, 1], color: 0x1a1a1e },
  ];

  const AIRPORTS = [
    { id: "home", name: "Meadow Field", x: 0, z: 0, r: 220, h: 8, color: 0x4f8a45, sand: 0xd8c48a, trees: 0x2d5a32 },
    { id: "pine", name: "Pine Island", x: 900, z: -350, r: 180, h: 10, color: 0x2f6840, sand: 0xcbb98a, trees: 0x1d4328 },
    { id: "mesa", name: "Red Mesa", x: 400, z: 1100, r: 200, h: 12, color: 0xa45a34, sand: 0xd2a06a, trees: 0x6d4328 },
    { id: "frost", name: "Frost Harbor", x: -1200, z: -800, r: 170, h: 9, color: 0xd5dee6, sand: 0xe7eef2, trees: 0x8aa0aa },
    { id: "coral", name: "Coral Atoll", x: 1500, z: 700, r: 150, h: 6, color: 0xd2c27a, sand: 0xf0e2b0, trees: 0x3f8a62 },
  ];

  const canvas = document.getElementById("view");
  const renderer = new THREE.WebGLRenderer({ canvas, antialias: true });
  renderer.setPixelRatio(Math.min(devicePixelRatio, 2));
  renderer.shadowMap.enabled = true;
  renderer.shadowMap.type = THREE.PCFSoftShadowMap;
  renderer.outputEncoding = THREE.sRGBEncoding;
  renderer.toneMapping = THREE.ACESFilmicToneMapping;
  renderer.toneMappingExposure = 1.05;

  const scene = new THREE.Scene();
  scene.fog = new THREE.Fog(0x9ec8e6, 280, 2400);
  const camera = new THREE.PerspectiveCamera(58, 1, 0.1, 7000);

  const hemi = new THREE.HemisphereLight(0xe7f4ff, 0x6d7d52, 0.72);
  const sun = new THREE.DirectionalLight(0xfff1d2, 1.35);
  sun.position.set(180, 260, 90);
  sun.castShadow = true;
  sun.shadow.mapSize.set(1024, 1024);
  sun.shadow.camera.near = 10;
  sun.shadow.camera.far = 700;
  sun.shadow.camera.left = -180;
  sun.shadow.camera.right = 180;
  sun.shadow.camera.top = 180;
  sun.shadow.camera.bottom = -180;
  scene.add(hemi, sun);

  const sky = new THREE.Mesh(
    new THREE.SphereGeometry(4200, 32, 20),
    new THREE.ShaderMaterial({
      side: THREE.BackSide,
      depthWrite: false,
      uniforms: {
        top: { value: new THREE.Color(0x4f94d4) },
        horizon: { value: new THREE.Color(0xd7ecf8) },
        bottom: { value: new THREE.Color(0x8eb7c8) },
      },
      vertexShader: "varying vec3 vPos; void main(){ vPos = position; gl_Position = projectionMatrix * modelViewMatrix * vec4(position,1.0); }",
      fragmentShader: "varying vec3 vPos; uniform vec3 top; uniform vec3 horizon; uniform vec3 bottom; void main(){ float h = normalize(vPos).y; vec3 col = h > 0.0 ? mix(horizon, top, pow(h, 0.65)) : mix(horizon, bottom, pow(-h, 0.45)); gl_FragColor = vec4(col, 1.0); }",
    })
  );
  scene.add(sky);

  const oceanMat = new THREE.ShaderMaterial({
    uniforms: { uTime: { value: 0 } },
    vertexShader: "uniform float uTime; varying float vWave; varying vec2 vUv; void main(){ vUv = uv; vec3 p = position; float w = sin(p.x * 0.035 + uTime * 0.8) * 0.35 + cos(p.y * 0.028 + uTime * 0.6) * 0.28; p.z += w; vWave = w; gl_Position = projectionMatrix * modelViewMatrix * vec4(p, 1.0); }",
    fragmentShader: "uniform float uTime; varying float vWave; varying vec2 vUv; void main(){ float foam = smoothstep(0.28, 0.55, vWave); vec3 deep = vec3(0.04, 0.22, 0.38); vec3 shallow = vec3(0.12, 0.46, 0.58); vec3 col = mix(deep, shallow, 0.45 + vWave); col += foam * 0.18; gl_FragColor = vec4(col, 1.0); }",
  });
  const ocean = new THREE.Mesh(new THREE.PlaneGeometry(7000, 7000, 80, 80), oceanMat);
  ocean.rotation.x = -Math.PI / 2;
  ocean.position.y = 0.05;
  scene.add(ocean);

  const clouds = new THREE.Group();
  for (let i = 0; i < 18; i++) {
    const puff = new THREE.Group();
    for (let k = 0; k < 4; k++) {
      const ball = new THREE.Mesh(new THREE.SphereGeometry(10 + (k % 3) * 4, 10, 8), new THREE.MeshBasicMaterial({ color: 0xffffff, transparent: true, opacity: 0.9 }));
      ball.position.set(k * 9 - 12, (k % 2) * 3, (k - 1.5) * 5);
      puff.add(ball);
    }
    puff.position.set((i % 6) * 280 - 700, 90 + (i % 4) * 12, Math.floor(i / 6) * 320 - 280);
    clouds.add(puff);
  }
  scene.add(clouds);

  const modelCache = {};
  const scenery = [];

  function addTree(x, y, z, color, scale) {
    const tree = new THREE.Group();
    const trunk = new THREE.Mesh(new THREE.CylinderGeometry(0.25 * scale, 0.35 * scale, 2.2 * scale, 6), new THREE.MeshLambertMaterial({ color: 0x6a4630 }));
    trunk.position.y = 1.1 * scale;
    const crown = new THREE.Mesh(new THREE.ConeGeometry(1.5 * scale, 3.4 * scale, 7), new THREE.MeshLambertMaterial({ color }));
    crown.position.y = 3.2 * scale;
    trunk.castShadow = crown.castShadow = true;
    tree.add(trunk, crown);
    tree.position.set(x, y, z);
    tree.userData = { kind: "tree", color, scale };
    scene.add(tree);
    scenery.push(tree);
  }

  for (const a of AIRPORTS) {
    const beach = new THREE.Mesh(new THREE.CylinderGeometry(a.r + 10, a.r + 16, 1.4, 36), new THREE.MeshLambertMaterial({ color: a.sand }));
    beach.position.set(a.x, 0.5, a.z);
    beach.receiveShadow = true;
    const island = new THREE.Mesh(new THREE.CylinderGeometry(a.r, a.r * 0.94, a.h, 36), new THREE.MeshLambertMaterial({ color: a.color }));
    island.position.set(a.x, a.h / 2, a.z);
    island.receiveShadow = true;
    island.castShadow = true;
    const runway = new THREE.Mesh(new THREE.BoxGeometry(180, 0.28, 16), new THREE.MeshLambertMaterial({ color: 0x2a2d33 }));
    runway.position.set(a.x, a.h + 0.16, a.z);
    runway.receiveShadow = true;
    scene.add(beach, island, runway);
    for (let s = -4; s <= 4; s++) {
      const stripe = new THREE.Mesh(new THREE.BoxGeometry(8, 0.06, 0.7), new THREE.MeshLambertMaterial({ color: 0xf2f0e6 }));
      stripe.position.set(a.x + s * 16, a.h + 0.32, a.z);
      scene.add(stripe);
    }
    const tower = new THREE.Group();
    tower.position.set(a.x - 18, a.h, a.z + 26);
    tower.userData = { kind: "tower" };
    const shaft = new THREE.Mesh(new THREE.CylinderGeometry(1.4, 1.8, 12, 10), new THREE.MeshLambertMaterial({ color: 0xe8e2d4 }));
    shaft.position.y = 6;
    shaft.castShadow = true;
    const cab = new THREE.Mesh(new THREE.BoxGeometry(5, 2.2, 5), new THREE.MeshLambertMaterial({ color: 0x7eb0c8 }));
    cab.position.y = 12.4;
    tower.add(shaft, cab);
    const hangar = new THREE.Group();
    hangar.position.set(a.x + 8, a.h, a.z + 32);
    hangar.userData = { kind: "hangar" };
    const walls = new THREE.Mesh(new THREE.BoxGeometry(22, 9, 14), new THREE.MeshLambertMaterial({ color: 0xcfc6b4 }));
    walls.position.y = 4.5;
    walls.castShadow = true;
    const roof = new THREE.Mesh(new THREE.ConeGeometry(16, 4, 4), new THREE.MeshLambertMaterial({ color: 0x8d4a3a }));
    roof.position.y = 11;
    roof.rotation.y = Math.PI / 4;
    hangar.add(walls, roof);
    scene.add(tower, hangar);
    scenery.push(tower, hangar);
    for (let t = 0; t < 14; t++) {
      const ang = t * 0.9 + a.x * 0.01;
      const rad = a.r * (0.45 + (t % 5) * 0.08);
      addTree(a.x + Math.cos(ang) * rad, a.h, a.z + Math.sin(ang) * rad, a.trees, 0.8 + (t % 3) * 0.25);
    }
  }

  const fire = new THREE.Group();
  const flame = new THREE.Mesh(new THREE.ConeGeometry(6, 16, 8), new THREE.MeshLambertMaterial({ color: 0xff6a22, emissive: 0xaa2200 }));
  flame.position.y = 8;
  fire.add(flame);
  fire.position.set(520, 12, 980);
  scene.add(fire);

  const beacon = new THREE.Mesh(new THREE.CylinderGeometry(1.2, 1.2, 80, 8), new THREE.MeshBasicMaterial({ color: 0x7dffb2, transparent: true, opacity: 0.35 }));
  beacon.visible = false;
  scene.add(beacon);

  const planeGroup = new THREE.Group();
  scene.add(planeGroup);
  const props = [];
  const ghost = new THREE.Mesh(new THREE.BoxGeometry(0.92, 0.7, 0.92), new THREE.MeshLambertMaterial({ color: 0x7ad7ff, transparent: true, opacity: 0.4 }));
  ghost.visible = false;
  scene.add(ghost);

  const keys = new Set();
  const pointer = new THREE.Vector2();
  const raycaster = new THREE.Raycaster();
  const groundPlane = new THREE.Plane(new THREE.Vector3(0, 1, 0), -8);
  const saveKey = "aviassembly-save";

  let phase = "menu";
  let mode = "campaign";
  let money = 800;
  let tier = 0;
  let completed = 0;
  let autoSteer = true;
  let mirror = true;
  let yaw = 0;
  let selected = "fuselage";
  let paint = 0;
  let parts = [];
  let undo = [];
  let missions = [];
  let activeMission = null;
  let cargoKg = 0;
  let message = "Choose a mode to begin.";
  let flight = null;
  let gearDown = true;
  let paused = false;
  let orbit = { yaw: 0.95, pitch: 0.34, dist: 14 };
  let drag = null;
  const hangarOrigin = new THREE.Vector3(6, 8.2, 54);
  const paints = [0xdcd6c6, 0xd4332e, 0x2659bf, 0x268c47, 0xe6bf26, 0x1e1e22];
  const camPos = new THREE.Vector3(-30, 40, 90);
  const camLook = new THREE.Vector3(0, 8, 0);

  let audioCtx = null;
  let engineOsc = null;
  let engineGain = null;

  function partDef(id) { return PARTS.find((p) => p.id === id); }
  function creative() { return mode === "creative"; }
  function hard() { return mode === "hard"; }
  function setMessage(text) { message = text; document.getElementById("message").textContent = text; }
  function show(id, on) { document.getElementById(id).classList.toggle("hidden", !on); }

  function ensureAudio() {
    if (audioCtx) return;
    audioCtx = new (window.AudioContext || window.webkitAudioContext)();
    engineOsc = audioCtx.createOscillator();
    engineGain = audioCtx.createGain();
    engineOsc.type = "sawtooth";
    engineGain.gain.value = 0;
    engineOsc.connect(engineGain).connect(audioCtx.destination);
    engineOsc.start();
  }

  function rotatedSize(def, steps) {
    return steps % 2 === 1 ? [def.size[1], def.size[0], def.size[2]] : def.size.slice();
  }

  function cellsOf(part) {
    const def = partDef(part.id);
    const size = rotatedSize(def, part.yaw);
    const cells = [];
    for (let x = 0; x < size[0]; x++) for (let y = 0; y < size[1]; y++) for (let z = 0; z < size[2]; z++) cells.push([part.x + x, part.y + y, part.z + z]);
    return cells;
  }

  function keyOf(c) { return c.join(","); }
  function occupancy() {
    const map = new Map();
    parts.forEach((part, i) => cellsOf(part).forEach((c) => map.set(keyOf(c), i)));
    return map;
  }

  function starter() {
    parts = [];
    const add = (id, x, y, z) => parts.push({ id, x, y, z, yaw: 0, color: partDef(id).color });
    add("cockpit_basic", 3, 0, 1);
    add("engine_prop", 4, 0, 1);
    add("fuselage", 2, 0, 1);
    add("fuselage", 1, 0, 1);
    add("fuselage", 0, 0, 1);
    add("wing_small", 1, 1, 1);
    add("wing_small", 1, -2, 1);
    add("tail", -1, 0, 1);
    add("fin", -1, 0, 2);
    add("fuel_small", 2, 0, 0);
    add("wheel", 2, 1, 0);
    add("wheel", 2, -1, 0);
    add("wheel", 0, 0, 0);
  }

  function stats(fuel, cargo) {
    const s = { mass: 0, area: 0, thrust: 0, fuel: 0, burn: 0, cargo: 0, wheels: 0, pontoons: 0, engines: 0, cockpits: 0, friction: 0, retract: false, afterburner: false, optimal: 0, control: 0 };
    for (const part of parts) {
      const d = partDef(part.id);
      s.mass += d.mass;
      s.area += d.area || 0;
      s.thrust += d.thrust || 0;
      s.fuel += d.fuel || 0;
      s.burn += d.burn || 0;
      s.cargo += d.cargo || 0;
      if (d.kind === "gear") { s.wheels += 1; s.friction += d.friction || 0.6; s.retract = s.retract || !!d.retract; }
      if (d.kind === "pontoon") s.pontoons += 1;
      if (d.kind === "engine") { s.engines += 1; s.optimal += d.optimal || 30; s.afterburner = s.afterburner || !!d.afterburner; }
      if (d.kind === "cockpit") s.cockpits += 1;
      if (d.kind === "wing" || d.kind === "tail" || d.kind === "fin") s.control += Math.max(0.4, d.area || 0.4);
    }
    s.friction = s.wheels ? s.friction / s.wheels : 0.4;
    s.optimal = s.engines ? s.optimal / s.engines : 30;
    s.total = s.mass + Math.max(0, Math.min(fuel, s.fuel)) * 0.72 + cargo;
    const weight = s.total * 9.81;
    s.stall = s.area > 0.1 ? Math.sqrt((2 * weight) / (1.225 * s.area * 1.35)) : 999;
    const cruise = Math.max(s.optimal, s.stall + 8);
    s.range = (cruise * (s.fuel / (Math.max(s.burn, 0.05) * 0.7))) / 1000;
    return s;
  }

  function validate() {
    const s = stats(0, 0);
    if (s.cockpits < 1) return "The plane needs a cockpit.";
    if (s.area < 4) return "Add wings so the plane can lift off.";
    if (s.engines < 1) return "Add at least one engine.";
    if (s.wheels < 2 && s.pontoons < 2) return "Add wheels or a pair of pontoons.";
    if (s.fuel <= 0) return "Add a fuel tank.";
    if (s.control < 1.5) return "Add a tail so the plane can be controlled.";
    return "";
  }

  function canPlace(part) {
    const def = partDef(part.id);
    if (!parts.length && def.kind !== "cockpit") return "Start with a cockpit.";
    if (def.kind === "cockpit" && parts.some((p) => partDef(p.id).kind === "cockpit")) return "Only one cockpit is allowed.";
    const map = occupancy();
    const cells = cellsOf(part);
    if (cells.some((c) => map.has(keyOf(c)))) return "That space is already occupied.";
    if (!parts.length) return "";
    const dirs = [[1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0], [0, 0, 1], [0, 0, -1]];
    return cells.some((c) => dirs.some((d) => map.has(keyOf([c[0] + d[0], c[1] + d[1], c[2] + d[2]])))) ? "" : "Parts must touch the aircraft.";
  }

  function mat(color, extras) {
    return new THREE.MeshStandardMaterial(Object.assign({ color, roughness: 0.55, metalness: 0.08 }, extras || {}));
  }

  function tintClone(root, color, names) {
    root.traverse((obj) => {
      if (!obj.isMesh) return;
      obj.material = obj.material.clone();
      if (names.includes(obj.material.name)) obj.material.color.setHex(color);
      obj.castShadow = true;
      obj.receiveShadow = true;
    });
  }

  function applySceneryModels() {
    for (const holder of scenery) {
      const src = modelCache[holder.userData.kind];
      if (!src) continue;
      while (holder.children.length) holder.remove(holder.children[0]);
      const model = src.clone(true);
      if (holder.userData.kind === "tree") {
        model.scale.setScalar(holder.userData.scale);
        tintClone(model, holder.userData.color, ["leaf"]);
      } else {
        tintClone(model, 0xffffff, []);
      }
      holder.add(model);
    }
  }

  function makePartMesh(part, size) {
    const cached = modelCache[part.id];
    if (cached) {
      const group = cached.clone(true);
      tintClone(group, part.color, ["paint", "paintmetal"]);
      const prop = group.getObjectByName("propeller");
      if (prop) props.push(prop);
      return group;
    }
    const d = partDef(part.id);
    const group = new THREE.Group();
    const color = part.color;
    if (d.kind === "fuselage" || d.kind === "cargo") {
      const body = new THREE.Mesh(new THREE.CylinderGeometry(0.34, 0.36, size[0] * 0.92, 14), mat(color));
      body.rotation.z = Math.PI / 2;
      group.add(body);
    } else if (d.kind === "cockpit") {
      const body = new THREE.Mesh(new THREE.CylinderGeometry(0.32, 0.38, size[0] * 0.9, 14), mat(color));
      body.rotation.z = Math.PI / 2;
      const glass = new THREE.Mesh(new THREE.SphereGeometry(0.28, 12, 10), mat(0x8fd0ea, { transparent: true, opacity: 0.72, metalness: 0.3, roughness: 0.15 }));
      glass.position.set(0.12, 0.16, 0);
      glass.scale.set(1.1, 0.7, 0.85);
      group.add(body, glass);
    } else if (d.kind === "wing" || d.kind === "tail") {
      const wing = new THREE.Mesh(new THREE.BoxGeometry(size[0] * 0.72, 0.08, size[1] * 0.96), mat(color, { roughness: 0.4 }));
      const tipL = new THREE.Mesh(new THREE.SphereGeometry(0.08, 8, 6), mat(color));
      const tipR = tipL.clone();
      tipL.position.z = size[1] * 0.46;
      tipR.position.z = -size[1] * 0.46;
      group.add(wing, tipL, tipR);
    } else if (d.kind === "fin") {
      const fin = new THREE.Mesh(new THREE.BoxGeometry(0.55, 1.05, 0.08), mat(color));
      fin.position.y = 0.15;
      group.add(fin);
    } else if (d.kind === "engine") {
      const nacelle = new THREE.Mesh(new THREE.CylinderGeometry(0.26, 0.3, 0.7, 14), mat(color, { metalness: 0.45, roughness: 0.35 }));
      nacelle.rotation.z = Math.PI / 2;
      const prop = new THREE.Group();
      const blade = new THREE.Mesh(new THREE.BoxGeometry(0.04, 0.9, 0.08), mat(0x1b1b1e));
      const blade2 = blade.clone();
      blade2.rotation.x = Math.PI / 2;
      const hub = new THREE.Mesh(new THREE.SphereGeometry(0.08, 8, 8), mat(0xd0d4d8, { metalness: 0.6 }));
      prop.add(blade, blade2, hub);
      prop.position.x = 0.4;
      group.add(nacelle, prop);
      props.push(prop);
    } else if (d.kind === "gear") {
      const strut = new THREE.Mesh(new THREE.CylinderGeometry(0.04, 0.04, 0.45, 6), mat(0x888888, { metalness: 0.5 }));
      strut.position.y = 0.05;
      const tire = new THREE.Mesh(new THREE.CylinderGeometry(0.2, 0.2, 0.12, 14), mat(0x171717, { roughness: 0.8 }));
      tire.rotation.x = Math.PI / 2;
      tire.position.y = -0.18;
      group.add(strut, tire);
    } else if (d.kind === "fuel") {
      const tank = new THREE.Mesh(new THREE.CylinderGeometry(0.24, 0.24, size[0] * 0.8, 12), mat(color, { metalness: 0.25 }));
      tank.rotation.z = Math.PI / 2;
      group.add(tank);
    } else if (d.kind === "pontoon") {
      const hull = new THREE.Mesh(new THREE.CylinderGeometry(0.2, 0.16, size[0] * 0.95, 10), mat(color));
      hull.rotation.z = Math.PI / 2;
      group.add(hull);
    } else {
      group.add(new THREE.Mesh(new THREE.BoxGeometry(0.28, 0.22, 0.22), mat(color)));
    }
    group.traverse((obj) => { if (obj.isMesh) { obj.castShadow = true; obj.receiveShadow = true; } });
    return group;
  }

  function rebuildPlane(origin, flying) {
    while (planeGroup.children.length) planeGroup.remove(planeGroup.children[0]);
    props.length = 0;
    let cx = 0, cy = 0, cz = 0, mass = 0;
    for (const part of parts) {
      const d = partDef(part.id);
      const size = rotatedSize(d, part.yaw);
      cx += (part.x + size[0] / 2) * d.mass;
      cy += (part.y + size[1] / 2) * d.mass;
      cz += (part.z + size[2] / 2) * d.mass;
      mass += d.mass;
    }
    const com = mass ? new THREE.Vector3(cx / mass, cz / mass, cy / mass) : new THREE.Vector3();
    for (const part of parts) {
      const d = partDef(part.id);
      const size = rotatedSize(d, part.yaw);
      const mesh = makePartMesh(part, size);
      const local = new THREE.Vector3(part.x + size[0] / 2, part.z + size[2] / 2, part.y + size[1] / 2);
      if (flying) local.sub(com);
      mesh.position.copy(local);
      mesh.rotation.y = -part.yaw * Math.PI / 2;
      if (d.kind === "gear" && flying && !gearDown) mesh.visible = false;
      planeGroup.add(mesh);
    }
    planeGroup.position.copy(origin);
  }

  function missionsForTier() {
    const list = [
      { id: "m_local", title: "Mail to Pine Island", from: "home", to: "pine", cargo: "standard", kg: 40, reward: 220, min: 0 },
      { id: "m_fragile", title: "Glassware to Pine Island", from: "home", to: "pine", cargo: "fragile", kg: 35, reward: 280, min: 0 },
      { id: "m_mesa", title: "Tools for Red Mesa", from: "home", to: "mesa", cargo: "heavy", kg: 110, reward: 420, min: 1 },
      { id: "m_frost", title: "Medicine to Frost Harbor", from: "pine", to: "frost", cargo: "perishable", kg: 50, reward: 560, time: 240, min: 1 },
      { id: "m_coral", title: "Supplies to Coral Atoll", from: "mesa", to: "coral", cargo: "standard", kg: 70, reward: 640, min: 2 },
      { id: "m_fire", title: "Fire near Red Mesa", from: "home", to: "mesa", cargo: "water", kg: 0, reward: 500, fire: true, min: 2 },
    ];
    missions = list.filter((m) => creative() || tier >= m.min || completed >= m.min * 2).map((m) => ({ ...m, reward: hard() ? Math.round(m.reward * 0.7) : m.reward, accepted: false, done: false, elapsed: 0 }));
  }

  function save() {
    localStorage.setItem(saveKey, JSON.stringify({ mode, money, tier, completed, autoSteer, parts }));
    setMessage("Design saved.");
  }

  function load() {
    const raw = localStorage.getItem(saveKey);
    if (!raw) return false;
    const data = JSON.parse(raw);
    mode = data.mode; money = data.money; tier = data.tier; completed = data.completed; autoSteer = data.autoSteer; parts = data.parts || [];
    if (!parts.length) starter();
    missionsForTier();
    return true;
  }

  function refreshUi() {
    document.getElementById("stats").textContent = phase === "menu" ? "" : `${money} coins   ·   research ${tier}   ·   ${completed} missions`;
    document.getElementById("modeLabel").textContent = phase === "menu" ? "" : mode;
    document.getElementById("message").textContent = message;
    show("menu", phase === "menu");
    show("hangar", phase === "hangar");
    show("flight", phase === "flight" || phase === "paused");
    show("pause", phase === "paused");
    show("result", phase === "result");
    if (phase !== "hangar") return;
    const palette = document.getElementById("paletteList");
    palette.innerHTML = "";
    for (const d of PARTS.filter((p) => creative() || p.tier <= tier)) {
      const b = document.createElement("button");
      b.textContent = `${d.name}   ${d.mass} kg   ${d.cost} c`;
      b.className = d.id === selected ? "selected" : "";
      b.onclick = () => { selected = d.id; refreshUi(); };
      palette.appendChild(b);
    }
    const box = document.getElementById("missionList");
    box.innerHTML = "";
    for (const m of missions.filter((x) => !x.done)) {
      const b = document.createElement("button");
      b.innerHTML = `${m.title}<br><small>+${m.reward} · ${m.cargo}${m.kg ? " · " + m.kg + " kg" : ""}</small>`;
      b.className = m.accepted ? "accepted" : "";
      b.onclick = () => { missions.forEach((x) => x.accepted = x.id === m.id); setMessage(`Accepted: ${m.title}`); refreshUi(); };
      box.appendChild(b);
    }
    const s = stats(stats(0, 0).fuel, cargoKg);
    document.getElementById("buildinfo").textContent = `Mass ${s.total.toFixed(0)} kg   ·   Stall ${s.stall.toFixed(0)} m/s   ·   Range ${s.range.toFixed(0)} km   ·   Mirror ${mirror ? "on" : "off"}   ·   ${yaw * 90}°`;
  }

  function hangarCamera() {
    const target = new THREE.Vector3(hangarOrigin.x + 2, hangarOrigin.y + 1, hangarOrigin.z);
    camLook.copy(target);
    camPos.set(
      target.x + Math.cos(orbit.yaw) * Math.cos(orbit.pitch) * orbit.dist,
      target.y + Math.sin(orbit.pitch) * orbit.dist,
      target.z + Math.sin(orbit.yaw) * Math.cos(orbit.pitch) * orbit.dist
    );
  }

  function enterHangar() {
    phase = "hangar";
    flight = null;
    paused = false;
    cargoKg = 0;
    fire.visible = true;
    beacon.visible = false;
    gearDown = true;
    rebuildPlane(hangarOrigin, false);
    hangarCamera();
    if (engineGain) engineGain.gain.value = 0;
    refreshUi();
  }

  function startMode(next, resume) {
    ensureAudio();
    if (resume) {
      if (!load()) { mode = "campaign"; money = 800; tier = 0; completed = 0; starter(); missionsForTier(); setMessage("No save found. Started a new campaign."); }
      else setMessage("Save loaded.");
    } else {
      mode = next;
      money = next === "hard" ? 500 : 800;
      tier = next === "creative" ? 3 : 0;
      completed = 0;
      starter();
      missionsForTier();
      setMessage(next === "creative" ? "Creative mode. Parts are free." : "Build or fly the starter plane.");
    }
    enterHangar();
  }

  function placeAt(cell) {
    const def = partDef(selected);
    if (!creative() && money < def.cost) { setMessage("Not enough coins for that part."); return; }
    const part = { id: selected, x: cell[0], y: cell[1], z: cell[2], yaw, color: paints[paint] };
    const err = canPlace(part);
    if (err) { setMessage(err); return; }
    undo.push(JSON.stringify(parts));
    parts.push(part);
    if (!creative()) money -= def.cost;
    if (mirror && cell[1] !== 0) {
      const size = rotatedSize(def, yaw);
      const mirrored = { id: selected, x: cell[0], y: -cell[1] - size[1] + 1, z: cell[2], yaw, color: paints[paint] };
      if (!canPlace(mirrored) && (creative() || money >= def.cost)) {
        parts.push(mirrored);
        if (!creative()) money -= def.cost;
      }
    }
    setMessage(`Placed ${def.name}.`);
    rebuildPlane(hangarOrigin, false);
    refreshUi();
  }

  function removeAt(cell) {
    const map = occupancy();
    const idx = map.get(keyOf(cell)) ?? map.get(keyOf([cell[0], cell[1], 0])) ?? map.get(keyOf([cell[0], cell[1], 2]));
    if (idx === undefined) return;
    undo.push(JSON.stringify(parts));
    const removed = parts.splice(idx, 1)[0];
    if (!creative()) money += partDef(removed.id).cost;
    setMessage("Part removed.");
    rebuildPlane(hangarOrigin, false);
    refreshUi();
  }

  function cursorCell(event) {
    const rect = canvas.getBoundingClientRect();
    pointer.x = ((event.clientX - rect.left) / rect.width) * 2 - 1;
    pointer.y = -((event.clientY - rect.top) / rect.height) * 2 + 1;
    raycaster.setFromCamera(pointer, camera);
    const hit = new THREE.Vector3();
    if (!raycaster.ray.intersectPlane(groundPlane, hit)) return null;
    const def = partDef(selected);
    let z = 1;
    if (def.kind === "gear" || def.kind === "fuel" || def.kind === "pontoon") z = 0;
    if (def.kind === "fin") z = 2;
    return [Math.floor(hit.x - hangarOrigin.x), Math.floor(hit.z - hangarOrigin.z), z];
  }

  function airport(id) { return AIRPORTS.find((a) => a.id === id); }

  function groundAt(x, z) {
    for (const a of AIRPORTS) {
      if (Math.hypot(x - a.x, z - a.z) <= a.r) return { h: a.h, water: false, runway: Math.abs(x - a.x) < 90 && Math.abs(z - a.z) < 10 };
    }
    return { h: 0, water: true, runway: false };
  }

  function beginFlight() {
    const err = validate();
    if (err) { setMessage(err); return; }
    ensureAudio();
    activeMission = missions.find((m) => m.accepted && !m.done) || null;
    cargoKg = activeMission && !activeMission.fire ? activeMission.kg : 0;
    const s = stats(stats(0, 0).fuel, cargoKg);
    if (activeMission && !activeMission.fire && cargoKg > s.cargo) { setMessage("This plane cannot carry that cargo."); return; }
    const from = airport(activeMission ? activeMission.from : "home");
    flight = { x: from.x - 70, y: from.h + 1.2, z: from.z, vx: 0, vy: 0, vz: 0, pitch: 0, yaw: 0, roll: 0, throttle: 0, fuel: s.fuel, water: 0, onGround: true, crashed: false, propBroken: false, impact: 0, stalled: false, speed: 0 };
    if (activeMission) activeMission.elapsed = 0;
    phase = "flight";
    paused = false;
    gearDown = true;
    rebuildPlane(new THREE.Vector3(flight.x, flight.y, flight.z), true);
    const dest = activeMission ? (activeMission.fire ? { x: fire.position.x, z: fire.position.z, h: 12, name: "the fire" } : airport(activeMission.to)) : null;
    beacon.visible = !!dest;
    if (dest) beacon.position.set(dest.x, (dest.h || 8) + 40, dest.z);
    document.getElementById("hint").textContent = activeMission
      ? (activeMission.fire ? "Scoop water with F over the sea, then press V over the fire." : `Deliver cargo to ${airport(activeMission.to).name}.`)
      : "Free flight. Land on a runway.";
    refreshUi();
  }

  function finish(ok, reason) {
    if (activeMission) {
      if (ok) {
        activeMission.done = true;
        activeMission.accepted = false;
        money += activeMission.reward;
        completed += 1;
        document.getElementById("resultTitle").textContent = "Mission complete";
        document.getElementById("resultBody").textContent = `${reason} +${activeMission.reward} coins`;
      } else {
        activeMission.accepted = false;
        document.getElementById("resultTitle").textContent = "Mission failed";
        document.getElementById("resultBody").textContent = reason;
      }
    } else {
      document.getElementById("resultTitle").textContent = ok ? "Flight ended" : "Flight ended";
      document.getElementById("resultBody").textContent = reason;
    }
    phase = "result";
    beacon.visible = false;
    if (engineGain) engineGain.gain.value = 0;
    save();
    refreshUi();
  }

  function stepFlight(dt) {
    if (!flight || flight.crashed || paused || phase !== "flight") return;
    const s = stats(flight.fuel, cargoKg + flight.water);
    if (keys.has("ShiftLeft") || keys.has("ShiftRight") || keys.has("Equal") || keys.has("NumpadAdd")) flight.throttle = Math.min(1, flight.throttle + dt);
    if (keys.has("ControlLeft") || keys.has("ControlRight") || keys.has("Minus") || keys.has("NumpadSubtract")) flight.throttle = Math.max(0, flight.throttle - dt);
    const pitchIn = (keys.has("KeyW") ? 1 : 0) + (keys.has("KeyS") ? -1 : 0);
    const rollIn = (keys.has("KeyD") ? 1 : 0) + (keys.has("KeyA") ? -1 : 0);
    const yawIn = (keys.has("KeyE") ? 1 : 0) + (keys.has("KeyQ") ? -1 : 0);
    const speed = Math.hypot(flight.vx, flight.vy, flight.vz);
    flight.speed = speed;
    const g = groundAt(flight.x, flight.z);
    const mass = Math.max(s.total, 50);
    let thrustN = 0;
    if (flight.fuel > 0 && !flight.propBroken) {
      let thr = flight.throttle;
      if (s.afterburner && thr > 0.8) thr = 0.8 + (thr - 0.8) * 1.8;
      const eff = Math.max(0.35, 1 - Math.abs(speed - s.optimal) / Math.max(s.optimal, 1) * 0.45);
      thrustN = s.thrust * thr * eff * 0.38;
      flight.fuel = Math.max(0, flight.fuel - s.burn * Math.max(flight.throttle, 0.05) * dt);
    }

    if (flight.onGround) {
      flight.pitch = Math.max(-0.05, Math.min(0.18, flight.pitch + pitchIn * dt * 0.6));
      flight.roll *= 0.9;
      flight.yaw += (yawIn + (autoSteer ? rollIn * 0.6 : 0)) * dt * 0.8;
      const rolling = flight.throttle > 0.05 ? 0.35 : 1.1;
      const brake = keys.has("Space") ? 8 : rolling;
      const next = Math.max(0, speed + (thrustN / mass) * dt - brake * dt);
      flight.vx = Math.cos(flight.yaw) * next;
      flight.vz = Math.sin(flight.yaw) * next;
      flight.vy = 0;
      flight.y = g.h + 1.2;
      if (next > s.stall * 1.05 && pitchIn > 0) {
        flight.onGround = false;
        flight.vy = 2.5;
        flight.pitch = Math.max(flight.pitch, 0.12);
      }
    } else {
      const authority = Math.min(1.2, speed / Math.max(s.stall, 8));
      flight.pitch += pitchIn * dt * 0.9 * authority;
      flight.roll += rollIn * dt * 1.3 * authority;
      flight.yaw += yawIn * dt * 0.5 * authority;
      if (autoSteer) flight.yaw += flight.roll * dt * 0.35;
      if (!pitchIn) flight.pitch += (0.02 - flight.pitch) * Math.min(1, dt * 1.8);
      if (!rollIn) flight.roll += (0 - flight.roll) * Math.min(1, dt * 1.8);
      flight.pitch = Math.max(-0.55, Math.min(0.55, flight.pitch));
      flight.roll = Math.max(-1.1, Math.min(1.1, flight.roll));
      flight.stalled = Math.abs(flight.pitch) > 0.42 || speed < s.stall * 0.85;
      const cl = flight.stalled ? 0.22 : Math.max(-0.15, Math.min(1.15, 0.30 + flight.pitch * 1.15));
      const q = 0.5 * 1.225 * speed * speed;
      const liftN = q * s.area * cl;
      const dragN = q * Math.max(s.area, 1) * (0.08 + (gearDown ? 0.02 : 0));
      const accel = (thrustN - dragN) / mass;
      flight.vx += Math.cos(flight.yaw) * Math.cos(flight.pitch) * accel * dt;
      flight.vz += Math.sin(flight.yaw) * Math.cos(flight.pitch) * accel * dt;
      flight.vy += (Math.sin(flight.pitch) * accel + liftN / mass - 9.81) * dt;
      flight.vy *= 0.992;
    }

    const spd = Math.hypot(flight.vx, flight.vy, flight.vz);
    if (spd > 120) {
      const scale = 120 / spd;
      flight.vx *= scale; flight.vy *= scale; flight.vz *= scale;
    }
    if (![flight.x, flight.y, flight.z, flight.vx, flight.vy, flight.vz].every(Number.isFinite)) { beginFlight(); return; }

    flight.x += flight.vx * dt;
    flight.y += flight.vy * dt;
    flight.z += flight.vz * dt;

    const now = groundAt(flight.x, flight.z);
    if (flight.y <= now.h + 1.3) {
      const impact = -flight.vy;
      flight.impact = Math.max(flight.impact, impact);
      if (now.water) {
        if (s.pontoons >= 2 && impact < 7) { flight.y = 1.2; flight.vy = 0; flight.onGround = true; }
        else if (impact > 3 || s.pontoons < 2) flight.crashed = true;
      } else if (impact < 6.5 && Math.abs(flight.roll) < 0.5 && gearDown && s.wheels >= 2) {
        flight.y = now.h + 1.2; flight.vy = 0; flight.onGround = true;
      } else if (impact > 2.2) {
        if (hard() && impact > 4) flight.propBroken = true;
        flight.crashed = true;
      }
    } else {
      flight.onGround = false;
      flight.impact = 0;
    }

    if (flight.crashed) {
      document.getElementById("warn").textContent = "CRASHED";
    }

    if (activeMission) {
      activeMission.elapsed += dt;
      if (flight.crashed) finish(false, "The aircraft crashed.");
      else if (activeMission.time && activeMission.elapsed > activeMission.time) finish(false, "The cargo spoiled before delivery.");
      else if (!activeMission.fire) {
        const dest = airport(activeMission.to);
        if (Math.hypot(flight.x - dest.x, flight.z - dest.z) < dest.r && flight.onGround && flight.speed < 8) {
          if (activeMission.cargo === "fragile" && flight.impact > 4.2) finish(false, "The fragile cargo broke on a hard landing.");
          else finish(true, "Cargo delivered.");
        }
      }
    }

    planeGroup.position.set(flight.x, flight.y, flight.z);
    planeGroup.rotation.set(flight.roll, -flight.yaw, flight.pitch);
    const back = 18;
    const desired = new THREE.Vector3(flight.x - Math.cos(flight.yaw) * back, flight.y + 6.5, flight.z - Math.sin(flight.yaw) * back);
    camPos.lerp(desired, 1 - Math.pow(0.001, dt));
    camLook.lerp(new THREE.Vector3(flight.x + Math.cos(flight.yaw) * 8, flight.y + 1.2, flight.z + Math.sin(flight.yaw) * 8), 0.2);

    const heading = ((flight.yaw * 180 / Math.PI) % 360 + 360) % 360;
    document.getElementById("spd").textContent = flight.speed.toFixed(0);
    document.getElementById("alt").textContent = (flight.y - now.h).toFixed(0);
    document.getElementById("hdg").textContent = heading.toFixed(0);
    document.getElementById("thr").textContent = `${(flight.throttle * 100).toFixed(0)}%`;
    document.getElementById("thrbar").style.width = `${flight.throttle * 100}%`;
    document.getElementById("fuel").textContent = flight.fuel.toFixed(0);
    document.getElementById("warn").textContent = flight.crashed ? "CRASHED  ·  press Reset" : flight.stalled ? "STALL" : flight.water ? `WATER ${flight.water.toFixed(0)}` : "";
    if (activeMission) {
      const dest = activeMission.fire ? fire.position : airport(activeMission.to);
      const dist = Math.hypot(flight.x - dest.x, flight.z - dest.z);
      document.getElementById("nav").textContent = `${activeMission.fire ? "Fire" : airport(activeMission.to).name}  ·  ${dist.toFixed(0)} m`;
    } else {
      document.getElementById("nav").textContent = now.runway ? "On the runway" : "";
    }
    if (engineOsc && engineGain) {
      engineOsc.frequency.value = 70 + flight.throttle * 140 + flight.speed;
      engineGain.gain.value = phase === "flight" ? 0.015 + flight.throttle * 0.03 : 0;
    }
  }

  function resize() {
    renderer.setSize(canvas.clientWidth, canvas.clientHeight, false);
    camera.aspect = canvas.clientWidth / canvas.clientHeight;
    camera.updateProjectionMatrix();
  }

  document.querySelectorAll("#menu button[data-mode]").forEach((b) => b.onclick = () => startMode(b.dataset.mode, false));
  document.getElementById("continue").onclick = () => startMode("campaign", true);
  document.getElementById("fly").onclick = beginFlight;
  document.getElementById("save").onclick = save;
  document.getElementById("starter").onclick = () => { undo.push(JSON.stringify(parts)); starter(); rebuildPlane(hangarOrigin, false); setMessage("Starter plane restored."); refreshUi(); };
  document.getElementById("research").onclick = () => {
    if (creative() || tier >= 3) { setMessage("No further research."); return; }
    const cost = [600, 1400, 2600][tier];
    if (money < cost) { setMessage("Not enough coins to research the next parts."); return; }
    money -= cost; tier += 1; missionsForTier(); setMessage(`Research complete. Tier ${tier} parts unlocked.`); refreshUi();
  };
  document.getElementById("backHangar").onclick = enterHangar;
  document.getElementById("pauseHangar").onclick = enterHangar;
  document.getElementById("resume").onclick = () => { paused = false; phase = "flight"; refreshUi(); };
  document.getElementById("throttleUp").onclick = () => { if (flight) flight.throttle = Math.min(1, flight.throttle + 0.25); };
  document.getElementById("throttleDown").onclick = () => { if (flight) flight.throttle = Math.max(0, flight.throttle - 0.25); };
  document.getElementById("resetFlight").onclick = () => { if (phase === "flight" || phase === "paused") beginFlight(); };

  canvas.addEventListener("pointerdown", (e) => {
    if (phase !== "hangar") return;
    drag = { x: e.clientX, y: e.clientY, button: e.button, moved: false };
  });
  canvas.addEventListener("pointermove", (e) => {
    if (phase !== "hangar") { ghost.visible = false; return; }
    if (drag && drag.button === 2) {
      const dx = e.clientX - drag.x;
      const dy = e.clientY - drag.y;
      if (Math.hypot(dx, dy) > 3) drag.moved = true;
      if (drag.moved) {
        orbit.yaw -= dx * 0.008;
        orbit.pitch = Math.max(0.12, Math.min(1.1, orbit.pitch + dy * 0.006));
        drag.x = e.clientX;
        drag.y = e.clientY;
        hangarCamera();
      }
    }
    const cell = cursorCell(e);
    if (!cell) return;
    ghost.visible = true;
    ghost.position.set(hangarOrigin.x + cell[0] + 0.5, hangarOrigin.y + cell[2] + 0.35, hangarOrigin.z + cell[1] + 0.5);
  });
  canvas.addEventListener("pointerup", (e) => {
    if (phase !== "hangar" || !drag) { drag = null; return; }
    const cell = cursorCell(e);
    if (cell && !drag.moved) {
      if (drag.button === 0) placeAt(cell);
      if (drag.button === 2) removeAt(cell);
    }
    drag = null;
  });
  canvas.addEventListener("wheel", (e) => {
    if (phase !== "hangar") return;
    orbit.dist = Math.max(8, Math.min(28, orbit.dist + e.deltaY * 0.01));
    hangarCamera();
  }, { passive: true });
  canvas.addEventListener("contextmenu", (e) => e.preventDefault());

  window.addEventListener("keydown", (e) => {
    keys.add(e.code);
    if (e.code === "KeyR" && phase === "hangar") { yaw = (yaw + 1) % 4; refreshUi(); }
    if (e.code === "KeyM" && phase === "hangar") { mirror = !mirror; refreshUi(); }
    if (e.code === "KeyZ" && phase === "hangar" && undo.length) { parts = JSON.parse(undo.pop()); rebuildPlane(hangarOrigin, false); refreshUi(); }
    if (e.code === "KeyP" && phase === "hangar") paint = (paint + 1) % paints.length;
    if (e.code === "KeyG" && phase === "flight") { gearDown = !gearDown; if (flight) rebuildPlane(planeGroup.position.clone(), true); }
    if (e.code === "KeyX" && phase === "flight") { autoSteer = !autoSteer; setMessage(autoSteer ? "Auto-steer on." : "Auto-steer off."); }
    if (e.code === "KeyR" && phase === "flight") beginFlight();
    if (e.code === "Escape" && (phase === "flight" || phase === "paused")) {
      paused = phase !== "paused";
      phase = paused ? "paused" : "flight";
      refreshUi();
    }
    if (e.code === "KeyF" && flight && phase === "flight") {
      const g = groundAt(flight.x, flight.z);
      if (g.water && flight.y < 18 && flight.speed < 45) { flight.water = Math.min(80, flight.water + 25); setMessage("Water loaded."); }
    }
    if (e.code === "KeyV" && flight && phase === "flight" && flight.water > 0) {
      if (fire.visible && Math.hypot(flight.x - fire.position.x, flight.z - fire.position.z) < 30 && flight.y < 40) {
        fire.visible = false; flight.water = 0; finish(true, "Fire extinguished.");
      } else { flight.water = 0; setMessage("Water dropped away from the fire."); }
    }
  });
  window.addEventListener("keyup", (e) => keys.delete(e.code));
  window.addEventListener("resize", resize);

  starter();
  missionsForTier();
  resize();
  refreshUi();
  setMessage("Choose a mode to begin.");

  async function loadGameModels() {
    if (!window.AviModels) return;
    const ids = PARTS.map((part) => part.id).concat(["hangar", "tower", "tree"]);
    try {
      const loaded = await Promise.all(ids.map((id) => AviModels.loadGlb("models/" + id + ".glb")));
      ids.forEach((id, index) => { modelCache[id] = loaded[index]; });
      applySceneryModels();
      if (phase === "hangar") rebuildPlane(hangarOrigin, false);
      if ((phase === "flight" || phase === "paused") && flight) rebuildPlane(planeGroup.position.clone(), true);
    } catch (err) {
      console.warn(err);
    }
  }
  loadGameModels();

  let last = performance.now();
  function frame(now) {
    const dt = Math.min(0.05, (now - last) / 1000);
    last = now;
    const t = now * 0.001;
    oceanMat.uniforms.uTime.value = t;
    clouds.rotation.y = t * 0.01;
    flame.scale.y = 1 + Math.sin(t * 8) * 0.12;
    for (const prop of props) prop.rotation.x += dt * (flight ? 8 + flight.throttle * 40 : 2);
    if (phase === "menu") {
      const a = t * 0.08;
      camPos.set(Math.cos(a) * 95, 42, Math.sin(a) * 95);
      camLook.set(Math.cos(a) * 20, 16, Math.sin(a) * 20);
    }
    if (phase === "hangar") hangarCamera();
    if (phase === "flight") stepFlight(dt);
    camera.position.copy(camPos);
    camera.lookAt(camLook);
    sky.position.copy(camera.position);
    renderer.render(scene, camera);
    requestAnimationFrame(frame);
  }
  requestAnimationFrame(frame);
})();
