# NOVA: FRONTIER — Art Bible v1

> Status: Pre-production concept specification. These are original design proposals, not finished 2D/3D assets or implemented game content.
> Scope: Human player characters, cyborg and robotic enemies, natural/environmental biomes, and weapons.

## 1. Core visual identity

**Creative direction:** grounded military science fiction with mysterious frontier-world atmosphere. Silhouettes must be readable at gameplay distance. Technology should look engineered and functional rather than ornamental.

**Primary palette**
- Human Vanguard: graphite / matte black armour, cool steel edges, cyan-blue status lights.
- Cyborg hostiles: worn gunmetal, exposed synthetic tendons, muted amber warning lights and restrained red threat indicators.
- Autonomous robots: industrial titanium, ceramic armour, hazard markings, red or amber optical sensors.
- Nature: deep greens, mineral greys, pale fog, bioluminescent cyan used sparingly.
- Weapon identity: dark alloys, visible mechanical function, small faction-colour indicators.

**Art rules**
- No direct copying of NOVA, Halo, Crysis or other existing game designs. Use them only as broad genre references.
- Every asset needs a clear gameplay purpose, readable silhouette, scale reference, material definition and performance tier.
- Keep visual effects readable; avoid excessive bloom, tiny high-frequency details and full-screen colour washes.
- All final meshes, textures, animations, audio and logos must be original or properly licensed with provenance recorded.

## 2. Human faction — FRONTIER VANGUARD

All player-side combat characters are human beings wearing fully enclosed powered combat armour. The armour is not a robot body and does not replace the human character.

### 2.1 Standard player operator — VANGUARD-01
- Role: primary campaign protagonist / adaptable assault specialist.
- Silhouette: athletic human proportions, sealed helmet, reinforced chest and shoulder plates, compact powered frame.
- Armour: layered graphite ceramic-composite plates over a flexible black undersuit.
- Helmet: opaque visor with cyan HUD slit, side-mounted comms and a small rear power module.
- Details: chest life-support readout, forearm interface, utility belt, magnetic boot locks.
- Animation: human weight and momentum; armour servos subtly assist starts, stops and heavy landings.
- Variants: scout, assault, breacher and support kits using the same base body to reduce production cost.

### 2.2 Supporting human operators
- **MIRA-04 / Recon:** lighter armour, sensor mast, compact rifle, survey equipment.
- **BRIGGS-07 / Breacher:** heavier shoulder and forearm plates, shotgun, door-charge tools.
- **SATO-02 / Field Engineer:** medium armour, repair pack, deployable diagnostic drone.
- **COMMANDER VALE:** senior field commander; distinctive helmet crest and command markings, but still practical combat armour.

### 2.3 Human character production requirements
- One shared base skeleton for the human faction.
- Modular helmet, torso, arms, legs, backpack and armour attachments.
- First-person arms and weapon-hold poses are separate presentation requirements.
- Required animations: idle, walk, sprint, crouch, jump, land, reload, weapon swap, hit reaction, interact, death.
- Avoid unnecessary unique body variants until the first mission is playable.

## 3. Enemy faction A — CYBORGS

Cyborgs were once human. Their bodies have been forcibly or voluntarily integrated with machine systems. They should remain visibly distinct from fully robotic units.

### 3.1 CY-01 — Converted Rifleman
- Role: baseline ranged infantry.
- Silhouette: recognizably human, uneven shoulder profile, one reinforced mechanical arm.
- Visuals: damaged combat clothing beneath partial metal plating; one artificial eye with amber glow.
- Behaviour: takes cover, fires controlled bursts, advances with nearby allies.
- Weak point: exposed power conduit at the upper back when flanking.

### 3.2 CY-02 — Augmented Stalker
- Role: fast flanker.
- Silhouette: lean frame, digitigrade mechanical lower legs, narrow profile.
- Visuals: minimal armour, exposed synthetic cables, dim red sensor strip.
- Behaviour: uses side routes, short bursts of speed and close-range attacks.
- Counterplay: predictable recovery after a high-speed lunge.

### 3.3 CY-03 — Heavy Enforcer
- Role: armoured frontline threat.
- Silhouette: broad torso, reinforced arms, heavy shoulder assembly.
- Visuals: layered industrial plates, hydraulic supports, visible heat vents.
- Behaviour: suppresses player movement and protects weaker units.
- Counterplay: slow turning, vent exposure after sustained fire, flanking.

