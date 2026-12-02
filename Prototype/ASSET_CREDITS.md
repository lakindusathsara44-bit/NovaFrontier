# NovaFrontier external asset credits

Vanguard-01 uses the uploaded Exo-Suit Soldier GLB, with the original custom powered-armour model retained as a fallback. The browser prototype also streams the following lightweight GLB files from the public shooter-asset-library mirror. The mirror's ATTRIBUTION.md states that its Kenney and Quaternius model collection is released under CC0 1.0 Universal.

| In-game use | GLB source | Original pack / author | License |
|---|---|---|---|
| Vanguard-01 player suit | `../exo-suit-soldier.glb` (repository root) | Exo-Suit Soldier, vinish.dev | CC BY 4.0 (attribution required) |
| Hostile robot visual | `assets/characters/q-robot-robot.glb` | Quaternius Lowpoly Robot | CC0 1.0 |
| VX-7 rifle visual | `assets/weapons/q-guns50-assaultrifle-1.glb` | Quaternius 50 Lowpoly Guns | CC0 1.0 |
| Arena cover prop | `assets/buildings/k-building-barricade-window-a.glb` | Kenney Building | CC0 1.0 |

Source mirror: https://github.com/Touhid-HZ/shooter-asset-library
License statement: https://github.com/Touhid-HZ/shooter-asset-library/blob/main/ATTRIBUTION.md

Original creators: https://kenney.nl and https://quaternius.com.
The assets are loaded from raw.githubusercontent.com at runtime rather than copied into this repository. If the upstream mirror changes or is unavailable, the prototype falls back to its procedural geometry.

Vanguard-01 Exo-Suit Soldier source: https://vinish.dev/free-3d-models/sci-fi-soldiers
The uploaded GLB is stored at the repository root and loaded by a relative URL from `Prototype/index.html`. The procedural suit remains visible until the GLB loads, so a failed download does not produce a blank character.
