# NovaFrontier Browser FPS Prototype

A lightweight Three.js browser combat prototype. The renderer stays in Three.js while the player controller, weapon rules, enemy combat states, and health rules run in the portable C++17 core compiled to WebAssembly.

## Play

- GitHub Pages: https://lakindusathsara44-bit.github.io/NovaFrontier/Prototype/
- Serve the repository over HTTP. Do not open the page with `file://`; ES modules and WebAssembly require a web server.
- The first launch requires an internet connection for Three.js, the WebAssembly build, and the selected external CC0 GLB assets.

## Controls

- Desktop: WASD move, mouse aim, left click fire, right click hold to scope, Shift sprint, C crouch, Space jump, Esc pause.
- Mobile: left virtual joystick move, right-side swipe aim, hold FIRE to shoot.
- Ammunition remains unlimited in this training build.

## C++ gameplay integration

The browser imports `wasm/dist/nova_frontier_core.mjs` and its `.wasm` companion. C++ owns player movement state and look limits, weapon cadence/spread/recoil, enemy AI state transitions, enemy perception memory/last-known targets, and player/enemy health. Three.js applies those results to the scene and remains responsible for rendering, world-space movement, collision, and visual effects.

The `NovaFrontier WebAssembly Build` GitHub Actions workflow compiles the C++ core with Emscripten on pushes to `main` and `feature/**`, then commits the generated module files back to that branch. The existing branch-based GitHub Pages publishing setup can then serve the C++ core. On a local checkout, run the Emscripten command in `Docs/WEBASSEMBLY_AND_ASSETS.md` before launching if you want the C++ core active. If the module is missing, the prototype visibly reports JavaScript fallback mode.

## External assets

Vanguard-01 retains the original powered-armour character. The hostile robot, assault rifle, and arena barricades use small CC0 GLB models loaded from the asset library documented in [ASSET_CREDITS.md](./ASSET_CREDITS.md). The procedural robot and rifle remain available as fallbacks if the asset host is unavailable.

## Prototype scope

This is a training slice, not the finished NovaFrontier campaign. It has no campaign progression, save system, audio, multiplayer, or final character animation set. The C++ AI currently supplies combat states; Three.js performs the corresponding simple world movement.
