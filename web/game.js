(() => {
  const CELL = 1;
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
    { id: "home", name: "Meadow Field", x: 0, z: 0, r: 220, h: 8, color: 0x3f7a38 },
    { id: "pine", name: "Pine Island", x: 900, z: -350, r: 180, h: 10, color: 0x2a5730 },
    { id: "mesa", name: "Red Mesa", x: 400, z: 1100, r: 200, h: 12, color: 0x8c5230 },
    { id: "frost", name: "Frost Harbor", x: -1200, z: -800, r: 170, h: 9, color: 0xc5d0d8 },
    { id: "coral", name: "Coral Atoll", x: 1500, z: 700, r: 150, h: 6, color: 0xc2b36a },
  ];

  const canvas = document.getElementById("view");
  const renderer = new THREE.WebGLRenderer({ canvas, antialias: true });
  renderer.setPixelRatio(Math.min(devicePixelRatio, 2));
  const scene = new THREE.Scene();
  scene.background = new THREE.Color(0x79b7e0);
  scene.fog = new THREE.Fog(0x79b7e0, 400, 2800);
  const camera = new THREE.PerspectiveCamera(60, 1, 0.1, 6000);
  const hemi = new THREE.HemisphereLight(0xddeeff, 0x445533, 0.9);
  const sun = new THREE.DirectionalLight(0xfff2d2, 1.1);
  sun.position.set(200, 400, 120);
  scene.add(hemi, sun);

  const ocean = new THREE.Mesh(new THREE.PlaneGeometry(8000, 8000), new THREE.MeshLambertMaterial({ color: 0x0d3c66 }));
  ocean.rotation.x = -Math.PI / 2;
  scene.add(ocean);

  const fire = new THREE.Mesh(new THREE.ConeGeometry(8, 18, 8), new THREE.MeshLambertMaterial({ color: 0xff4a12 }));
  fire.position.set(520, 20, 980);
  scene.add(fire);

  for (const a of AIRPORTS) {
    const island = new THREE.Mesh(new THREE.CylinderGeometry(a.r, a.r * 0.92, a.h, 28), new THREE.MeshLambertMaterial({ color: a.color }));
    island.position.set(a.x, a.h / 2, a.z);
    const runway = new THREE.Mesh(new THREE.BoxGeometry(180, 0.4, 16), new THREE.MeshLambertMaterial({ color: 0x222226 }));
    runway.position.set(a.x, a.h + 0.2, a.z);
    const hangar = new THREE.Mesh(new THREE.BoxGeometry(18, 8, 12), new THREE.MeshLambertMaterial({ color: 0x8d8f96 }));
    hangar.position.set(a.x, a.h + 4, a.z + 28);
    scene.add(island, runway, hangar);
  }

  const planeGroup = new THREE.Group();
  scene.add(planeGroup);
  const ghost = new THREE.Mesh(new THREE.BoxGeometry(1, 1, 1), new THREE.MeshLambertMaterial({ color: 0x4ec3ff, transparent: true, opacity: 0.45 }));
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
  const hangarOrigin = new THREE.Vector3(6, 8.15, 52);
  const paints = [0xdcd6c6, 0xd4332e, 0x2659bf, 0x268c47, 0xe6bf26, 0x1e1e22];

  function partDef(id) { return PARTS.find((p) => p.id === id); }
  function creative() { return mode === "creative"; }
  function hard() { return mode === "hard"; }
  function setMessage(text) { message = text; document.getElementById("message").textContent = text; }

  function rotatedSize(def, steps) {
    return steps % 2 === 1 ? [def.size[1], def.size[0], def.size[2]] : def.size.slice();
  }

  function cellsOf(part) {
    const def = partDef(part.id);
    const size = rotatedSize(def, part.yaw);
    const cells = [];
    for (let x = 0; x < size[0]; x++) for (let y = 0; y < size[1]; y++) for (let z = 0; z < size[2]; z++) {
      cells.push([part.x + x, part.y + y, part.z + z]);
    }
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
    const add = (id, x, y, z, yawSteps = 0) => parts.push({ id, x, y, z, yaw: yawSteps, color: partDef(id).color });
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
    const fuelMass = Math.max(0, Math.min(fuel, s.fuel)) * 0.72;
    s.total = s.mass + fuelMass + cargo;
    const weight = s.total * 9.81;
    s.stall = s.area > 0.1 ? Math.sqrt((2 * weight) / (1.225 * s.area * 1.35)) : 999;
    const cruise = Math.max(s.optimal, s.stall + 8);
    const burn = Math.max(s.burn, 0.05) * 0.7;
    s.range = (cruise * (s.fuel / burn)) / 1000;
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
    const dirs = [[1,0,0],[-1,0,0],[0,1,0],[0,-1,0],[0,0,1],[0,0,-1]];
    const touches = cells.some((c) => dirs.some((d) => map.has(keyOf([c[0]+d[0], c[1]+d[1], c[2]+d[2]]))));
    return touches ? "" : "Parts must touch the aircraft.";
  }

  function rebuildPlane(origin, flying) {
    while (planeGroup.children.length) planeGroup.remove(planeGroup.children[0]);
    const s = stats(flight ? flight.fuel : 0, cargoKg);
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
      let geo;
      if (d.kind === "engine") geo = new THREE.CylinderGeometry(0.32, 0.32, 0.8, 12);
      else if (d.kind === "gear") geo = new THREE.CylinderGeometry(0.22, 0.22, 0.16, 12);
      else if (d.kind === "wing" || d.kind === "tail") geo = new THREE.BoxGeometry(size[0] * 0.9, 0.12, size[1] * 0.95);
      else if (d.kind === "fin") geo = new THREE.BoxGeometry(0.7, 1.1, 0.12);
      else geo = new THREE.BoxGeometry(size[0] * 0.9, size[2] * 0.75, size[1] * 0.85);
      const mesh = new THREE.Mesh(geo, new THREE.MeshLambertMaterial({ color: part.color }));
      const local = new THREE.Vector3(part.x + size[0] / 2, part.z + size[2] / 2, part.y + size[1] / 2);
      if (flying) local.sub(com);
      mesh.position.copy(local);
      if (d.kind === "engine" || d.kind === "gear") mesh.rotation.z = Math.PI / 2;
      planeGroup.add(mesh);
    }
    planeGroup.position.copy(origin);
    return s;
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

  function show(id, on) { document.getElementById(id).classList.toggle("hidden", !on); }

  function refreshUi() {
    document.getElementById("stats").textContent = phase === "menu" ? "" : `Coins ${money}   Research ${tier}   Missions ${completed}`;
    document.getElementById("message").textContent = message;
    show("menu", phase === "menu");
    show("hangar", phase === "hangar");
    show("flight", phase === "flight");
    show("result", phase === "result");
    if (phase === "hangar") {
      const palette = document.getElementById("palette");
      palette.innerHTML = "";
      for (const d of PARTS.filter((p) => creative() || p.tier <= tier)) {
        const b = document.createElement("button");
        b.textContent = `${d.name}  ${d.mass} kg  ${d.cost} c`;
        b.className = d.id === selected ? "selected" : "";
        b.onclick = () => { selected = d.id; refreshUi(); };
        palette.appendChild(b);
      }
      const box = document.getElementById("missions");
      box.innerHTML = "";
      for (const m of missions.filter((x) => !x.done)) {
        const b = document.createElement("button");
        b.textContent = `${m.title}  +${m.reward}`;
        b.className = m.accepted ? "accepted" : "";
        b.onclick = () => { missions.forEach((x) => x.accepted = x.id === m.id); setMessage(`Accepted: ${m.title}`); refreshUi(); };
        box.appendChild(b);
      }
      const s = stats(stats(0, 0).fuel, cargoKg);
      document.getElementById("buildinfo").textContent = `Mass ${s.total.toFixed(0)} kg   Stall ${s.stall.toFixed(0)} m/s   Range ${s.range.toFixed(0)} km   Mirror ${mirror ? "on" : "off"}   Yaw ${yaw * 90}`;
    }
  }

  function enterHangar() {
    phase = "hangar";
    flight = null;
    paused = false;
    cargoKg = 0;
    fire.visible = true;
    rebuildPlane(hangarOrigin, false);
    camera.position.set(hangarOrigin.x - 7, hangarOrigin.y + 4.5, hangarOrigin.z + 9);
    camera.lookAt(hangarOrigin.x + 2.2, hangarOrigin.y + 1.1, hangarOrigin.z);
    refreshUi();
  }

  function startMode(next, resume) {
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
      const dx = x - a.x, dz = z - a.z;
      if (Math.hypot(dx, dz) <= a.r) {
        const runway = Math.abs(dx) < 90 && Math.abs(dz) < 10;
        return { h: a.h, water: false, runway };
      }
    }
    return { h: 0, water: true, runway: false };
  }

  function beginFlight() {
    const err = validate();
    if (err) { setMessage(err); return; }
    activeMission = missions.find((m) => m.accepted && !m.done) || null;
    cargoKg = activeMission && !activeMission.fire ? activeMission.kg : 0;
    const s = stats(stats(0, 0).fuel, cargoKg);
    if (activeMission && !activeMission.fire && cargoKg > s.cargo) { setMessage("This plane cannot carry that cargo."); return; }
    const from = airport(activeMission ? activeMission.from : "home");
    flight = {
      x: from.x - 70, y: from.h + 1.2, z: from.z,
      vx: 0, vy: 0, vz: 0,
      pitch: 0, yaw: 0, roll: 0,
      throttle: 0, fuel: s.fuel, water: 0,
      onGround: true, crashed: false, propBroken: false, impact: 0, stalled: false, speed: 0,
    };
    if (activeMission) activeMission.elapsed = 0;
    phase = "flight";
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
    }
    phase = "result";
    save();
    refreshUi();
  }

  function stepFlight(dt) {
    if (!flight || flight.crashed || paused) return;
    const s = stats(flight.fuel, cargoKg + flight.water);
    if (keys.has("ShiftLeft") || keys.has("ShiftRight") || keys.has("Equal") || keys.has("NumpadAdd")) flight.throttle = Math.min(1, flight.throttle + dt);
    if (keys.has("ControlLeft") || keys.has("ControlRight") || keys.has("Minus") || keys.has("NumpadSubtract")) flight.throttle = Math.max(0, flight.throttle - dt);
    const pitchIn = (keys.has("KeyW") ? 1 : 0) + (keys.has("KeyS") ? -1 : 0);
    const rollIn = (keys.has("KeyD") ? 1 : 0) + (keys.has("KeyA") ? -1 : 0);
    const yawIn = (keys.has("KeyE") ? 1 : 0) + (keys.has("KeyQ") ? -1 : 0);
    const speed = Math.hypot(flight.vx, flight.vy, flight.vz);
    flight.speed = speed;
    const g = groundAt(flight.x, flight.z);
    const alt = flight.y - g.h;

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
      const aoa = flight.pitch;
      flight.stalled = Math.abs(aoa) > 0.42 || speed < s.stall * 0.85;
      const cl = flight.stalled ? 0.24 : Math.max(-0.2, Math.min(1.2, 0.26 + aoa * 1.7));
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
      flight.vx *= scale;
      flight.vy *= scale;
      flight.vz *= scale;
    }
    if (![flight.x, flight.y, flight.z, flight.vx, flight.vy, flight.vz].every(Number.isFinite)) {
      beginFlight();
      return;
    }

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
    camera.position.set(flight.x - Math.cos(flight.yaw) * 16, flight.y + 6, flight.z - Math.sin(flight.yaw) * 16);
    camera.lookAt(flight.x, flight.y + 1, flight.z);
    document.getElementById("flightstats").textContent =
      `SPD ${flight.speed.toFixed(0)} m/s\nALT ${(flight.y - now.h).toFixed(0)} m\nTHR ${(flight.throttle * 100).toFixed(0)}%\nFUEL ${flight.fuel.toFixed(0)}${flight.stalled ? "\nSTALL" : ""}${flight.crashed ? "\nCRASHED - press R" : ""}${flight.water ? `\nWATER ${flight.water.toFixed(0)}` : ""}`;
  }

  function resize() {
    const w = canvas.clientWidth, h = canvas.clientHeight;
    renderer.setSize(w, h, false);
    camera.aspect = w / h;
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
  document.getElementById("throttleUp").onclick = () => { if (flight) flight.throttle = Math.min(1, flight.throttle + 0.25); };
  document.getElementById("throttleDown").onclick = () => { if (flight) flight.throttle = Math.max(0, flight.throttle - 0.25); };
  document.getElementById("resetFlight").onclick = () => { if (phase === "flight") beginFlight(); };

  canvas.addEventListener("pointermove", (e) => {
    if (phase !== "hangar") { ghost.visible = false; return; }
    const cell = cursorCell(e);
    if (!cell) return;
    ghost.visible = true;
    ghost.position.set(hangarOrigin.x + cell[0] + 0.5, hangarOrigin.y + cell[2] + 0.4, hangarOrigin.z + cell[1] + 0.5);
  });
  canvas.addEventListener("pointerdown", (e) => {
    if (phase !== "hangar") return;
    const cell = cursorCell(e);
    if (!cell) return;
    if (e.button === 0) placeAt(cell);
    if (e.button === 2) removeAt(cell);
  });
  canvas.addEventListener("contextmenu", (e) => e.preventDefault());

  window.addEventListener("keydown", (e) => {
    keys.add(e.code);
    if (e.code === "KeyR" && phase === "hangar") { yaw = (yaw + 1) % 4; refreshUi(); }
    if (e.code === "KeyM" && phase === "hangar") { mirror = !mirror; refreshUi(); }
    if (e.code === "KeyZ" && phase === "hangar" && undo.length) { parts = JSON.parse(undo.pop()); rebuildPlane(hangarOrigin, false); refreshUi(); }
    if (e.code === "KeyP" && phase === "hangar") paint = (paint + 1) % paints.length;
    if (e.code === "KeyG" && phase === "flight") gearDown = !gearDown;
    if (e.code === "KeyX" && phase === "flight") { autoSteer = !autoSteer; setMessage(autoSteer ? "Auto-steer on." : "Auto-steer off."); }
    if (e.code === "KeyR" && phase === "flight") beginFlight();
    if (e.code === "Escape" && phase === "flight") { paused = !paused; setMessage(paused ? "Paused. Esc to resume, or use the hangar after a reset." : "Flying."); }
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
  camera.position.set(-30, 40, 90);
  camera.lookAt(0, 8, 0);
  resize();
  refreshUi();
  setMessage("Choose a mode to begin.");

  let last = performance.now();
  function frame(now) {
    const dt = Math.min(0.05, (now - last) / 1000);
    last = now;
    if (phase === "flight") stepFlight(dt);
    renderer.render(scene, camera);
    requestAnimationFrame(frame);
  }
  requestAnimationFrame(frame);
})();
