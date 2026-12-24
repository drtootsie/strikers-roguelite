#include "cage_pitch.hpp"
#include "meta_progression.hpp"
#include "tournament.hpp"
#include "xbox_cert.hpp"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

namespace {

void test_pitch_geometry() {
    strikers::PitchConfig cfg{};
    assert(std::abs(cfg.logical_width - 1280.0f) < 1e-5f);
    assert(std::abs(cfg.logical_height - 720.0f) < 1e-5f);
    assert(std::abs(cfg.center_x() - 640.0f) < 1e-5f);
    assert(std::abs(cfg.center_y() - 360.0f) < 1e-5f);

    const auto left_box = cfg.left_goal_box();
    const auto right_box = cfg.right_goal_box();
    assert(left_box.x < cfg.left);
    assert(std::abs((left_box.x + left_box.w) - cfg.left) < 1e-5f);
    assert(std::abs(right_box.x - cfg.right) < 1e-5f);
    assert(right_box.x + right_box.w <= cfg.logical_width);
    assert(cfg.goalposts().size() == 4);
}

void test_wall_ricochets() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    // Top wall ricochet
    sim.ball_mut().pos = {640.0f, cfg.top + cfg.ball_radius + 2.0f};
    sim.ball_mut().vel = {100.0f, -300.0f};
    const auto top_hit = sim.step(1.0f / 60.0f);
    assert(top_hit.hit_wall);
    assert(top_hit.scored_by == strikers::Team::None);
    assert(sim.ball().vel.y > 0.0f);
    assert(sim.ball().pos.y >= cfg.top + cfg.ball_radius - 1e-4f);

    // Bottom wall ricochet
    sim.ball_mut().pos = {640.0f, cfg.bottom - cfg.ball_radius - 2.0f};
    sim.ball_mut().vel = {-80.0f, 320.0f};
    const auto bottom_hit = sim.step(1.0f / 60.0f);
    assert(bottom_hit.hit_wall);
    assert(sim.ball().vel.y < 0.0f);
    assert(sim.ball().pos.y <= cfg.bottom - cfg.ball_radius + 1e-4f);

    // Left wall ricochet outside goal mouth (y < goal_top)
    sim.ball_mut().pos = {cfg.left + cfg.ball_radius + 2.0f, cfg.top + 40.0f};
    sim.ball_mut().vel = {-300.0f, 0.0f};
    const auto left_hit = sim.step(1.0f / 60.0f);
    assert(left_hit.hit_wall);
    assert(left_hit.scored_by == strikers::Team::None);
    assert(sim.ball().vel.x > 0.0f);
    assert(sim.ball().pos.x >= cfg.left + cfg.ball_radius - 1e-4f);

    // Right wall ricochet outside goal mouth (y > goal_bottom)
    sim.ball_mut().pos = {cfg.right - cfg.ball_radius - 2.0f, cfg.bottom - 40.0f};
    sim.ball_mut().vel = {300.0f, 0.0f};
    const auto right_hit = sim.step(1.0f / 60.0f);
    assert(right_hit.hit_wall);
    assert(right_hit.scored_by == strikers::Team::None);
    assert(sim.ball().vel.x < 0.0f);
    assert(sim.ball().pos.x <= cfg.right - cfg.ball_radius + 1e-4f);
}

void test_goalpost_deflection() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    // Aim ball directly at the right-top goalpost (cfg.right, cfg.goal_top)
    const strikers::Vec2 post{cfg.right, cfg.goal_top};
    sim.ball_mut().pos = {post.x - cfg.post_radius - cfg.ball_radius - 2.0f, post.y - 4.0f};
    sim.ball_mut().vel = {400.0f, 20.0f};

    const auto res = sim.step(1.0f / 60.0f);
    assert(res.hit_post);
    assert(res.scored_by == strikers::Team::None);
    assert(sim.ball().vel.x < 0.0f);
}

void test_goal_scoring_and_kickoff_reset() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    // Ball crosses right goal line inside goal mouth -> Left team scores
    sim.ball_mut().pos = {cfg.right + cfg.ball_radius - 1.0f, cfg.center_y()};
    sim.ball_mut().vel = {500.0f, 0.0f};
    const auto right_goal = sim.step(1.0f / 60.0f);
    assert(right_goal.scored_by == strikers::Team::Left);
    assert(sim.score_left() == 1);
    assert(sim.score_right() == 0);
    assert(sim.last_goal_team() == strikers::Team::Left);
    // Kickoff reset check
    assert(std::abs(sim.ball().pos.x - cfg.center_x()) < 1e-4f);
    assert(std::abs(sim.ball().pos.y - cfg.center_y()) < 1e-4f);
    assert(std::abs(sim.ball().vel.x) < 1e-4f);
    assert(std::abs(sim.ball().vel.y) < 1e-4f);

    // Ball crosses left goal line inside goal mouth -> Right team scores
    sim.ball_mut().pos = {cfg.left - cfg.ball_radius + 1.0f, cfg.center_y()};
    sim.ball_mut().vel = {-500.0f, 0.0f};
    const auto left_goal = sim.step(1.0f / 60.0f);
    assert(left_goal.scored_by == strikers::Team::Right);
    assert(sim.score_left() == 1);
    assert(sim.score_right() == 1);
    assert(sim.last_goal_team() == strikers::Team::Right);
    assert(std::abs(sim.ball().pos.x - cfg.center_x()) < 1e-4f);
    assert(std::abs(sim.ball().pos.y - cfg.center_y()) < 1e-4f);
}

void test_3v3_squad_formation() {
    strikers::CagePitchSimulation sim{};
    const auto& players = sim.players();
    assert(players.size() == 6);

    int left_outfield = 0;
    int left_goalie = 0;
    int right_outfield = 0;
    int right_goalie = 0;
    for (const auto& p : players) {
        assert(!p.is_stunned());
        if (p.team == strikers::Team::Left) {
            if (p.is_goalie()) {
                ++left_goalie;
            } else {
                ++left_outfield;
            }
        } else if (p.team == strikers::Team::Right) {
            if (p.is_goalie()) {
                ++right_goalie;
            } else {
                ++right_outfield;
            }
        }
    }
    assert(left_outfield == 2 && left_goalie == 1);
    assert(right_outfield == 2 && right_goalie == 1);
}

