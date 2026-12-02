# Browser C++ bridge and external assets

## Runtime architecture

- The existing Three.js browser prototype remains the renderer, camera, input surface, and physics integration layer.
- `WebAssembly/bridge.cpp` exposes the existing C++17 gameplay classes through a small C ABI.
- Emscripten compiles the bridge and the unchanged `Source/Core/*.cpp` implementation into `Prototype/wasm/dist/nova_frontier_core.mjs` and its matching `.wasm` module.
- The browser calls the C++ player controller, weapon fire/cooldown/spread/recoil, enemy combat state machine, enemy perception memory/last-known positions, and health rules. Three.js applies the returned decisions to the rendered scene.
- If WebAssembly is unavailable (for example, when previewing an unbuilt local checkout), the prototype keeps its existing JavaScript fallback and reports that the C++ core is offline.

## Build locally

Install Emscripten and run from the repository root:

```sh
mkdir -p Prototype/wasm/dist
em++ -std=c++17 -O3 -DNDEBUG -I Source/Core \
  WebAssembly/bridge.cpp Source/Core/*.cpp \
  -s MODULARIZE=1 -s EXPORT_ES6=1 -s EXPORT_NAME=NovaFrontierCore \
  -s ENVIRONMENT=web,worker -s ALLOW_MEMORY_GROWTH=1 -s NO_EXIT_RUNTIME=1 \
  -s EXPORTED_FUNCTIONS='["_nf_reset","_nf_player_set_view","_nf_player_update","_nf_player_yaw","_nf_player_pitch","_nf_player_speed","_nf_player_move_x","_nf_player_move_y","_nf_player_jump_velocity","_nf_player_sprinting","_nf_player_crouched","_nf_weapon_tick","_nf_weapon_fire","_nf_weapon_spread","_nf_weapon_recoil","_nf_enemy_update","_nf_enemy_has_target","_nf_enemy_target_x","_nf_enemy_target_y","_nf_enemy_target_z","_nf_enemy_damage","_nf_enemy_health","_nf_player_damage","_nf_player_health"]' \
  -o Prototype/wasm/dist/nova_frontier_core.mjs
```

Serve the repository over HTTP (not `file://`). Open `Prototype/` through a local static server or GitHub Pages. The GitHub Actions workflow compiles the C++ module on pushes to `main` and `feature/**`, then commits the generated `.mjs` and `.wasm` files back to that same branch so the existing branch-based GitHub Pages site can serve them. Pull requests compile and validate the WASM output and publish a short-lived build artifact without changing the branch.

## External 3D assets

The browser prototype loads small GLB assets on demand from the public `Touhid-HZ/shooter-asset-library` repository. Its `ATTRIBUTION.md` declares the redistributed Kenney and Quaternius models CC0 1.0. The selected robot, assault rifle, and modular barricade are loaded from their original GLB paths. Vanguard-01 keeps the existing custom powered-armour character. Procedural models remain as fallbacks if an asset host is unavailable.

- Kenney: https://kenney.nl
- Quaternius: https://quaternius.com
- Asset collection and license statement: https://github.com/Touhid-HZ/shooter-asset-library
- Quaternius Sci-Fi Essentials Kit (CC0): https://quaternius.itch.io/sci-fi-essentials-kit

The large 159 MB Quaternius pack is not copied into this repository; only lightweight GLB files are streamed from the asset library. This avoids bloating the Git repository and is suitable for the existing low-end laptop target. Asset hosting is external, so an internet connection is required for the models; the game retains its procedural fallback.

## Important boundaries

- The C++ controller returns normalized movement, sprint/crouch state, view angles, and jump velocity; Three.js still integrates position and collision.
- C++ weapon rules own fire cadence, spread accumulation/recovery, and recoil feedback. The training prototype deliberately retains unlimited ammunition.
- C++ enemy AI chooses patrol/investigate/chase/attack/search/disabled states, while C++ perception memory tracks recent visual/noise positions. Three.js moves the robot toward the C++-selected last-known target.
- The current browser prototype is still a training slice, not the finished campaign. The WebAssembly build workflow must pass and commit its generated module before the branch-based Pages site can run the C++ core.
