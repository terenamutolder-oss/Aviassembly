# Aviassembly

Unofficial Unreal Engine 5 recreation of the build-and-fly loop from Aviassembly. This project uses original code, original low-poly models, and its own islands. It does not include assets, names of missions, or code from the commercial game.

## What you can do

- Build a plane from a cockpit, fuselage, wings, tail, engines, fuel tanks, cargo bays, wheels, pontoons, and a camera.
- Mirror parts, rotate them, paint them, undo edits, and read mass, lift, thrust, fuel, cargo, stall speed, and range.
- Take off, fly, and land with pitch, roll, yaw, and throttle.
- Fly a campaign across five islands, carry cargo, research better parts, and put out a fire with scooped water.
- Use Creative mode for free parts, or Hard mode for lower pay and propellers that can break on a bad hit.

## Requirements

- Unreal Engine 5.4
- Visual Studio 2022 with the Game development with C++ workload, on Windows

This repository is source only. The Unreal Editor is not part of the project, and the game is generated at runtime from C++ so it does not need custom map or Blueprint assets.

## Play in the browser

The `web` folder is a playable build of the same loop. From the repository root:

```bash
python -m http.server 8765 --bind 127.0.0.1 --directory web
```

Then open `http://127.0.0.1:8765/`, choose Campaign, and press Test Flight. Use Throttle + or Shift to take off, and W to pitch up.

## Open the Unreal project

1. Right-click `Aviassembly.uproject` and choose **Generate Visual Studio project files**.
2. Open the solution and build the **Development Editor** target.
3. Open `Aviassembly.uproject`.
4. Press Play.

The project starts on the engine Entry map. The hangar, islands, lighting, and aircraft are spawned when play begins.

## Controls

### Hangar

| Input | Action |
| --- | --- |
| Mouse | Look |
| WASD | Move the camera |
| Space / Ctrl | Raise or lower the camera |
| Left click | Place the selected part, or press a menu button |
| Right click or Delete | Remove a part |
| R | Rotate the part by 90 degrees |
| M | Toggle mirror placement |
| Z | Undo |
| P | Cycle paint |

Wheels, fuel tanks, and pontoons snap to the lower grid. The tail fin snaps above the fuselage. Other parts snap to the fuselage row.

### Flight

| Input | Action |
| --- | --- |
| W / S | Pitch |
| A / D | Roll |
| Q / E | Yaw |
| Left Shift / Left Ctrl | Throttle up / down |
| Space | Brake on the ground |
| G | Retract or extend gear |
| F | Scoop water while low over the sea |
| V | Drop water |
| C | Toggle chase and nose camera |
| X | Toggle auto-steer |
| R | Reset to the departure runway |
| Esc | Pause |

Hold Shift to take off, pull up with W once the speed is above the stall speed, and land gently on a runway with the gear down. Fragile cargo fails if the landing is too hard. Perishable cargo has a timer. A seaplane needs two pontoons to sit on the water.

## Project layout

- `Source/Aviassembly/AviPartCatalog.*` — part stats and unlock tiers
- `Source/Aviassembly/AviAircraftDesign.*` — grid placement, balance, and saved designs
- `Source/Aviassembly/AviFlightModel.*` — lift, drag, thrust, stall, ground handling, and crashes
- `Source/Aviassembly/AviWorldBuilder.*` — islands, runways, ocean, and the fire
- `web/models/*.glb` — original aircraft-part, hangar, tower, and tree models used by the browser build
- `tools/build_models.py` — regenerates those GLB files
- `Source/Aviassembly/AviGameMode.*` — menu, hangar, missions, and flight flow
- `Saved/AviSave.json` — campaign progress, written after play on a machine that has run the game

## License note

Aviassembly is a game by Jelle Booij. This repository is an independent fan recreation for study and play, and it is not affiliated with the original developer.