void test_electric_fence_wall_slam_stun_and_decay() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    // Sub-threshold contact should NOT stun
    auto& p0 = sim.player_mut(0);
    p0.pos = {cfg.center_x(), cfg.top + p0.radius + 1.0f};
    p0.vel = {0.0f, -100.0f};
    const auto gentle = sim.step(1.0f / 60.0f);
    assert(!gentle.player_wall_stun);
    assert(!sim.player(0).is_stunned());
    assert(!sim.any_wall_spark_active());

    // High-speed slam into top electric fence triggers stun, knockback, and wall spark
    sim.player_mut(0).pos = {cfg.center_x(), cfg.top + p0.radius + 2.0f};
    sim.player_mut(0).vel = {40.0f, -420.0f};
    const auto slam = sim.step(1.0f / 60.0f);
    assert(slam.player_wall_stun);
    assert(sim.player(0).is_stunned());
    assert(sim.player(0).stun_timer > 0.5f);
    assert(sim.player(0).vel.y > 0.0f);  // Knocked inward away from top wall
    assert(sim.any_wall_spark_active());
    assert(sim.wall_sparks()[0].side == strikers::WallSide::Top);
    assert(sim.wall_sparks()[0].timer > 0.0f);

    // While stunned, active input cannot override stun
    strikers::PlayerInput move_up{};
    move_up.move = {0.0f, -1.0f};
    sim.step(1.0f / 60.0f, move_up);
    assert(sim.player(0).is_stunned());
    assert(sim.player(0).vel.y > 0.0f);

    // Advance simulation past stun_duration + wall_spark_duration
    for (int i = 0; i < 90; ++i) {
        sim.step(1.0f / 60.0f);
    }
    assert(!sim.player(0).is_stunned());
    assert(std::abs(sim.player(0).stun_timer) < 1e-5f);
    assert(!sim.any_wall_spark_active());

    // Verify player can move again after stun decays
    sim.step(1.0f / 60.0f, move_up);
    assert(sim.player(0).vel.y < -100.0f);
}

void test_ai_goalie_crease_and_clear() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    // Place ball in right half heading toward right goal
    sim.ball_mut().pos = {cfg.right - 90.0f, cfg.goal_top + 40.0f};
    sim.ball_mut().vel = {350.0f, 0.0f};

    bool cleared = false;
    for (int i = 0; i < 30; ++i) {
        const auto res = sim.step(1.0f / 60.0f);
        if (res.goalie_cleared) {
            cleared = true;
            break;
        }
    }
    assert(cleared);
    assert(sim.ball().vel.x < -300.0f);
}

void test_pass_and_player_switch() {
    strikers::CagePitchSimulation sim{};
    assert(sim.active_left_index() == 0);

    // Off-ball A press switches active Left outfielder without passing
    strikers::PlayerInput switch_input{};
    switch_input.pass_or_switch = true;
    const auto sw1 = sim.step(1.0f / 60.0f, switch_input);
    assert(sw1.switched_player);
    assert(!sw1.pass_fired);
    assert(sim.active_left_index() == 1);

    // Move player 1 next to the ball and press A -> passes toward player 0 and switches
    sim.ball_mut().pos = {sim.player(1).pos.x + sim.player(1).radius + sim.ball().radius + 4.0f,
                          sim.player(1).pos.y};
    sim.ball_mut().vel = {0.0f, 0.0f};
    const auto pass_res = sim.step(1.0f / 60.0f, switch_input);
    assert(pass_res.pass_fired);
    assert(pass_res.switched_player);
    assert(sim.active_left_index() == 0);
    assert(sim.ball().vel.y < -400.0f);  // Directed upward toward player 0
}

void test_lob_arc_and_clearance() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    auto& p0 = sim.player_mut(0);
    p0.pos = {400.0f, 360.0f};
    p0.facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {400.0f + p0.radius + cfg.ball_radius + 4.0f, 360.0f};
    sim.ball_mut().vel = {0.0f, 0.0f};

    // Place an opposing outfielder directly in the lob path
    auto& opp = sim.player_mut(3);
    opp.pos = {560.0f, 360.0f};
    opp.vel = {0.0f, 0.0f};

    strikers::PlayerInput lob_input{};
    lob_input.lob = true;
    const auto res = sim.step(1.0f / 60.0f, lob_input);
    assert(res.lob_fired);
    assert(sim.ball().is_airborne());
    assert(sim.ball().vz > 300.0f);

    float max_z = sim.ball().z;
    bool cleared_defender = false;
    for (int i = 0; i < 60; ++i) {
        sim.step(1.0f / 60.0f);
        max_z = std::max(max_z, sim.ball().z);
        if (sim.ball().pos.x > opp.pos.x + opp.radius) {
            cleared_defender = true;
        }
    }
    assert(max_z > cfg.lob_clearance_height);
    assert(cleared_defender);
    assert(sim.ball().vel.x > 300.0f);  // Ball was not blocked by defender
}

void test_slide_tackle_body_check() {
    strikers::CagePitchSimulation sim{};
    auto& p0 = sim.player_mut(0);
    auto& opp = sim.player_mut(3);

    p0.pos = {500.0f, 360.0f};
    p0.facing = {1.0f, 0.0f};
    opp.pos = {545.0f, 360.0f};
    opp.vel = {0.0f, 0.0f};

    strikers::PlayerInput tackle_input{};
    tackle_input.move = {1.0f, 0.0f};
    tackle_input.tackle = true;

    bool hit = false;
    for (int i = 0; i < 12; ++i) {
        const auto res = sim.step(1.0f / 60.0f, (i == 0) ? tackle_input : strikers::PlayerInput{});
        if (res.tackle_hit) {
            hit = true;
            break;
        }
    }
    assert(hit);
    assert(sim.player(3).is_stunned());
    assert(sim.player(3).vel.x > 250.0f);
}

