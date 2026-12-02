#include "FirstPersonController.h"
#include "GameRules.h"
#include "WeaponCombat.h"
#include "EnemyCombatAI.h"

#include <array>
#include <algorithm>
#include <emscripten/emscripten.h>

namespace {
using namespace novafrontier;

FirstPersonController player;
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
PlayerFrameState player_state{};
WeaponShotFeedback last_shot{};
}

extern "C" {
EMSCRIPTEN_KEEPALIVE void nf_reset() {
    player = FirstPersonController{};
    weapon = make_weapon();
    player_health.reset();
    for (auto& health : enemy_health) health.reset();
    for (auto& ai : enemy_ai) ai.reset();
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
    float player_distance_cm, int health, float delta_seconds) {
    if (index < 0 || index >= static_cast<int>(enemy_ai.size())) return 5;
    EnemyPerception perception{};
    perception.player_visible = player_visible != 0;
    perception.noise_heard = noise_heard != 0;
    perception.player_distance = std::max(0.0F, player_distance_cm);
    perception.health = std::max(0, health);
    const auto decision = enemy_ai[static_cast<std::size_t>(index)].update(
        perception, std::max(0.0F, delta_seconds));
    return static_cast<int>(decision.state);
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
