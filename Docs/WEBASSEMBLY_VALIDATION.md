# WebAssembly build validation

The WebAssembly workflow compiles the complete portable C++17 gameplay core and the browser bridge using Emscripten.

The bridge deliberately initializes classes with explicit constructors (for example, `Health{100}` and `EnemyCombatAI{}`) rather than relying on implicit default initialization. It also uses the existing perception-memory component to preserve last-known visual and audio target positions.

The CI smoke test exercises:
- sprint and crouch movement state from `FirstPersonController`;
- weapon cadence, cooldown, spread and recoil from `WeaponCombat`;
- enemy combat-state transitions and remembered target positions from `EnemyPerceptionMemory` and `EnemyCombatAI`;
- player and enemy damage through `Health`.

A successful compile alone is not considered sufficient: the Node-based smoke test must pass before the compiled module is accepted. The browser remains in fallback mode if the generated module is not available.