void test_charged_shot() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    auto& p0 = sim.player_mut(0);
    p0.pos = {500.0f, 360.0f};
    p0.facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {500.0f + p0.radius + cfg.ball_radius + 4.0f, 360.0f};
    sim.ball_mut().vel = {0.0f, 0.0f};

    // Hold X to full charge
    strikers::PlayerInput hold_x{};
    hold_x.charge_shot = true;
    const int charge_frames = static_cast<int>(std::ceil(cfg.shot_charge_time * 60.0f)) + 2;
    for (int i = 0; i < charge_frames; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    assert(sim.player(0).shot_charge >= 0.99f);

    // Release X to fire charged shot
    strikers::PlayerInput release_x{};
    release_x.charge_shot = false;
    const auto shot_res = sim.step(1.0f / 60.0f, release_x);
    assert(shot_res.shot_fired);
    assert(shot_res.charged_shot);
    assert(sim.ball().vel.x > cfg.player_kick_speed + 200.0f);
    assert(std::abs(sim.player(0).shot_charge) < 1e-5f);
}

void test_turbo_stamina_drain_and_regen() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    strikers::PlayerInput turbo_move{};
    turbo_move.move = {1.0f, 0.0f};
    turbo_move.turbo = true;

    for (int i = 0; i < 30; ++i) {
        sim.step(1.0f / 60.0f, turbo_move);
    }
    assert(sim.player(0).is_using_turbo);
    assert(sim.player(0).vel.x > cfg.player_speed * 1.3f);
    const float drained_stamina = sim.player(0).turbo_stamina;
    assert(drained_stamina < 0.85f);

    // Release turbo and verify stamina regenerates
    strikers::PlayerInput normal_move{};
    normal_move.move = {1.0f, 0.0f};
    normal_move.turbo = false;
    for (int i = 0; i < 30; ++i) {
        sim.step(1.0f / 60.0f, normal_move);
    }
    assert(!sim.player(0).is_using_turbo);
    assert(sim.player(0).turbo_stamina > drained_stamina);
}

void test_charged_mega_strike_multiball_and_goalie_knockback() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    auto& p0 = sim.player_mut(0);
    p0.pos = {cfg.right - 220.0f, cfg.center_y()};
    p0.facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {p0.pos.x + p0.radius + cfg.ball_radius + 4.0f, cfg.center_y()};
    sim.ball_mut().vel = {0.0f, 0.0f};

    // Place right goalie directly in front of the shot
    auto& goalie = sim.player_mut(5);
    goalie.pos = {cfg.right - cfg.goalie_crease_offset, cfg.center_y()};
    goalie.vel = {0.0f, 0.0f};

    // Hold charge_shot past shot_charge_time into mega_charge (>= threshold, < sweet spot)
    strikers::PlayerInput hold_x{};
    hold_x.charge_shot = true;
    const float target_time = cfg.shot_charge_time + cfg.mega_charge_time * (cfg.mega_strike_threshold + 0.10f);
    const int frames = static_cast<int>(std::ceil(target_time * 60.0f));
    for (int i = 0; i < frames; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    assert(sim.player(0).shot_charge >= 0.99f);
    assert(sim.player(0).mega_charge >= cfg.mega_strike_threshold);
    assert(sim.player(0).mega_charge < cfg.skill_sweet_spot_min);

    strikers::PlayerInput release_x{};
    release_x.charge_shot = false;
    const auto mega_res = sim.step(1.0f / 60.0f, release_x);
    assert(mega_res.shot_fired);
    assert(mega_res.charged_shot);
    assert(mega_res.mega_strike_fired);
    assert(!mega_res.perfect_skill_shot);
    assert(sim.ball().is_mega_strike);
    assert(sim.active_mega_ball_count() == 2);
    assert(sim.ball().vel.x >= cfg.mega_strike_speed - 5.0f);
    assert(std::abs(sim.player(0).mega_charge) < 1e-5f);

    bool knocked_back = false;
    for (int i = 0; i < 20; ++i) {
        const auto step_res = sim.step(1.0f / 60.0f);
        if (step_res.goalie_knocked_back) {
            knocked_back = true;
            break;
        }
    }
    assert(knocked_back);
    assert(sim.player(5).is_stunned());
    assert(sim.player(5).vel.x > 200.0f);
}

void test_perfect_skill_shot_timing_and_curve() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    auto& p0 = sim.player_mut(0);
    p0.pos = {480.0f, 360.0f};
    p0.facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {p0.pos.x + p0.radius + cfg.ball_radius + 4.0f, 360.0f};
    sim.ball_mut().vel = {0.0f, 0.0f};

    // Charge into the precision sweet spot [skill_sweet_spot_min, skill_sweet_spot_max]
    strikers::PlayerInput hold_x{};
    hold_x.charge_shot = true;
    const float sweet_mid = (cfg.skill_sweet_spot_min + cfg.skill_sweet_spot_max) * 0.5f;
    const float target_time = cfg.shot_charge_time + cfg.mega_charge_time * sweet_mid;
    const int frames = static_cast<int>(std::ceil(target_time * 60.0f));
    for (int i = 0; i < frames; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    assert(sim.player(0).mega_charge >= cfg.skill_sweet_spot_min);
    assert(sim.player(0).mega_charge <= cfg.skill_sweet_spot_max);

    // Release while holding downward perpendicular stick for curve spin
    strikers::PlayerInput release_curve{};
    release_curve.charge_shot = false;
    release_curve.move = {0.0f, 1.0f};
    const auto res = sim.step(1.0f / 60.0f, release_curve);
    assert(res.mega_strike_fired);
    assert(res.perfect_skill_shot);
    assert(sim.active_mega_ball_count() == 3);
    assert(sim.ball().vel.x > cfg.mega_strike_speed + 20.0f);
    assert(std::fabs(sim.ball().curve_spin) > 0.5f);

    for (int i = 0; i < 6; ++i) {
        sim.step(1.0f / 60.0f);
    }
    assert(sim.ball().vel.y > 10.0f);
}

void test_mega_ball_scores_and_resets_on_kickoff() {
    strikers::CagePitchSimulation sim{};
    const auto& cfg = sim.config();

    auto& p0 = sim.player_mut(0);
    p0.pos = {cfg.right - 160.0f, cfg.center_y()};
    p0.facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {p0.pos.x + p0.radius + cfg.ball_radius + 4.0f, cfg.center_y()};
    sim.ball_mut().vel = {0.0f, 0.0f};

    // Move goalie away so the mega-strike volley scores cleanly
    sim.player_mut(5).pos = {cfg.right - cfg.goalie_crease_offset, cfg.top + 30.0f};

    strikers::PlayerInput hold_x{};
    hold_x.charge_shot = true;
    const float target_time = cfg.shot_charge_time + cfg.mega_charge_time * 0.8f;
    const int frames = static_cast<int>(std::ceil(target_time * 60.0f));
    for (int i = 0; i < frames; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }

    strikers::PlayerInput release_x{};
    release_x.charge_shot = false;
    sim.step(1.0f / 60.0f, release_x);
    assert(sim.active_mega_ball_count() >= 2);

    bool scored = false;
    for (int i = 0; i < 20; ++i) {
        const auto res = sim.step(1.0f / 60.0f);
        if (res.scored_by == strikers::Team::Left) {
            scored = true;
            break;
        }
    }
    assert(scored);
    assert(sim.score_left() == 1);
    assert(sim.active_mega_ball_count() == 0);
    assert(!sim.ball().is_mega_strike);
}

