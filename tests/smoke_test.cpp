#include "cage_pitch.hpp"

#include <cassert>
#include <cmath>
#include <cstdint>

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

}  // namespace

int main() {
    test_pitch_geometry();
    test_wall_ricochets();
    test_goalpost_deflection();
    test_goal_scoring_and_kickoff_reset();
    test_3v3_squad_formation();
    test_electric_fence_wall_slam_stun_and_decay();
    test_ai_goalie_crease_and_clear();
    return 0;
}
