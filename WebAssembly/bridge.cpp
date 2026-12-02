#include "FirstPersonController.h"
#include "GameRules.h"
#include "WeaponCombat.h"
#include "EnemyCombatAI.h"
#include "EnemyPerceptionMemory.h"

#include <array>
#include <algorithm>
#include <emscripten/emscripten.h>

namespace {
using namespace novafrontier;

PlayerConfig make_player_config() {
    PlayerConfig config{};
    config.minimum_pitch = -31.5F;
    config.maximum_pitch = 25.8F;
    return config;
}
FirstPersonController player{make_player_config()};
WeaponCombat make_weapon() {
    WeaponCombatConfig config{};
    config.ammunition.magazine_capacity = 1000000;
    config.ammunition.reserve_ammo = 1000000;
    config.rounds_per_minute = 420.0F;
    config.base_spread_degrees = 0.25F;
    config.maximum_spread_degrees = 2.2F;
    config.spread_per_shot_degrees = 0.22F;
    config.spread_recovery_degrees_per_second = 1.8F;
    config.recoil_pitch_degrees = 0.42F;
    return WeaponCombat(config);
}
WeaponCombat weapon = make_weapon();
Health player_health{100};
std::array<Health, 6> enemy_health{Health{100}, Health{100}, Health{100}, Health{100}, Health{100}, Health{100}};
std::array<EnemyCombatAI, 6> enemy_ai{EnemyCombatAI{}, EnemyCombatAI{}, EnemyCombatAI{}, EnemyCombatAI{}, EnemyCombatAI{}, EnemyCombatAI{}};
std::array<EnemyPerceptionMemory, 6> enemy_memory{EnemyPerceptionMemory{}, EnemyPerceptionMemory{}, EnemyPerceptionMemory{}, EnemyPerceptionMemory{}, EnemyPerceptionMemory{}, EnemyPerceptionMemory{}};
std::array<EnemyPerceptionFrame, 6> enemy_frames{};
PlayerFrameState player_state{};
WeaponShotFeedback last_shot{};
}