void test_powerup_freeze_field_and_speed_boots() {
    strikers::PitchConfig cfg{};
    cfg.auto_spawn_crates = false;
    strikers::CagePitchSimulation sim{cfg};

    // Freeze Field crate at player 0's position
    assert(sim.spawn_powerup_crate(strikers::PowerUpType::FreezeField, sim.player(0).pos));
    assert(sim.active_powerup_crate_count() == 1);

    const auto freeze_res = sim.step(1.0f / 60.0f);
    assert(freeze_res.powerup_collected == strikers::PowerUpType::FreezeField);
    assert(freeze_res.powerup_collector_team == strikers::Team::Left);
    assert(sim.active_powerup_crate_count() == 0);
    assert(!sim.player(0).is_frozen());
    assert(sim.player(3).is_frozen());
    assert(sim.player(4).is_frozen());
    assert(sim.player(5).is_frozen());

    // Speed Boots crate at player 0's position
    assert(sim.spawn_powerup_crate(strikers::PowerUpType::SpeedBoots, sim.player(0).pos));
    const auto boots_res = sim.step(1.0f / 60.0f);
    assert(boots_res.powerup_collected == strikers::PowerUpType::SpeedBoots);
    assert(sim.player(0).has_speed_boost());

    strikers::PlayerInput move_right{};
    move_right.move = {1.0f, 0.0f};
    move_right.turbo = true;
    sim.step(1.0f / 60.0f, move_right);
    assert(sim.player(0).vel.x > cfg.player_speed * 1.4f);
    assert(std::abs(sim.player(0).turbo_stamina - 1.0f) < 1e-5f);
}

void test_powerup_shockwave_and_giant_ball() {
    strikers::PitchConfig cfg{};
    cfg.auto_spawn_crates = false;
    strikers::CagePitchSimulation sim{cfg};

    // Place opponent 3 within shockwave radius of player 0
    sim.player_mut(0).pos = {500.0f, 360.0f};
    sim.player_mut(3).pos = {580.0f, 360.0f};
    sim.player_mut(3).vel = {0.0f, 0.0f};
    assert(sim.spawn_powerup_crate(strikers::PowerUpType::Shockwave, sim.player(0).pos));

    const auto shock_res = sim.step(1.0f / 60.0f);
    assert(shock_res.powerup_collected == strikers::PowerUpType::Shockwave);
    assert(sim.shockwave_fx_timer() > 0.0f);
    assert(sim.player(3).is_stunned());
    assert(sim.player(3).vel.x > 300.0f);

    // Giant Ball crate
    assert(sim.spawn_powerup_crate(strikers::PowerUpType::GiantBall, sim.player(0).pos));
    const auto giant_res = sim.step(1.0f / 60.0f);
    assert(giant_res.powerup_collected == strikers::PowerUpType::GiantBall);
    assert(sim.giant_ball_timer() > 0.0f);
    assert(sim.ball().radius > cfg.ball_radius * 2.0f);

    // Advance past giant_ball_duration and verify ball radius restores
    const int expire_frames = static_cast<int>(std::ceil(cfg.giant_ball_duration * 60.0f)) + 5;
    for (int i = 0; i < expire_frames; ++i) {
        sim.step(1.0f / 60.0f);
    }
    assert(std::abs(sim.giant_ball_timer()) < 1e-5f);
    assert(std::abs(sim.ball().radius - cfg.ball_radius) < 1e-4f);
}