### 3.4 CY-04 — Signal Adept
- Role: support / electronic warfare.
- Silhouette: human frame with a raised antenna and backpack array.
- Visuals: pulsing amber nodes and a damaged visor.
- Behaviour: disrupts nearby robot targeting or calls reinforcements; avoids direct combat.
- Counterplay: prioritize and interrupt its signal channel.

## 4. Enemy faction B — AUTONOMOUS ROBOTS

Robots are purpose-built machines, not converted humans. Their proportions and movement should communicate their function.

### 4.1 DR-01 — Survey Drone
- Role: scout and alarm unit.
- Silhouette: compact hovering body with three stabilizer arms.
- Behaviour: scans, marks targets and alerts nearby units.
- Counterplay: fragile, but dangerous if allowed to report the player's position.

### 4.2 MR-02 — Patrol Unit
- Role: standard robotic infantry.
- Silhouette: medium-height biped with a narrow waist and angular shoulder plates.
- Behaviour: patrols routes, investigates noise, fires accurate short bursts.
- Counterplay: exposed sensor cluster and predictable search pattern.

### 4.3 BR-03 — Siege Walker
- Role: heavy area-denial enemy.
- Silhouette: four-legged low centre of gravity, armoured central chassis and visible weapon mount.
- Behaviour: advances slowly, anchors itself before firing and controls open spaces.
- Counterplay: attack leg joints or rear cooling assembly while it is anchored.

### 4.4 HX-04 — Hunter Unit
- Role: elite pursuit enemy.
- Silhouette: tall, narrow humanoid machine with long forearms and reverse-jointed legs.
- Behaviour: tracks the player, uses vertical routes and pressures isolated targets.
- Counterplay: interrupt its charge and exploit its landing recovery.

### 4.5 TITAN-01 — Prototype War Machine (boss)
- Role: major campaign boss.
- Silhouette: large industrial combat platform with a central reactor housing and detachable weapon modules.
- Encounter phases: shielded advance, exposed cooling cycle, damaged mobility phase.
- Arena design: multiple cover heights, readable hazard zones and safe repositioning routes.
- Boss mechanics must be telegraphed clearly; avoid unavoidable damage.

## 5. Environments and nature

The frontier world should feel beautiful, dangerous and scientifically unfamiliar without relying on generic fantasy scenery.

### 5.1 Verdant Reach — overgrown frontier
- Dense alien-conifer forest, broad-leaf ground cover, wet stone and shallow streams.
- Human structures: abandoned survey stations, landing pads and damaged sensor towers.
- Gameplay: medium visibility, flanking paths, environmental sound clues.
- Lighting: soft canopy light, cool mist and restrained bioluminescent details.

### 5.2 The Glass Barrens — mineral desert
- Wind-carved rock, reflective mineral formations, dust storms and deep ravines.
- Human structures: extraction rigs, convoy wrecks and buried research equipment.
- Gameplay: long sightlines, sniper threats and limited hard cover.
- Lighting: harsh daylight, strong silhouettes and dust-based visibility changes.

### 5.3 Meridian Research Complex — abandoned facility
- Modular laboratories, sealed test chambers, server halls and maintenance tunnels.
- Environmental storytelling: emergency logs, damaged equipment and traces of evacuation.
- Gameplay: close-quarters combat, doors, vertical service routes and power restoration objectives.
- Lighting: emergency amber, cold work lights and selective cyan instrument displays.

### 5.4 Ironfall Foundry — robot manufacturing zone
- Assembly lines, robotic arms, molten-material channels and cargo elevators.
- Gameplay: moving machinery as timed hazards, robot deployment bays and multi-level combat.
- Keep hazards visually telegraphed and provide alternate routes.

### 5.5 The Rift — signal anomaly zone
- Distorted rock formations, suspended debris, unusual atmospheric refraction and signal-driven light phenomena.
- This is a mystery location, not a fantasy magic realm.
- Use visual distortion sparingly to preserve aiming and motion comfort.

## 6. Weapon design roster

Weapons should be data-driven and share a common first-person handling framework. The following are fictional game weapons.