extern "C" {
EMSCRIPTEN_KEEPALIVE void nf_reset() {
    player = FirstPersonController{make_player_config()};
    weapon = make_weapon();
    player_health.reset();
    for (auto& health : enemy_health) health.reset();
    for (auto& ai : enemy_ai) ai.reset();
    for (auto& memory : enemy_memory) memory.reset();
    for (auto& frame : enemy_frames) frame = {};
    player_state = player.state();
    last_shot = {};
}

EMSCRIPTEN_KEEPALIVE void nf_player_set_view(float yaw_degrees, float pitch_degrees) {
    player.reset_view(yaw_degrees, pitch_degrees);
    player_state = player.state();
}

EMSCRIPTEN_KEEPALIVE void nf_player_update(float strafe, float forward,
    float look_x_degrees, float look_y_degrees, int sprint, int crouch_toggle,
    int jump, int grounded, float delta_seconds) {
    (void)delta_seconds; // The controller is frame-input based; movement integration stays in Three.js.
    PlayerInputFrame input{};
    input.move = {strafe, forward};
    input.look = {look_x_degrees, look_y_degrees};
    input.sprint_held = sprint != 0;
    input.crouch_toggle_pressed = crouch_toggle != 0;
    input.jump_pressed = jump != 0;
    player_state = player.update(input, grounded != 0);
}

EMSCRIPTEN_KEEPALIVE float nf_player_yaw() { return player_state.yaw_degrees; }
EMSCRIPTEN_KEEPALIVE float nf_player_pitch() { return player_state.pitch_degrees; }
EMSCRIPTEN_KEEPALIVE float nf_player_speed() { return player_state.movement_speed; }
EMSCRIPTEN_KEEPALIVE float nf_player_move_x() { return player_state.normalized_move.x; }
EMSCRIPTEN_KEEPALIVE float nf_player_move_y() { return player_state.normalized_move.y; }
EMSCRIPTEN_KEEPALIVE float nf_player_jump_velocity() { return player_state.jump_velocity; }
EMSCRIPTEN_KEEPALIVE int nf_player_sprinting() { return player_state.sprinting ? 1 : 0; }
EMSCRIPTEN_KEEPALIVE int nf_player_crouched() { return player_state.crouched ? 1 : 0; }

EMSCRIPTEN_KEEPALIVE void nf_weapon_tick(float delta_seconds) { weapon.tick(std::max(0.0F, delta_seconds)); }
EMSCRIPTEN_KEEPALIVE int nf_weapon_fire() {
    last_shot = weapon.try_fire();
    return last_shot.fired ? 1 : 0;
}
EMSCRIPTEN_KEEPALIVE float nf_weapon_spread() { return last_shot.spread_degrees; }
EMSCRIPTEN_KEEPALIVE float nf_weapon_recoil() { return last_shot.recoil_pitch_degrees; }

EMSCRIPTEN_KEEPALIVE int nf_enemy_update(int index, int player_visible, int noise_heard,
    float player_x_cm, float player_y_cm, float player_z_cm,
    float player_distance_cm, int health, float delta_seconds) {
    if (index < 0 || index >= static_cast<int>(enemy_ai.size())) return 5;
    EnemyObservation observation{};
    observation.player_visible = player_visible != 0;
    observation.player_position = {player_x_cm, player_y_cm, player_z_cm};
    observation.player_distance_cm = std::max(0.0F, player_distance_cm);
    observation.noise_heard = noise_heard != 0;
    observation.noise_position = observation.player_position;
    observation.noise_distance_cm = observation.player_distance_cm;
    observation.health = std::max(0, health);
    const auto slot = static_cast<std::size_t>(index);
    enemy_frames[slot] = enemy_memory[slot].update(observation, std::max(0.0F, delta_seconds));
    const auto decision = enemy_ai[slot].update(enemy_frames[slot].ai_input,
        std::max(0.0F, delta_seconds));
    return static_cast<int>(decision.state);
}
EMSCRIPTEN_KEEPALIVE int nf_enemy_has_target(int index) {
    if (index < 0 || index >= static_cast<int>(enemy_frames.size())) return 0;
    const auto& frame = enemy_frames[static_cast<std::size_t>(index)];
    return (frame.has_last_known_player || frame.has_last_heard_position) ? 1 : 0;
}
EMSCRIPTEN_KEEPALIVE float nf_enemy_target_x(int index) {
    if (index < 0 || index >= static_cast<int>(enemy_frames.size())) return 0.0F;
    const auto& frame = enemy_frames[static_cast<std::size_t>(index)];
    const bool heard_is_newer = frame.has_last_heard_position &&
        (!frame.has_last_known_player || frame.last_heard_age_seconds < frame.last_seen_age_seconds);
    if (heard_is_newer) return frame.last_heard_position.x;
    return frame.has_last_known_player ? frame.last_known_player_position.x : 0.0F;
}
EMSCRIPTEN_KEEPALIVE float nf_enemy_target_y(int index) {
    if (index < 0 || index >= static_cast<int>(enemy_frames.size())) return 0.0F;
    const auto& frame = enemy_frames[static_cast<std::size_t>(index)];
    const bool heard_is_newer = frame.has_last_heard_position &&
        (!frame.has_last_known_player || frame.last_heard_age_seconds < frame.last_seen_age_seconds);
    if (heard_is_newer) return frame.last_heard_position.y;
    return frame.has_last_known_player ? frame.last_known_player_position.y : 0.0F;
}
EMSCRIPTEN_KEEPALIVE float nf_enemy_target_z(int index) {
    if (index < 0 || index >= static_cast<int>(enemy_frames.size())) return 0.0F;
    const auto& frame = enemy_frames[static_cast<std::size_t>(index)];
    const bool heard_is_newer = frame.has_last_heard_position &&
        (!frame.has_last_known_player || frame.last_heard_age_seconds < frame.last_seen_age_seconds);
    if (heard_is_newer) return frame.last_heard_position.z;
    return frame.has_last_known_player ? frame.last_known_player_position.z : 0.0F;
}
EMSCRIPTEN_KEEPALIVE int nf_enemy_damage(int index, int damage) {
    if (index < 0 || index >= static_cast<int>(enemy_health.size())) return 0;
    return enemy_health[static_cast<std::size_t>(index)].apply_damage(std::max(0, damage)).health_after;
}
EMSCRIPTEN_KEEPALIVE int nf_enemy_health(int index) {
    if (index < 0 || index >= static_cast<int>(enemy_health.size())) return 0;
    return enemy_health[static_cast<std::size_t>(index)].current();
}
EMSCRIPTEN_KEEPALIVE int nf_player_damage(int damage) {
    return player_health.apply_damage(std::max(0, damage)).health_after;
}
EMSCRIPTEN_KEEPALIVE int nf_player_health() { return player_health.current(); }
}