void test_captain_draft_profiles_and_hyper_strikes() {
    strikers::PitchConfig cfg{};
    cfg.auto_spawn_crates = false;
    strikers::CagePitchSimulation sim{cfg};

    // Enforcer has larger radius and slower movement than Speedster
    sim.select_left_captain(strikers::CaptainType::Enforcer);
    assert(sim.left_captain() == strikers::CaptainType::Enforcer);
    const float enforcer_radius = sim.player(0).radius;
    strikers::PlayerInput move_right{};
    move_right.move = {1.0f, 0.0f};
    sim.step(1.0f / 60.0f, move_right);
    const float enforcer_vx = sim.player(0).vel.x;

    sim.select_left_captain(strikers::CaptainType::Speedster);
    assert(sim.left_captain() == strikers::CaptainType::Speedster);
    const float speedster_radius = sim.player(0).radius;
    sim.step(1.0f / 60.0f, move_right);
    const float speedster_vx = sim.player(0).vel.x;

    assert(enforcer_radius > cfg.player_radius);
    assert(speedster_radius < cfg.player_radius);
    assert(speedster_vx > enforcer_vx);

    // Test Speedster Hyper Blitz grants speed boost on Mega-Strike
    sim.reset_kickoff();
    auto& p0 = sim.player_mut(0);
    p0.pos = {480.0f, 360.0f};
    p0.facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {p0.pos.x + p0.radius + cfg.ball_radius + 4.0f, 360.0f};
    sim.ball_mut().vel = {0.0f, 0.0f};

    strikers::PlayerInput hold_x{};
    hold_x.charge_shot = true;
    for (int i = 0; i < 65; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    strikers::PlayerInput release_x{};
    release_x.charge_shot = false;
    const auto blitz_res = sim.step(1.0f / 60.0f, release_x);
    assert(blitz_res.mega_strike_fired);
    assert(blitz_res.hyper_strike_type == strikers::HyperStrikeType::HyperBlitz);
    assert(sim.player(0).has_speed_boost());

    // Test Playmaker Phantom Curve
    sim.select_left_captain(strikers::CaptainType::Playmaker);
    sim.reset_kickoff();
    sim.player_mut(0).pos = {480.0f, 360.0f};
    sim.player_mut(0).facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {480.0f + sim.player(0).radius + cfg.ball_radius + 4.0f, 360.0f};
    sim.ball_mut().vel = {0.0f, 0.0f};
    for (int i = 0; i < 65; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    const auto curve_res = sim.step(1.0f / 60.0f, release_x);
    assert(curve_res.mega_strike_fired);
    assert(curve_res.hyper_strike_type == strikers::HyperStrikeType::PhantomCurve);
    assert(std::fabs(sim.ball().curve_spin) > 1.0f);

    // Test Enforcer Thunder Slam extended goalie stun
    sim.select_left_captain(strikers::CaptainType::Enforcer);
    sim.reset_kickoff();
    sim.player_mut(0).pos = {cfg.right - 220.0f, cfg.center_y()};
    sim.player_mut(0).facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {sim.player(0).pos.x + sim.player(0).radius + cfg.ball_radius + 4.0f, cfg.center_y()};
    sim.ball_mut().vel = {0.0f, 0.0f};
    sim.player_mut(5).pos = {cfg.right - cfg.goalie_crease_offset, cfg.center_y()};
    for (int i = 0; i < 75; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    const auto slam_res = sim.step(1.0f / 60.0f, release_x);
    assert(slam_res.mega_strike_fired);
    assert(slam_res.hyper_strike_type == strikers::HyperStrikeType::ThunderSlam);
    bool goalie_hit = false;
    for (int i = 0; i < 20; ++i) {
        const auto s = sim.step(1.0f / 60.0f);
        if (s.goalie_knocked_back) {
            goalie_hit = true;
            break;
        }
    }
    assert(goalie_hit);
    assert(sim.player(5).stun_timer > cfg.mega_goalie_stun_duration * 1.3f);
}

void test_tournament_4_round_bracket_and_relic_draft() {
    strikers::TournamentRun run{};
    run.start_new_run(strikers::CaptainType::Playmaker, 42);
    assert(run.phase() == strikers::TournamentPhase::InMatch);
    assert(run.current_round() == 0);
    assert(!run.current_opponent().is_boss);

    // Win Rounds 1, 2, 3 and draft 1-of-3 unique relics between matches
    for (size_t round = 0; round < 3; ++round) {
        assert(run.current_round() == round);
        assert(run.record_match_result(2, 1));
        assert(run.phase() == strikers::TournamentPhase::RelicDraft);

        const auto& offer = run.relic_offer();
        assert(offer[0] != offer[1]);
        assert(offer[1] != offer[2]);
        assert(offer[0] != offer[2]);
        for (const auto r : offer) {
            assert(!run.has_relic(r));
        }

        const strikers::RelicType picked = offer[round % 3];
        assert(run.pick_relic(round % 3));
        assert(run.has_relic(picked));
        assert(run.owned_relic_count() == round + 1);
        assert(run.phase() == strikers::TournamentPhase::InMatch);
    }

    // Round 4 must be Boss Squad: Iron Strikers
    assert(run.current_round() == 3);
    const auto& boss = run.current_opponent();
    assert(boss.is_boss);
    assert(std::strcmp(boss.squad_name, "Iron Strikers") == 0);

    strikers::CagePitchSimulation sim{};
    run.configure_match(sim, false);
    assert(sim.left_captain() == strikers::CaptainType::Playmaker);
    assert(sim.right_captain() == boss.captain);
    assert(sim.active_relic_count() == 3);

    // Defeating Iron Strikers crowns Champion
    assert(run.record_match_result(3, 2));
    assert(run.phase() == strikers::TournamentPhase::Champion);
    assert(run.rounds_cleared() == 4);

    // Losing a match in knockout bracket eliminates the player
    strikers::TournamentRun ko_run{};
    ko_run.start_new_run(strikers::CaptainType::Striker, 7);
    assert(ko_run.record_match_result(2, 0));
    assert(ko_run.pick_relic(0));
    assert(!ko_run.record_match_result(1, 2));
    assert(ko_run.phase() == strikers::TournamentPhase::Eliminated);
}

void test_relic_effects_in_simulation() {
    // 1. Bumper Walls: higher rebound speed than baseline
    {
        strikers::PitchConfig cfg{};
        cfg.auto_spawn_crates = false;
        strikers::CagePitchSimulation base_sim{cfg};
        strikers::CagePitchSimulation bumper_sim{cfg};
        bumper_sim.add_relic(strikers::RelicType::BumperWalls);

        base_sim.ball_mut().pos = {640.0f, cfg.top + cfg.ball_radius + 1.0f};
        base_sim.ball_mut().vel = {0.0f, -300.0f};
        bumper_sim.ball_mut().pos = base_sim.ball().pos;
        bumper_sim.ball_mut().vel = base_sim.ball().vel;

        const auto r1 = base_sim.step(1.0f / 60.0f);
        const auto r2 = bumper_sim.step(1.0f / 60.0f);
        assert(r1.hit_wall && r2.hit_wall);
        assert(bumper_sim.ball().vel.y > base_sim.ball().vel.y + 50.0f);
    }

    // 2. Magnetic Ball: pulls loose ball toward active Left player
    {
        strikers::PitchConfig cfg{};
        cfg.auto_spawn_crates = false;
        strikers::CagePitchSimulation sim{cfg};
        sim.add_relic(strikers::RelicType::MagneticBall);
        sim.player_mut(0).pos = {500.0f, 360.0f};
        sim.ball_mut().pos = {600.0f, 360.0f};
        sim.ball_mut().vel = {0.0f, 0.0f};
        sim.step(1.0f / 60.0f);
        assert(sim.ball().vel.x < -3.0f);
    }

    // 3. Giant Goalposts: widens Right goal mouth so edge shot scores
    {
        strikers::PitchConfig cfg{};
        cfg.auto_spawn_crates = false;
        strikers::CagePitchSimulation sim{cfg};
        sim.add_relic(strikers::RelicType::GiantGoalposts);
        assert(sim.right_goal_top() < cfg.goal_top - 20.0f);
        assert(sim.right_goal_bottom() > cfg.goal_bottom + 20.0f);

        sim.ball_mut().pos = {cfg.right + cfg.ball_radius - 1.0f, cfg.goal_top - 16.0f};
        sim.ball_mut().vel = {400.0f, 0.0f};
        const auto res = sim.step(1.0f / 60.0f);
        assert(res.scored_by == strikers::Team::Left);
    }

    // 4. Teleport Pass: warps ball directly to receiving teammate
    {
        strikers::PitchConfig cfg{};
        cfg.auto_spawn_crates = false;
        strikers::CagePitchSimulation sim{cfg};
        sim.add_relic(strikers::RelicType::TeleportPass);
        sim.player_mut(0).pos = {300.0f, 200.0f};
        sim.player_mut(1).pos = {800.0f, 500.0f};
        sim.player_mut(1).facing = {1.0f, 0.0f};
        sim.ball_mut().pos = {320.0f, 200.0f};

        strikers::PlayerInput pass_in{};
        pass_in.pass_or_switch = true;
        const auto res = sim.step(1.0f / 60.0f, pass_in);
        assert(res.pass_fired);
        assert(res.teleport_pass_triggered);
        assert(sim.ball().pos.x > 780.0f);
        assert(sim.ball().pos.y > 470.0f);
    }

    // 5. Chain Lightning Tackles: tackling one foe stuns nearby foe
    {
        strikers::PitchConfig cfg{};
        cfg.auto_spawn_crates = false;
        strikers::CagePitchSimulation sim{cfg};
        sim.add_relic(strikers::RelicType::ChainLightningTackles);
        sim.player_mut(0).pos = {500.0f, 360.0f};
        sim.player_mut(0).facing = {1.0f, 0.0f};
        sim.player_mut(3).pos = {542.0f, 360.0f};
        sim.player_mut(4).pos = {620.0f, 360.0f};

        strikers::PlayerInput tackle_in{};
        tackle_in.move = {1.0f, 0.0f};
        tackle_in.tackle = true;

        bool chained = false;
        for (int i = 0; i < 12; ++i) {
            const auto res = sim.step(1.0f / 60.0f, (i == 0) ? tackle_in : strikers::PlayerInput{});
            if (res.chain_lightning_triggered) {
                chained = true;
                break;
            }
        }
        assert(chained);
        assert(sim.player(3).is_stunned());
        assert(sim.player(4).is_stunned());
    }
}

void test_unlockable_captains_dynamo_and_valkyrie_hyper_strikes() {
    strikers::PitchConfig cfg{};
    cfg.auto_spawn_crates = false;
    strikers::CagePitchSimulation sim{cfg};

    // Dynamo: VoltSurge refills turbo stamina and grants burst speed boost
    sim.select_left_captain(strikers::CaptainType::Dynamo);
    sim.reset_kickoff();
    auto& p0 = sim.player_mut(0);
    p0.pos = {480.0f, 360.0f};
    p0.facing = {1.0f, 0.0f};
    p0.turbo_stamina = 0.15f;
    sim.ball_mut().pos = {p0.pos.x + p0.radius + cfg.ball_radius + 4.0f, 360.0f};
    sim.ball_mut().vel = {0.0f, 0.0f};

    strikers::PlayerInput hold_x{};
    hold_x.charge_shot = true;
    for (int i = 0; i < 65; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    strikers::PlayerInput release_x{};
    release_x.charge_shot = false;
    const auto volt_res = sim.step(1.0f / 60.0f, release_x);
    assert(volt_res.mega_strike_fired);
    assert(volt_res.hyper_strike_type == strikers::HyperStrikeType::VoltSurge);
    assert(std::abs(sim.player(0).turbo_stamina - 1.0f) < 1e-5f);
    assert(sim.player(0).has_speed_boost());

    // Valkyrie: NovaBurst delivers extended goalie stun on impact
    sim.select_left_captain(strikers::CaptainType::Valkyrie);
    sim.reset_kickoff();
    sim.player_mut(0).pos = {cfg.right - 220.0f, cfg.center_y()};
    sim.player_mut(0).facing = {1.0f, 0.0f};
    sim.ball_mut().pos = {sim.player(0).pos.x + sim.player(0).radius + cfg.ball_radius + 4.0f, cfg.center_y()};
    sim.ball_mut().vel = {0.0f, 0.0f};
    sim.player_mut(5).pos = {cfg.right - cfg.goalie_crease_offset, cfg.center_y()};

    for (int i = 0; i < 70; ++i) {
        sim.step(1.0f / 60.0f, hold_x);
    }
    const auto nova_res = sim.step(1.0f / 60.0f, release_x);
    assert(nova_res.mega_strike_fired);
    assert(nova_res.hyper_strike_type == strikers::HyperStrikeType::NovaBurst);
    bool goalie_hit = false;
    for (int i = 0; i < 20; ++i) {
        const auto s = sim.step(1.0f / 60.0f);
        if (s.goalie_knocked_back) {
            goalie_hit = true;
            break;
        }
    }
    assert(goalie_hit);
    assert(sim.player(5).stun_timer > cfg.mega_goalie_stun_duration * 1.3f);
}

void test_locker_room_shop_achievements_toasts_and_persistence() {
    strikers::MetaProgression meta{};
    assert(meta.is_captain_unlocked(strikers::CaptainType::Striker));
    assert(meta.is_captain_unlocked(strikers::CaptainType::Speedster));
    assert(!meta.is_captain_unlocked(strikers::CaptainType::Dynamo));
    assert(!meta.is_captain_unlocked(strikers::CaptainType::Valkyrie));
    assert(meta.is_pitch_unlocked(strikers::PitchTheme::NeonCage));
    assert(!meta.is_pitch_unlocked(strikers::PitchTheme::CyberGrid));

    // Cannot buy locked items without coins; pushes warning toast
    assert(!meta.purchase_captain(strikers::CaptainType::Dynamo));
    assert(meta.active_toast() != nullptr);
    assert(meta.active_toast()->kind == strikers::ToastKind::Warning);
    assert(!meta.select_captain(strikers::CaptainType::Dynamo));
    assert(!meta.select_pitch(strikers::PitchTheme::CyberGrid));
    meta.clear_toasts();

    // Gameplay events award coins, unlock achievements, and queue toasts
    strikers::StepResult goal_step{};
    goal_step.scored_by = strikers::Team::Left;
    goal_step.mega_strike_fired = true;
    goal_step.perfect_skill_shot = true;
    goal_step.player_wall_stun = true;
    goal_step.powerup_collected = strikers::PowerUpType::SpeedBoots;
    goal_step.powerup_collector_team = strikers::Team::Left;
    meta.record_step_events(goal_step, true);
    meta.record_relic_drafted();
    meta.record_match_completed(true, true);

    assert(meta.is_achievement_unlocked(strikers::AchievementId::FirstStrike));
    assert(meta.is_achievement_unlocked(strikers::AchievementId::MegaOverdrive));
    assert(meta.is_achievement_unlocked(strikers::AchievementId::SweetSpotSniper));
    assert(meta.is_achievement_unlocked(strikers::AchievementId::HighVoltage));
    assert(meta.is_achievement_unlocked(strikers::AchievementId::SupplyDrop));
    assert(meta.is_achievement_unlocked(strikers::AchievementId::RelicHunter));
    assert(meta.is_achievement_unlocked(strikers::AchievementId::IronSlayer));
    assert(meta.unlocked_achievement_count() == 7);
    assert(meta.total_goals() == 1);
    assert(meta.total_wins() == 1);
    assert(meta.championships() == 1);
    assert(meta.coins() >= 190);
    assert(meta.toast_count() == 7);

    // Repeating same achievement does not double-award
    const uint32_t coins_before_repeat = meta.coins();
    assert(!meta.unlock_achievement(strikers::AchievementId::FirstStrike));
    assert(meta.coins() == coins_before_repeat);

    // Advance toast queue until drained
    for (int i = 0; i < 30; ++i) {
        meta.update_toasts(1.0f);
    }
    assert(meta.toast_count() == 0);
    assert(meta.active_toast() == nullptr);

    // Purchase unlockable captain (Dynamo) and pitch (CyberGrid) -> triggers LockerRoomVIP
    assert(meta.buy_or_equip_captain(strikers::CaptainType::Dynamo));
    assert(meta.is_captain_unlocked(strikers::CaptainType::Dynamo));
    assert(meta.selected_captain() == strikers::CaptainType::Dynamo);
    assert(meta.is_achievement_unlocked(strikers::AchievementId::LockerRoomVIP));
    assert(meta.unlocked_achievement_count() == strikers::kAchievementCount);

    assert(meta.buy_or_equip_pitch(strikers::PitchTheme::CyberGrid));
    assert(meta.is_pitch_unlocked(strikers::PitchTheme::CyberGrid));
    assert(meta.selected_pitch() == strikers::PitchTheme::CyberGrid);
    assert(meta.cycle_unlocked_pitch(1) == strikers::PitchTheme::NeonCage);
    assert(meta.cycle_unlocked_pitch(1) == strikers::PitchTheme::CyberGrid);

    // Verify serialized output is valid JSON containing achievement string keys
    const std::string serialized = meta.serialize();
    assert(!serialized.empty() && serialized.front() == '{');
    assert(serialized.find("\"unlocked_achievements\"") != std::string::npos);
    assert(serialized.find("\"first_strike\"") != std::string::npos);
    assert(serialized.find("\"mega_overdrive\"") != std::string::npos);
    assert(serialized.find("\"sweet_spot_sniper\"") != std::string::npos);
    assert(serialized.find("\"high_voltage\"") != std::string::npos);
    assert(serialized.find("\"supply_drop\"") != std::string::npos);

    // Persist JSON to disk and reload in a fresh MetaProgression instance
    const std::filesystem::path temp_path =
        std::filesystem::temp_directory_path() / "strikers_roguelite_meta_test.json";
    assert(meta.save_to_file(temp_path.string()));

    strikers::MetaProgression reloaded{};
    assert(reloaded.load_from_file(temp_path.string()));
    std::remove(temp_path.string().c_str());

    assert(reloaded.coins() == meta.coins());
    assert(reloaded.total_goals() == 1);
    assert(reloaded.total_wins() == 1);
    assert(reloaded.championships() == 1);
    assert(reloaded.selected_captain() == strikers::CaptainType::Dynamo);
    assert(reloaded.selected_pitch() == strikers::PitchTheme::CyberGrid);
    assert(reloaded.is_captain_unlocked(strikers::CaptainType::Dynamo));
    assert(reloaded.is_pitch_unlocked(strikers::PitchTheme::CyberGrid));
    assert(reloaded.unlocked_achievement_count() == strikers::kAchievementCount);

    // Malformed JSON returns false and resets safely
    strikers::MetaProgression bad_json{};
    assert(!bad_json.deserialize("{not valid json"));
    assert(bad_json.coins() == 0);
    assert(bad_json.unlocked_achievement_count() == 0);

    // Partial JSON with unknown keys and locked selection falls back safely
    strikers::MetaProgression json_fallback{};
    assert(json_fallback.deserialize(
        R"({"version":1,"coins":40,"extra_field":[1,2],"selected_captain":5,"unlocked_captains":[0],"unlocked_achievements":["first_strike","supply_drop"]})"));
    assert(json_fallback.coins() == 40);
    assert(json_fallback.selected_captain() == strikers::CaptainType::Striker);
    assert(json_fallback.is_achievement_unlocked(strikers::AchievementId::FirstStrike));
    assert(json_fallback.is_achievement_unlocked(strikers::AchievementId::SupplyDrop));
    assert(json_fallback.unlocked_achievement_count() == 2);

    // Legacy .cfg format still loads for migration & backward compatibility
    strikers::MetaProgression fallback{};
    assert(fallback.deserialize("coins=25\nselected_captain=5\nselected_pitch=3\nunlocked_captains=0\nunlocked_pitches=0\n"));
    assert(fallback.coins() == 25);
    assert(fallback.selected_captain() == strikers::CaptainType::Striker);
    assert(fallback.selected_pitch() == strikers::PitchTheme::NeonCage);
}

void test_powerup_auto_spawn_and_tackle_cooldown() {
    strikers::PitchConfig cfg{};
    cfg.auto_spawn_crates = true;
    cfg.crate_spawn_interval = 1.0f;
    strikers::CagePitchSimulation sim{cfg};
    assert(sim.active_powerup_crate_count() == 0);

    // Initial crate_spawn_timer_ is crate_spawn_interval * 0.5f -> 0.5s
    for (int i = 0; i < 40; ++i) {
        sim.step(1.0f / 60.0f);
    }
    assert(sim.active_powerup_crate_count() == 1);

    // Verify tackle cooldown prevents immediate re-tackle
    strikers::PlayerInput tackle_in{};
    tackle_in.move = {1.0f, 0.0f};
    tackle_in.tackle = true;
    sim.step(1.0f / 60.0f, tackle_in);
    assert(sim.player(0).is_tackling());
    assert(sim.player(0).tackle_cooldown > 0.0f);

    // Wait for tackle_duration to finish while cooldown is still active
    const int dur_frames = static_cast<int>(std::ceil(cfg.tackle_duration * 60.0f)) + 1;
    for (int i = 0; i < dur_frames; ++i) {
        sim.step(1.0f / 60.0f);
    }
    assert(!sim.player(0).is_tackling());
    assert(sim.player(0).tackle_cooldown > 0.0f);

    sim.step(1.0f / 60.0f, tackle_in);
    assert(!sim.player(0).is_tackling());
}

void test_slide_tackle_ball_steal_and_knock_loose() {
    strikers::PitchConfig cfg{};
    cfg.auto_spawn_crates = false;
    strikers::CagePitchSimulation sim{cfg};

    auto& p0 = sim.player_mut(0);
    auto& opp = sim.player_mut(3);
    p0.pos = {500.0f, 360.0f};
    p0.facing = {1.0f, 0.0f};
    opp.pos = {545.0f, 360.0f};
    opp.vel = {0.0f, 0.0f};

    // Opponent is dribbling/holding the ball just ahead of them
    sim.ball_mut().pos = {opp.pos.x + opp.radius + cfg.ball_radius + 4.0f, 360.0f};
    sim.ball_mut().vel = {0.0f, 0.0f};

    strikers::PlayerInput tackle_in{};
    tackle_in.move = {1.0f, 0.0f};
    tackle_in.tackle = true;

    bool hit = false;
    for (int i = 0; i < 12; ++i) {
        const auto res = sim.step(1.0f / 60.0f, (i == 0) ? tackle_in : strikers::PlayerInput{});
        if (res.tackle_hit) {
            hit = true;
            break;
        }
    }
    assert(hit);
    assert(sim.player(3).is_stunned());
    assert(sim.ball().vel.x > cfg.player_tackle_speed * 0.5f);
}

void test_xbox_cert_safe_zones_controller_and_lifecycle() {
    // 1. 10-foot TV 90% safe zone (64..1216, 36..684 on 1280x720)
    const auto bounds = strikers::tv_safe_bounds();
    assert(bounds.x == strikers::kTvSafeMarginX);
    assert(bounds.y == strikers::kTvSafeMarginY);
    assert(bounds.w == 1280 - 2 * 64);
    assert(bounds.h == 720 - 2 * 36);

    assert(!strikers::is_within_tv_safe_zone(60, 24, 140, 14));
    assert(strikers::is_within_tv_safe_zone(64, 36, 140, 14));
    assert(strikers::is_within_tv_safe_zone(1090, 38, 118, 14));
    assert(!strikers::is_within_tv_safe_zone(1200, 38, 40, 14));

    const auto clamped = strikers::clamp_to_tv_safe_zone(10, 12, 200, 40);
    assert(clamped.x == 64);
    assert(clamped.y == 36);
    assert(strikers::is_within_tv_safe_zone(clamped.x, clamped.y, clamped.w, clamped.h));

    // 2. Controller disconnect prompt state machine
    strikers::XboxCertRuntime runtime{};
    assert(!runtime.should_pause_simulation());
    runtime.controller.on_controller_disconnected();  // No controller ever connected -> no false prompt
    assert(!runtime.controller.is_prompt_active());
    assert(!runtime.should_pause_simulation());

    runtime.controller.on_controller_connected();
    assert(runtime.controller.has_active_controller());
    assert(!runtime.controller.is_prompt_active());

    runtime.controller.on_controller_disconnected();
    assert(!runtime.controller.has_active_controller());
    assert(runtime.controller.is_prompt_active());
    assert(runtime.should_pause_simulation());

    runtime.controller.on_controller_connected();
    assert(!runtime.controller.is_prompt_active());
    assert(!runtime.should_pause_simulation());

    runtime.controller.on_controller_disconnected();
    assert(runtime.controller.is_prompt_active());
    runtime.controller.dismiss_prompt_with_keyboard();
    assert(!runtime.controller.is_prompt_active());

    // 3. Suspend/resume state saving lifecycle
    runtime.lifecycle.on_will_enter_background();
    assert(runtime.lifecycle.is_suspended());
    assert(runtime.should_pause_simulation());
    assert(runtime.lifecycle.consume_save_requested());
    assert(!runtime.lifecycle.consume_save_requested());

    runtime.lifecycle.on_did_enter_foreground();
    assert(!runtime.lifecycle.is_suspended());
    assert(!runtime.should_pause_simulation());

    runtime.lifecycle.on_terminating();
    assert(runtime.lifecycle.consume_save_requested());

    // 4. Xbox certification readiness checklist
    const auto checklist = strikers::default_xbox_cert_checklist();
    assert(checklist.size() == 6);
    assert(strikers::count_verified_cert_gates(checklist) == 4);
}

}  // namespace

int main() {
    test_pitch_geometry();
    test_wall_ricochets();
    test_goalpost_deflection();
    test_goal_scoring_and_kickoff_reset();
    test_3v3_squad_formation();
    test_electric_fence_wall_slam_stun_and_decay();
    test_ai_goalie_crease_and_clear();
    test_pass_and_player_switch();
    test_lob_arc_and_clearance();
    test_slide_tackle_body_check();
    test_charged_shot();
    test_turbo_stamina_drain_and_regen();
    test_charged_mega_strike_multiball_and_goalie_knockback();
    test_perfect_skill_shot_timing_and_curve();
    test_mega_ball_scores_and_resets_on_kickoff();
    test_powerup_freeze_field_and_speed_boots();
    test_powerup_shockwave_and_giant_ball();
    test_captain_draft_profiles_and_hyper_strikes();
    test_tournament_4_round_bracket_and_relic_draft();
    test_relic_effects_in_simulation();
    test_unlockable_captains_dynamo_and_valkyrie_hyper_strikes();
    test_locker_room_shop_achievements_toasts_and_persistence();
    test_powerup_auto_spawn_and_tackle_cooldown();
    test_slide_tackle_ball_steal_and_knock_loose();
    test_xbox_cert_safe_zones_controller_and_lifecycle();
    return 0;
}