| ID | Weapon | Role | Visual identity |
|---|---|---|---|
| W-01 | Kestrel Assault Rifle | balanced primary | compact bullpup frame, cyan ammo/status strip |
| W-02 | Rook Burst Rifle | precision mid-range | three-round selector, reinforced barrel |
| W-03 | Longbow Rail Rifle | long-range precision | long magnetic rail assembly, restrained charge indicator |
| W-04 | Breach-12 Shotgun | close-range | short reinforced barrel, heavy pump mechanism |
| W-05 | Viper SMG | mobile close-range | compact frame, high-capacity magazine |
| W-06 | Bastion LMG | sustained suppression | heavy feed system, visible barrel cooling |
| W-07 | Arc Projector | anti-machine utility | insulated prongs and visible energy chamber |
| W-08 | Pike Launcher | heavy anti-armour | shoulder-fired guided projectile system |

### Weapon handling and readability
- Each weapon needs a unique silhouette, reload motion, firing cadence, recoil profile, sound identity and HUD icon.
- Use shared attachment points for sights, muzzle devices and under-barrel modules where appropriate.
- Define hip-fire and aimed-fire behaviour separately.
- Keep muzzle flash, projectile trails and hit effects readable on both Windows and Android.
- Balance weapons through gameplay testing, not fictional damage numbers alone.

## 7. Shared visual and technical standards

### Scale and modularity
- Establish one human height reference and use it for all doors, cover, props and enemy rigs.
- Human armour pieces should be modular and interchangeable.
- Robot limbs, sensors and armour panels should support damage-state variants only where they affect gameplay.

### Material language
- Human armour: matte ceramic, fabric undersuit, brushed metal edges.
- Cyborgs: scarred metal, synthetic polymer, exposed cable bundles and worn organic surfaces.
- Robots: industrial alloy, ceramic panels, service labels and heat-discoloured vents.
- Nature: physically varied roughness, wet/dry surfaces and restrained emissive flora.

### Performance tiers
- **High (Windows):** full material layers, selective decals, higher shadow and particle quality.
- **Medium (Windows / capable Android):** reduced material complexity, fewer particles and simplified shadows.
- **Low (baseline Android):** simplified materials, baked or inexpensive lighting where suitable, reduced foliage density, fewer transparent effects.
- Use LODs, sensible collision meshes, texture streaming and instancing for repeated foliage/props.
- Do not assume Nanite or Lumen for the Android baseline.

### Asset naming proposal
- Characters: CHR_HUM_Vanguard01, CHR_CY_CY01_Rifleman, CHR_ROB_MR02_Patrol.
- Weapons: WPN_Kestrel_AR, WPN_Longbow_Rail.
- Environments: ENV_VerdantReach, ENV_MeridianLab.
- Props: PRP_ResearchConsole, PRP_RobotAssemblyArm.
- Materials: MAT_Human_Armour_Graphite, MAT_Robot_Titanium_Worn.

## 8. First vertical-slice asset scope

Do not build the entire roster before gameplay is proven. The first playable mission should use this limited set:

1. VANGUARD-01 player armour (one modular set).
2. CY-01 Converted Rifleman.
3. MR-02 Patrol Unit.
4. DR-01 Survey Drone.
5. Kestrel Assault Rifle.
6. Breach-12 Shotgun.
7. One Verdant Reach outdoor section.
8. One Meridian Research Complex interior section.
9. A small shared kit of doors, cover, consoles, crates and lights.

**Acceptance checks:** assets import correctly in the selected engine; scale and collision are verified; LODs and texture budgets are checked; animations are tested in-game; provenance and license are recorded. A concept specification or generated preview is not a finished, game-ready asset.

## 9. Production sequence

1. Approve this art direction and the first-slice roster.
2. Create 2D silhouette sheets and front/side/back character turnarounds.
3. Create weapon silhouette and first-person blockout sheets.
4. Greybox the two first-slice environments.
5. Produce one representative human, one cyborg and one robot prototype.
6. Validate import, rigging, materials and performance in the chosen engine.
7. Expand the roster only after the first combat encounter is playable.

---
**Document status:** Art direction proposal v1. No 3D models, textures, animations or playable assets are claimed to have been produced by this document.


## Universal friendly-human helmet rule

All FRONTIER VANGUARD human operators use detachable powered helmets. In breathable environments they may remove them and breathe normally; in low-oxygen, toxic, contaminated, vacuum, or otherwise hazardous environments the helmet and life-support seal are required. Helmet on/off states must be supported in character models, animations, HUD, and environmental gameplay logic. Friendly operators remain humans in armour, not robots or cyborgs.
