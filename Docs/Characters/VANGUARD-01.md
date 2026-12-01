# VANGUARD-01 — Character Concept Specification

**Project:** NOVA: FRONTIER  
**Faction:** FRONTIER VANGUARD  
**Unit ID:** VANGUARD-01  
**Role:** Primary playable human combatant  
**Status:** Concept-art direction / pre-production

## Character identity

VANGUARD-01 is a human soldier wearing a fully enclosed, powered combat suit. The character is not an android, cyborg, or autonomous robot. The human remains the operator; the armour provides protection, mobility assistance, environmental sealing, and tactical information.

## Visual direction

- **Silhouette:** Broad, readable shoulder and chest armour; athletic human proportions; reinforced forearms, thighs, knees, and shins.
- **Primary materials:** Graphite-black and gunmetal segmented plates over a dark flexible undersuit.
- **Accent lighting:** Restrained cyan-blue light strips at the helmet visor, chest power indicator, shoulders, forearms, thighs, and backpack.
- **Helmet:** Fully sealed angular helmet with a continuous cyan visor. No exposed face in the standard combat configuration.
- **Chest:** Circular cyan power/status element centred on the upper torso, surrounded by layered protective plates.
- **Back:** Compact power/thermal-management pack, vertical cyan status strips, service panels, and reinforced spine protection.
- **Equipment:** Modular belt pouches, holster attachment points, magnetic utility mounts, and a compact radio/antenna assembly.
- **Surface finish:** Realistic hard-surface construction with subtle edge wear, scratches, dust, and field repairs. Avoid excessive glowing lines or ornamental details.

## Required turnaround views

1. **Front:** Neutral A-pose or relaxed military stance; show helmet, chest core, shoulder armour, gauntlets, belt, thigh plates, knee guards, and boots.
2. **Side:** Show armour thickness, helmet profile, chest depth, backpack silhouette, elbow/knee articulation, and boot construction.
3. **Back:** Show backpack, rear helmet shell, shoulder-blade protection, spine plates, belt equipment, rear thigh and calf armour.

All three views must depict the same character, proportions, armour segmentation, materials, and light placement.

## Removable helmet and breathable-environment system

The helmet is a detachable, player-controlled component of the powered armour, not a permanently sealed head. This rule applies to FRONTIER VANGUARD human characters unless a character-specific story reason states otherwise.

### Player behaviour

- The player can issue a **remove helmet** action at any time when the character is able to perform the interaction.
- The player can issue a **equip helmet** action to reseal the helmet.
- In safe, breathable environments, the soldier may keep the helmet off indefinitely; the human face and facial animation set are visible.
- In hazardous environments, the helmet must be equipped and its life-support seal engaged before exposure.
- If the player attempts to remove the helmet in an unsafe atmosphere, show a clear warning and require confirmation; do not silently expose the character.
- Helmet removal/equip must have a readable animation, audio cue, and HUD state change.

### Environmental rules

- **Breathable:** Normal oxygen and safe atmospheric composition. Helmet may be removed.
- **Low oxygen:** Helmet required; life-support oxygen is consumed while outside a safe breathable zone.
- **Toxic / contaminated:** Helmet seal and filtration required. The HUD identifies the hazard.
- **Vacuum / extreme pressure:** Helmet and full environmental protection required; helmet removal is blocked or causes a critical emergency only if the game mission explicitly permits that risk.

### Gameplay and presentation

- Show a clear helmet status indicator: ON / OFF / SEALING / OXYGEN LOW.
- Use environmental sensors and warning audio before the player reaches a lethal exposure threshold.
- Keep the face, hair, head mesh, helmet interior, and neck seal as separate production-ready components.
- Helmet-off animations must blend cleanly into idle, movement, aiming, and dialogue. First-person and third-person states must stay synchronized.
- NPC friendly soldiers may also remove helmets in safe hubs, briefings, and breathable locations to reinforce that they are human.

### Character production requirements

- Create two validated visual states: helmet equipped and helmet removed.
- The helmet must attach to a defined head socket and support a visible stow/holster location or compact magnetic back attachment.
- Build facial blendshapes or an equivalent facial animation solution for dialogue and expressions.
- Do not make helmet removal alter the underlying human identity, body proportions, or armour silhouette.

## Gameplay readability

- Cyan illumination identifies friendly FRONTIER VANGUARD equipment.
- Armour mass should communicate protection without making the character look like a giant mech.
- Keep the head, hands, elbows, knees, and feet articulated for human animation.
- The player must remain visually distinct from enemy cyborgs: no exposed mechanical limbs, asymmetrical grafts, or corrupted red/orange enemy lighting.

## Animation and modelling notes

- Build the body around a human skeletal rig; armour plates are attached as rigid or semi-rigid components.
- Preserve joint clearance at shoulders, elbows, hips, knees, and ankles.
- Plan separate first-person arms/weapon presentation and third-person full-body mesh.
- Use material instances for armour wear, dirt, and cyan emissive intensity.
- Provide lower-detail LODs and texture budgets suitable for the Android target; do not make Nanite or Lumen a required baseline.

## Initial production checklist

- [ ] Front / side / back approved turnaround
- [ ] Human anatomy and armour proportions approved
- [ ] Helmet and chest module detailed
- [ ] Backpack and rear armour detailed
- [ ] High-poly sculpt completed
- [ ] Game-ready retopology and UVs completed
- [ ] PBR material set completed
- [ ] Human skeletal rig and armour attachments completed
- [ ] Idle, walk, run, crouch, aim, fire, reload, and hit reactions tested
- [ ] Windows and Android performance validation completed

## Scope note

This document defines the character concept and production requirements. It is not a finished 3D model, rig, animation set, or in-game implementation. The approved visual turnaround is maintained as a separate concept-art image.
