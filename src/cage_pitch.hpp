#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace strikers {

enum class Team : uint8_t {
    None = 0,
    Left = 1,
    Right = 2
};

enum class PlayerRole : uint8_t {
    Outfielder = 0,
    Goalie = 1
};

enum class WallSide : uint8_t {
    None = 0,
    Top = 1,
    Bottom = 2,
    Left = 3,
    Right = 4
};

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2 operator+(const Vec2& rhs) const noexcept {
        return {x + rhs.x, y + rhs.y};
    }
    constexpr Vec2 operator-(const Vec2& rhs) const noexcept {
        return {x - rhs.x, y - rhs.y};
    }
    constexpr Vec2 operator*(float s) const noexcept {
        return {x * s, y * s};
    }
    constexpr Vec2& operator+=(const Vec2& rhs) noexcept {
        x += rhs.x;
        y += rhs.y;
        return *this;
    }
    constexpr Vec2& operator-=(const Vec2& rhs) noexcept {
        x -= rhs.x;
        y -= rhs.y;
        return *this;
    }
    constexpr Vec2& operator*=(float s) noexcept {
        x *= s;
        y *= s;
        return *this;
    }
};

inline constexpr float dot(const Vec2& a, const Vec2& b) noexcept {
    return a.x * b.x + a.y * b.y;
}

inline float length(const Vec2& v) noexcept {
    return std::hypot(v.x, v.y);
}

struct RectF {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

struct PitchConfig {
    float logical_width = 1280.0f;
    float logical_height = 720.0f;

    float left = 60.0f;
    float right = 1220.0f;
    float top = 60.0f;
    float bottom = 660.0f;

    float goal_top = 260.0f;
    float goal_bottom = 460.0f;
    float goal_depth = 40.0f;
    float post_radius = 8.0f;

    float ball_radius = 10.0f;
    float wall_restitution = 0.90f;
    float post_restitution = 0.85f;
    float ball_drag = 0.15f;
    float max_ball_speed = 1350.0f;
    bool auto_reset_on_goal = true;

    // 3v3 player & electric fence parameters
    float player_radius = 16.0f;
    float player_speed = 320.0f;
    float player_drag = 6.0f;
    float player_kick_speed = 680.0f;
    float charged_shot_speed = 1040.0f;
    float shot_charge_time = 0.65f;
    float charged_shot_threshold = 0.65f;
    float charge_move_multiplier = 0.80f;
    float kick_reach = 18.0f;

    // Mega-strike, skill-shot timing & curve parameters
    float mega_charge_time = 0.55f;
    float mega_strike_threshold = 0.40f;
    float mega_strike_speed = 1240.0f;
    float skill_sweet_spot_min = 0.70f;
    float skill_sweet_spot_max = 0.94f;
    float skill_perfect_speed_bonus = 100.0f;
    float mega_goalie_stun_duration = 1.35f;
    float mega_goalie_knockback_speed = 520.0f;
    float mega_ball_lifetime = 2.0f;
    float mega_ball_spread_rad = 0.18f;
    float shot_curve_strength = 1.35f;

    // Pass, lob, slide tackle & turbo parameters
    float pass_speed = 620.0f;
    float lob_speed = 500.0f;
    float lob_vz = 430.0f;
    float lob_gravity = 960.0f;
    float lob_clearance_height = 22.0f;
    float crossbar_height = 52.0f;

    float player_tackle_speed = 560.0f;
    float tackle_duration = 0.24f;
    float tackle_cooldown = 0.55f;
    float tackle_knockback_speed = 460.0f;
    float tackle_stun_duration = 0.55f;

    float turbo_speed_multiplier = 1.48f;
    float turbo_drain_rate = 0.50f;
    float turbo_regen_rate = 0.30f;

    float fence_slam_speed_threshold = 220.0f;
    float fence_stun_duration = 1.25f;
    float fence_knockback_speed = 340.0f;
    float wall_spark_duration = 0.45f;

    // AI goalie parameters
    float goalie_crease_offset = 28.0f;
    float goalie_speed = 260.0f;
    float goalie_dive_speed = 460.0f;
    float goalie_clear_speed = 620.0f;
    float goalie_dive_trigger_dist = 170.0f;

    constexpr float width() const noexcept { return right - left; }
    constexpr float height() const noexcept { return bottom - top; }
    constexpr float center_x() const noexcept { return (left + right) * 0.5f; }
    constexpr float center_y() const noexcept { return (top + bottom) * 0.5f; }

    constexpr RectF pitch_rect() const noexcept {
        return {left, top, right - left, bottom - top};
    }

    constexpr RectF left_goal_box() const noexcept {
        return {left - goal_depth, goal_top, goal_depth, goal_bottom - goal_top};
    }

    constexpr RectF right_goal_box() const noexcept {
        return {right, goal_top, goal_depth, goal_bottom - goal_top};
    }

    constexpr std::array<Vec2, 4> goalposts() const noexcept {
        return {{
            {left, goal_top},
            {left, goal_bottom},
            {right, goal_top},
            {right, goal_bottom},
        }};
    }
};

struct BallState {
    Vec2 pos{640.0f, 360.0f};
    Vec2 vel{0.0f, 0.0f};
    float radius = 10.0f;
    float z = 0.0f;
    float vz = 0.0f;
    float curve_spin = 0.0f;
    bool is_mega_strike = false;

    bool is_airborne() const noexcept { return z > 0.5f; }
};

struct MegaBall {
    Vec2 pos{0.0f, 0.0f};
    Vec2 vel{0.0f, 0.0f};
    float radius = 10.0f;
    float curve_spin = 0.0f;
    float ttl = 0.0f;
    Team owner = Team::None;
    bool active = false;
};

struct PlayerInput {
    Vec2 move{0.0f, 0.0f};
    bool pass_or_switch = false;
    bool tackle = false;
    bool charge_shot = false;
    bool shoot_release = false;
    bool lob = false;
    bool turbo = false;
};

struct PlayerState {
    uint8_t id = 0;
    Team team = Team::Left;
    PlayerRole role = PlayerRole::Outfielder;
    Vec2 pos{0.0f, 0.0f};
    Vec2 vel{0.0f, 0.0f};
    Vec2 facing{1.0f, 0.0f};
    float radius = 16.0f;
    float stun_timer = 0.0f;
    float dive_cooldown = 0.0f;
    float tackle_timer = 0.0f;
    float tackle_cooldown = 0.0f;
    float turbo_stamina = 1.0f;
    float shot_charge = 0.0f;
    float mega_charge = 0.0f;
    bool is_using_turbo = false;

    bool is_stunned() const noexcept { return stun_timer > 0.0f; }
    bool is_tackling() const noexcept { return tackle_timer > 0.0f; }
    bool is_goalie() const noexcept { return role == PlayerRole::Goalie; }
};

struct WallSpark {
    WallSide side = WallSide::None;
    Vec2 pos{0.0f, 0.0f};
    float timer = 0.0f;
};

struct StepResult {
    bool hit_wall = false;
    bool hit_post = false;
    Team scored_by = Team::None;
    bool player_wall_stun = false;
    bool goalie_cleared = false;
    bool pass_fired = false;
    bool switched_player = false;
    bool tackle_hit = false;
    bool shot_fired = false;
    bool charged_shot = false;
    bool mega_strike_fired = false;
    bool perfect_skill_shot = false;
    bool goalie_knocked_back = false;
    bool lob_fired = false;
};

class CagePitchSimulation {
public:
    static constexpr size_t kPlayersPerTeam = 3;
    static constexpr size_t kTotalPlayers = 6;
    static constexpr size_t kMaxMegaBalls = 3;

    explicit CagePitchSimulation(const PitchConfig& config = PitchConfig{}) noexcept
        : config_(config) {
        reset_kickoff();
    }

    const PitchConfig& config() const noexcept { return config_; }
    const BallState& ball() const noexcept { return ball_; }
    BallState& ball_mut() noexcept { return ball_; }

    const std::array<PlayerState, kTotalPlayers>& players() const noexcept { return players_; }
    std::array<PlayerState, kTotalPlayers>& players_mut() noexcept { return players_; }
    const PlayerState& player(size_t idx) const noexcept { return players_[idx]; }
    PlayerState& player_mut(size_t idx) noexcept { return players_[idx]; }

    size_t active_left_index() const noexcept { return active_left_index_; }
    void set_active_left_index(size_t idx) noexcept {
        if (idx < kPlayersPerTeam) {
            active_left_index_ = idx;
        }
    }

    const std::array<WallSpark, 4>& wall_sparks() const noexcept { return wall_sparks_; }
    const std::array<MegaBall, kMaxMegaBalls>& mega_balls() const noexcept { return mega_balls_; }
    size_t active_mega_ball_count() const noexcept {
        size_t count = 0;
        for (const auto& mb : mega_balls_) {
            if (mb.active) {
                ++count;
            }
        }
        return count;
    }
    bool any_wall_spark_active() const noexcept {
        for (const auto& spark : wall_sparks_) {
            if (spark.timer > 0.0f) {
                return true;
            }
        }
        return false;
    }

    int score_left() const noexcept { return score_left_; }
    int score_right() const noexcept { return score_right_; }
    Team last_goal_team() const noexcept { return last_goal_team_; }

    void reset_kickoff() noexcept {
        ball_.pos = {config_.center_x(), config_.center_y()};
        ball_.vel = {0.0f, 0.0f};
        ball_.radius = config_.ball_radius;
        ball_.z = 0.0f;
        ball_.vz = 0.0f;
        ball_.curve_spin = 0.0f;
        ball_.is_mega_strike = false;
        mega_balls_ = {};

        const float cx = config_.center_x();
        const float cy = config_.center_y();
        const float r = config_.player_radius;

        auto make_player = [r](uint8_t id, Team team, PlayerRole role, Vec2 pos, Vec2 facing) noexcept {
            PlayerState p{};
            p.id = id;
            p.team = team;
            p.role = role;
            p.pos = pos;
            p.facing = facing;
            p.radius = r;
            p.turbo_stamina = 1.0f;
            return p;
        };

        players_[0] = make_player(0, Team::Left, PlayerRole::Outfielder, {cx - 140.0f, cy - 90.0f}, {1.0f, 0.0f});
        players_[1] = make_player(1, Team::Left, PlayerRole::Outfielder, {cx - 140.0f, cy + 90.0f}, {1.0f, 0.0f});
        players_[2] = make_player(2, Team::Left, PlayerRole::Goalie, {config_.left + config_.goalie_crease_offset, cy}, {1.0f, 0.0f});

        players_[3] = make_player(3, Team::Right, PlayerRole::Outfielder, {cx + 140.0f, cy - 90.0f}, {-1.0f, 0.0f});
        players_[4] = make_player(4, Team::Right, PlayerRole::Outfielder, {cx + 140.0f, cy + 90.0f}, {-1.0f, 0.0f});
        players_[5] = make_player(5, Team::Right, PlayerRole::Goalie, {config_.right - config_.goalie_crease_offset, cy}, {-1.0f, 0.0f});

        wall_sparks_ = {};
        prev_charge_shot_ = false;
    }

    void reset_match() noexcept {
        score_left_ = 0;
        score_right_ = 0;
        last_goal_team_ = Team::None;
        active_left_index_ = 0;
        reset_kickoff();
    }

    StepResult step(float dt, const PlayerInput& active_input = PlayerInput{}) noexcept {
        StepResult result{};
        if (dt <= 0.0f) {
            return result;
        }

        const bool shot_released = active_input.shoot_release || (prev_charge_shot_ && !active_input.charge_shot);

        if (active_input.pass_or_switch) {
            handle_pass_or_switch(result);
        }

        update_players(dt, active_input, shot_released, result);
        resolve_player_collisions(result);

        // Apply Magnus curve spin if active
        if (std::fabs(ball_.curve_spin) > 1e-4f && length(ball_.vel) > 40.0f) {
            const Vec2 perp{-ball_.vel.y, ball_.vel.x};
            ball_.vel += perp * (ball_.curve_spin * dt);
            ball_.curve_spin *= std::max(0.0f, 1.0f - 0.8f * dt);
        }

        // Clamp speed before integration
        const float speed = length(ball_.vel);
        if (speed > config_.max_ball_speed && speed > 1e-6f) {
            ball_.vel *= (config_.max_ball_speed / speed);
        }

        // Integrate position and apply turf drag (reduced while airborne)
        ball_.pos += ball_.vel * dt;
        if (ball_.z > 0.0f || ball_.vz != 0.0f) {
            ball_.z += ball_.vz * dt;
            ball_.vz -= config_.lob_gravity * dt;
            if (ball_.z <= 0.0f) {
                ball_.z = 0.0f;
                if (ball_.vz < -60.0f) {
                    ball_.vz = -ball_.vz * 0.45f;
                } else {
                    ball_.vz = 0.0f;
                }
            }
        }
        if (config_.ball_drag > 0.0f) {
            const float drag_scale = ball_.is_airborne() ? 0.35f : 1.0f;
            const float damp = std::max(0.0f, 1.0f - config_.ball_drag * drag_scale * dt);
            ball_.vel *= damp;
        }

        // Top and bottom electrified cage walls
        if (ball_.pos.y - ball_.radius < config_.top) {
            ball_.pos.y = config_.top + ball_.radius;
            if (ball_.vel.y < 0.0f) {
                ball_.vel.y = -ball_.vel.y * config_.wall_restitution;
            }
            result.hit_wall = true;
        } else if (ball_.pos.y + ball_.radius > config_.bottom) {
            ball_.pos.y = config_.bottom - ball_.radius;
            if (ball_.vel.y > 0.0f) {
                ball_.vel.y = -ball_.vel.y * config_.wall_restitution;
            }
            result.hit_wall = true;
        }

        // Goalpost circle-circle deflections
        const float min_post_dist = ball_.radius + config_.post_radius;
        const float min_post_dist_sq = min_post_dist * min_post_dist;
        for (const Vec2& post : config_.goalposts()) {
            const Vec2 delta = ball_.pos - post;
            const float dist_sq = dot(delta, delta);
            if (dist_sq < min_post_dist_sq) {
                const float dist = std::sqrt(dist_sq);
                Vec2 normal{0.0f, 0.0f};
                if (dist > 1e-5f) {
                    normal = delta * (1.0f / dist);
                } else {
                    normal = {(post.x <= config_.center_x()) ? 1.0f : -1.0f, 0.0f};
                }

                ball_.pos = post + normal * min_post_dist;
                const float vn = dot(ball_.vel, normal);
                if (vn < 0.0f) {
                    ball_.vel += normal * (-(1.0f + config_.post_restitution) * vn);
                }
                result.hit_post = true;
            }
        }

        // Left & right walls (solid outside the goal mouth) and goal-line detection
        const bool in_goal_mouth_y =
            (ball_.pos.y >= config_.goal_top) && (ball_.pos.y <= config_.goal_bottom);

        if (!in_goal_mouth_y) {
            if (ball_.pos.x - ball_.radius < config_.left) {
                ball_.pos.x = config_.left + ball_.radius;
                if (ball_.vel.x < 0.0f) {
                    ball_.vel.x = -ball_.vel.x * config_.wall_restitution;
                }
                result.hit_wall = true;
            } else if (ball_.pos.x + ball_.radius > config_.right) {
                ball_.pos.x = config_.right - ball_.radius;
                if (ball_.vel.x > 0.0f) {
                    ball_.vel.x = -ball_.vel.x * config_.wall_restitution;
                }
                result.hit_wall = true;
            }
        } else {
            // Keep ball inside goal box side/back nets if it enters the mouth
            if (ball_.pos.x < config_.left || ball_.pos.x > config_.right) {
                if (ball_.pos.y - ball_.radius < config_.goal_top) {
                    ball_.pos.y = config_.goal_top + ball_.radius;
                    if (ball_.vel.y < 0.0f) {
                        ball_.vel.y = -ball_.vel.y * config_.wall_restitution;
                    }
                } else if (ball_.pos.y + ball_.radius > config_.goal_bottom) {
                    ball_.pos.y = config_.goal_bottom - ball_.radius;
                    if (ball_.vel.y > 0.0f) {
                        ball_.vel.y = -ball_.vel.y * config_.wall_restitution;
                    }
                }
            }

            // Full ball crossing the goal line scores
            if (ball_.pos.x + ball_.radius <= config_.left) {
                // Entered left goal -> Right team scores
                ++score_right_;
                last_goal_team_ = Team::Right;
                result.scored_by = Team::Right;
                if (config_.auto_reset_on_goal) {
                    reset_kickoff();
                } else {
                    const float min_x = config_.left - config_.goal_depth + ball_.radius;
                    if (ball_.pos.x < min_x) {
                        ball_.pos.x = min_x;
                        ball_.vel.x = 0.0f;
                    }
                }
            } else if (ball_.pos.x - ball_.radius >= config_.right) {
                // Entered right goal -> Left team scores
                ++score_left_;
                last_goal_team_ = Team::Left;
                result.scored_by = Team::Left;
                if (config_.auto_reset_on_goal) {
                    reset_kickoff();
                } else {
                    const float max_x = config_.right + config_.goal_depth - ball_.radius;
                    if (ball_.pos.x > max_x) {
                        ball_.pos.x = max_x;
                        ball_.vel.x = 0.0f;
                    }
                }
            }
        }

        if (result.scored_by == Team::None) {
            resolve_player_ball_interactions(active_input, shot_released, result);
        }
        if (result.scored_by == Team::None) {
            step_mega_balls(dt, result);
        }

        prev_charge_shot_ = active_input.charge_shot;
        return result;
    }

private:
    size_t find_other_left_outfielder() const noexcept {
        for (size_t i = 0; i < kPlayersPerTeam; ++i) {
            if (i != active_left_index_ && !players_[i].is_goalie()) {
                return i;
            }
        }
        return active_left_index_;
    }

    void handle_pass_or_switch(StepResult& result) noexcept {
        PlayerState& active = players_[active_left_index_];
        const size_t teammate_idx = find_other_left_outfielder();
        if (teammate_idx == active_left_index_) {
            return;
        }

        const float dist_to_ball = length(ball_.pos - active.pos);
        const float pass_reach = active.radius + ball_.radius + config_.kick_reach;
        if (!active.is_stunned() && dist_to_ball <= pass_reach && ball_.z <= config_.lob_clearance_height) {
            const PlayerState& teammate = players_[teammate_idx];
            const Vec2 lead_target = teammate.pos + teammate.vel * 0.12f;
            Vec2 dir = lead_target - ball_.pos;
            const float len = length(dir);
            if (len > 1e-4f) {
                dir *= (1.0f / len);
            } else {
                dir = active.facing;
            }

            ball_.vel = dir * config_.pass_speed;
            ball_.z = 0.0f;
            ball_.vz = 0.0f;
            ball_.curve_spin = 0.0f;
            ball_.is_mega_strike = false;
            ball_.pos = active.pos + dir * (active.radius + ball_.radius + 2.0f);
            active.facing = dir;
            active.shot_charge = 0.0f;
            active.mega_charge = 0.0f;
            result.pass_fired = true;
        }

        active_left_index_ = teammate_idx;
        result.switched_player = true;
    }
    void apply_electric_wall_stun(PlayerState& p, WallSide side, Vec2 impact_pos,
                                  Vec2 inward_normal, StepResult& result) noexcept {
        p.stun_timer = config_.fence_stun_duration;
        const Vec2 tangent{-inward_normal.y, inward_normal.x};
        const float vt = dot(p.vel, tangent) * 0.35f;
        p.vel = inward_normal * config_.fence_knockback_speed + tangent * vt;

        const size_t spark_idx = static_cast<size_t>(side) - 1;
        if (spark_idx < wall_sparks_.size()) {
            wall_sparks_[spark_idx] = {side, impact_pos, config_.wall_spark_duration};
        }
        result.player_wall_stun = true;
    }

    void update_goalie_ai(PlayerState& goalie) noexcept {
        const bool is_left = (goalie.team == Team::Left);
        const float crease_x = is_left
            ? (config_.left + config_.goalie_crease_offset)
            : (config_.right - config_.goalie_crease_offset);
        const float min_y = config_.goal_top + goalie.radius;
        const float max_y = config_.goal_bottom - goalie.radius;
        const float target_y = std::clamp(ball_.pos.y, min_y, max_y);

        const Vec2 to_ball = ball_.pos - goalie.pos;
        const float dist_to_ball = length(to_ball);
        const bool ball_on_my_half = is_left
            ? (ball_.pos.x < config_.center_x())
            : (ball_.pos.x > config_.center_x());
        const bool ball_approaching = is_left
            ? (ball_.vel.x < -40.0f)
            : (ball_.vel.x > 40.0f);

        if (ball_on_my_half &&
            (ball_approaching || dist_to_ball < config_.goalie_dive_trigger_dist * 0.6f) &&
            dist_to_ball <= config_.goalie_dive_trigger_dist &&
            goalie.dive_cooldown <= 0.0f &&
            dist_to_ball > 1e-4f) {
            const Vec2 dir = to_ball * (1.0f / dist_to_ball);
            goalie.vel = dir * config_.goalie_dive_speed;
            goalie.facing = dir;
            goalie.dive_cooldown = 0.65f;
            return;
        }

        const Vec2 target{crease_x, target_y};
        const Vec2 delta = target - goalie.pos;
        const float dist = length(delta);
        if (dist > 2.0f) {
            const Vec2 dir = delta * (1.0f / dist);
            const float speed = std::min(config_.goalie_speed, dist * 12.0f);
            goalie.vel = dir * speed;
            goalie.facing = {is_left ? 1.0f : -1.0f, 0.0f};
        } else {
            goalie.vel = {0.0f, 0.0f};
            goalie.facing = {is_left ? 1.0f : -1.0f, 0.0f};
        }
    }

    void update_players(float dt, const PlayerInput& active_input, bool shot_released, StepResult& result) noexcept {
        for (auto& spark : wall_sparks_) {
            if (spark.timer > 0.0f) {
                spark.timer = std::max(0.0f, spark.timer - dt);
                if (spark.timer == 0.0f) {
                    spark.side = WallSide::None;
                }
            }
        }

        for (size_t i = 0; i < players_.size(); ++i) {
            PlayerState& p = players_[i];
            p.stun_timer = std::max(0.0f, p.stun_timer - dt);
            p.dive_cooldown = std::max(0.0f, p.dive_cooldown - dt);
            p.tackle_timer = std::max(0.0f, p.tackle_timer - dt);
            p.tackle_cooldown = std::max(0.0f, p.tackle_cooldown - dt);

            bool actively_driven = false;
            if (p.is_stunned()) {
                p.shot_charge = 0.0f;
                p.mega_charge = 0.0f;
                p.is_using_turbo = false;
                p.tackle_timer = 0.0f;
            } else if (i == active_left_index_) {
                const float move_len = length(active_input.move);
                if (active_input.tackle && p.tackle_cooldown <= 0.0f) {
                    if (move_len > 1e-4f) {
                        p.facing = active_input.move * (1.0f / move_len);
                    }
                    p.vel = p.facing * config_.player_tackle_speed;
                    p.tackle_timer = config_.tackle_duration;
                    p.tackle_cooldown = config_.tackle_cooldown;
                    p.shot_charge = 0.0f;
                    p.mega_charge = 0.0f;
                    p.is_using_turbo = false;
                    actively_driven = true;
                } else if (p.is_tackling()) {
                    actively_driven = true;
                } else {
                    float speed_mult = 1.0f;
                    if (active_input.turbo && move_len > 1e-4f && p.turbo_stamina > 0.0f) {
                        speed_mult *= config_.turbo_speed_multiplier;
                        p.turbo_stamina = std::max(0.0f, p.turbo_stamina - config_.turbo_drain_rate * dt);
                        p.is_using_turbo = true;
                    } else {
                        p.is_using_turbo = false;
                        if (!active_input.turbo) {
                            p.turbo_stamina = std::min(1.0f, p.turbo_stamina + config_.turbo_regen_rate * dt);
                        }
                    }

                    if (active_input.charge_shot) {
                        if (p.shot_charge < 1.0f) {
                            p.shot_charge = std::min(1.0f, p.shot_charge + dt / config_.shot_charge_time);
                        } else {
                            p.mega_charge = std::min(1.0f, p.mega_charge + dt / config_.mega_charge_time);
                        }
                        speed_mult *= config_.charge_move_multiplier;
                    }

                    if (move_len > 1e-4f) {
                        const Vec2 dir = active_input.move * (1.0f / move_len);
                        const Vec2 clamped_move = (move_len > 1.0f) ? dir : active_input.move;
                        p.vel = clamped_move * (config_.player_speed * speed_mult);
                        if (!(shot_released && p.shot_charge >= config_.charged_shot_threshold)) {
                            p.facing = dir;
                        }
                        actively_driven = true;
                    }
                }
            } else if (p.is_goalie()) {
                update_goalie_ai(p);
                actively_driven = true;
            } else {
                p.is_using_turbo = false;
                p.shot_charge = 0.0f;
                p.mega_charge = 0.0f;
                p.turbo_stamina = std::min(1.0f, p.turbo_stamina + config_.turbo_regen_rate * dt);
            }

            p.pos += p.vel * dt;

            if (!actively_driven) {
                const float drag_rate = p.is_stunned() ? (config_.player_drag * 0.4f) : config_.player_drag;
                const float damp = std::max(0.0f, 1.0f - drag_rate * dt);
                p.vel *= damp;
            }

            // Electrified cage perimeter checks
            if (p.pos.y - p.radius < config_.top) {
                const float impact = -p.vel.y;
                p.pos.y = config_.top + p.radius;
                if (impact >= config_.fence_slam_speed_threshold) {
                    apply_electric_wall_stun(p, WallSide::Top, {p.pos.x, config_.top}, {0.0f, 1.0f}, result);
                } else if (p.vel.y < 0.0f) {
                    p.vel.y = 0.0f;
                }
            } else if (p.pos.y + p.radius > config_.bottom) {
                const float impact = p.vel.y;
                p.pos.y = config_.bottom - p.radius;
                if (impact >= config_.fence_slam_speed_threshold) {
                    apply_electric_wall_stun(p, WallSide::Bottom, {p.pos.x, config_.bottom}, {0.0f, -1.0f}, result);
                } else if (p.vel.y > 0.0f) {
                    p.vel.y = 0.0f;
                }
            }

            const bool in_goal_mouth_y =
                (p.pos.y >= config_.goal_top) && (p.pos.y <= config_.goal_bottom);
            if (p.pos.x - p.radius < config_.left) {
                const float impact = -p.vel.x;
                p.pos.x = config_.left + p.radius;
                if (!in_goal_mouth_y && impact >= config_.fence_slam_speed_threshold) {
                    apply_electric_wall_stun(p, WallSide::Left, {config_.left, p.pos.y}, {1.0f, 0.0f}, result);
                } else if (p.vel.x < 0.0f) {
                    p.vel.x = 0.0f;
                }
            } else if (p.pos.x + p.radius > config_.right) {
                const float impact = p.vel.x;
                p.pos.x = config_.right - p.radius;
                if (!in_goal_mouth_y && impact >= config_.fence_slam_speed_threshold) {
                    apply_electric_wall_stun(p, WallSide::Right, {config_.right, p.pos.y}, {-1.0f, 0.0f}, result);
                } else if (p.vel.x > 0.0f) {
                    p.vel.x = 0.0f;
                }
            }
        }
    }

    void resolve_player_collisions(StepResult& result) noexcept {
        for (size_t i = 0; i < players_.size(); ++i) {
            for (size_t j = i + 1; j < players_.size(); ++j) {
                PlayerState& a = players_[i];
                PlayerState& b = players_[j];
                const Vec2 delta = b.pos - a.pos;
                const float min_dist = a.radius + b.radius;
                const float dist_sq = dot(delta, delta);
                if (dist_sq < min_dist * min_dist) {
                    const float dist = std::sqrt(dist_sq);
                    const Vec2 normal = (dist > 1e-5f) ? (delta * (1.0f / dist)) : Vec2{1.0f, 0.0f};
                    const float overlap = (min_dist - dist) * 0.5f;
                    a.pos -= normal * overlap;
                    b.pos += normal * overlap;

                    const float rel_vn = dot(b.vel - a.vel, normal);
                    if (rel_vn < 0.0f) {
                        const Vec2 impulse = normal * (rel_vn * 0.85f);
                        a.vel += impulse;
                        b.vel -= impulse;
                    }

                    if (a.team != b.team) {
                        if (a.is_tackling() && !b.is_stunned()) {
                            b.vel = normal * config_.tackle_knockback_speed;
                            b.stun_timer = std::max(b.stun_timer, config_.tackle_stun_duration);
                            result.tackle_hit = true;
                        }
                        if (b.is_tackling() && !a.is_stunned()) {
                            a.vel = normal * (-config_.tackle_knockback_speed);
                            a.stun_timer = std::max(a.stun_timer, config_.tackle_stun_duration);
                            result.tackle_hit = true;
                        }
                    }
                }
            }
        }
    }

    void resolve_player_ball_interactions(const PlayerInput& active_input,
                                          bool shot_released,
                                          StepResult& result) noexcept {
        for (size_t i = 0; i < players_.size(); ++i) {
            PlayerState& p = players_[i];
            if (p.is_goalie()) {
                if (ball_.z > config_.crossbar_height) {
                    continue;
                }
            } else if (ball_.z > config_.lob_clearance_height) {
                continue;
            }

            const Vec2 delta = ball_.pos - p.pos;
            const float dist_sq = dot(delta, delta);
            const float min_dist = p.radius + ball_.radius;
            const float kick_dist = min_dist + config_.kick_reach;

            if (i == active_left_index_ && !p.is_stunned() && dist_sq <= kick_dist * kick_dist) {
                if (shot_released) {
                    const float charge = std::clamp(p.shot_charge, 0.0f, 1.0f);
                    const float mega = std::clamp(p.mega_charge, 0.0f, 1.0f);
                    const bool is_mega = (charge >= 0.99f && mega >= config_.mega_strike_threshold);
                    const bool is_perfect = is_mega &&
                        (mega >= config_.skill_sweet_spot_min && mega <= config_.skill_sweet_spot_max);

                    Vec2 shot_dir = p.facing;
                    const float dir_len = length(shot_dir);
                    shot_dir = (dir_len > 1e-5f) ? (shot_dir * (1.0f / dir_len)) : Vec2{1.0f, 0.0f};

                    float curve_spin = 0.0f;
                    const float move_len = length(active_input.move);
                    if (move_len > 1e-4f && charge >= config_.charged_shot_threshold) {
                        const Vec2 move_dir = active_input.move * (1.0f / move_len);
                        const float cross = shot_dir.x * move_dir.y - shot_dir.y * move_dir.x;
                        curve_spin = cross * config_.shot_curve_strength;
                    }

                    if (is_mega) {
                        const float speed = config_.mega_strike_speed +
                            (is_perfect ? config_.skill_perfect_speed_bonus : 0.0f);
                        ball_.vel = shot_dir * speed;
                        ball_.z = 0.0f;
                        ball_.vz = 0.0f;
                        ball_.curve_spin = curve_spin;
                        ball_.is_mega_strike = true;
                        spawn_mega_balls(p.team, ball_.pos, shot_dir, speed * 0.95f, curve_spin, is_perfect);
                        result.shot_fired = true;
                        result.charged_shot = true;
                        result.mega_strike_fired = true;
                        result.perfect_skill_shot = is_perfect;
                    } else {
                        const float speed = config_.player_kick_speed +
                            (config_.charged_shot_speed - config_.player_kick_speed) * charge;
                        ball_.vel = shot_dir * speed;
                        ball_.z = 0.0f;
                        ball_.vz = 0.0f;
                        ball_.curve_spin = curve_spin;
                        ball_.is_mega_strike = false;
                        result.shot_fired = true;
                        result.charged_shot = (charge >= config_.charged_shot_threshold);
                    }
                    p.shot_charge = 0.0f;
                    p.mega_charge = 0.0f;
                    continue;
                }
                if (active_input.lob) {
                    ball_.vel = p.facing * config_.lob_speed;
                    ball_.z = std::max(ball_.z, 2.0f);
                    ball_.vz = config_.lob_vz;
                    ball_.curve_spin = 0.0f;
                    ball_.is_mega_strike = false;
                    result.lob_fired = true;
                    p.shot_charge = 0.0f;
                    p.mega_charge = 0.0f;
                    continue;
                }
            }

            if (dist_sq < min_dist * min_dist) {
                const float dist = std::sqrt(dist_sq);
                const Vec2 normal = (dist > 1e-5f)
                    ? (delta * (1.0f / dist))
                    : Vec2{(p.team == Team::Left) ? 1.0f : -1.0f, 0.0f};
                ball_.pos = p.pos + normal * min_dist;

                if (p.is_stunned()) {
                    const float vn = dot(ball_.vel, normal);
                    if (vn < 0.0f) {
                        ball_.vel += normal * (-1.5f * vn);
                    }
                    continue;
                }

                if (p.is_goalie()) {
                    if (ball_.is_mega_strike) {
                        const float bspeed = length(ball_.vel);
                        const Vec2 impact_dir = (bspeed > 1e-4f) ? (ball_.vel * (1.0f / bspeed)) : (normal * -1.0f);
                        p.stun_timer = config_.mega_goalie_stun_duration;
                        p.vel = impact_dir * config_.mega_goalie_knockback_speed;
                        ball_.is_mega_strike = false;
                        ball_.curve_spin = 0.0f;
                        ball_.vel = normal * (config_.goalie_clear_speed * 0.45f);
                        ball_.z = 0.0f;
                        ball_.vz = 0.0f;
                        result.goalie_knocked_back = true;
                    } else {
                        const float clear_x = (p.team == Team::Left) ? 1.0f : -1.0f;
                        const float clear_y = std::clamp(normal.y * 0.5f, -0.45f, 0.45f);
                        Vec2 clear_dir{clear_x, clear_y};
                        const float len = length(clear_dir);
                        if (len > 1e-5f) {
                            clear_dir *= (1.0f / len);
                        }
                        ball_.vel = clear_dir * config_.goalie_clear_speed;
                        ball_.z = 0.0f;
                        ball_.vz = 0.0f;
                        ball_.curve_spin = 0.0f;
                        result.goalie_cleared = true;
                    }
                } else {
                    const float vn = dot(ball_.vel - p.vel, normal);
                    if (vn < 0.0f) {
                        ball_.vel += normal * (-1.35f * vn);
                    }
                    ball_.vel += p.vel * 0.35f;
                }
            }
        }

        if (shot_released) {
            players_[active_left_index_].shot_charge = 0.0f;
            players_[active_left_index_].mega_charge = 0.0f;
        }
    }

    void spawn_mega_balls(Team owner, Vec2 origin, Vec2 dir, float speed,
                          float curve_spin, bool is_perfect) noexcept {
        const float spread = config_.mega_ball_spread_rad;
        const std::array<float, kMaxMegaBalls> angles{-spread, spread, -spread * 1.7f};
        const size_t count = is_perfect ? 3 : 2;
        mega_balls_ = {};
        for (size_t i = 0; i < count; ++i) {
            const float a = angles[i];
            const float c = std::cos(a);
            const float s = std::sin(a);
            const Vec2 rot_dir{dir.x * c - dir.y * s, dir.x * s + dir.y * c};
            MegaBall& mb = mega_balls_[i];
            mb.pos = origin + rot_dir * 4.0f;
            mb.vel = rot_dir * speed;
            mb.radius = config_.ball_radius * 0.9f;
            mb.curve_spin = curve_spin;
            mb.ttl = config_.mega_ball_lifetime;
            mb.owner = owner;
            mb.active = true;
        }
    }

    void step_mega_balls(float dt, StepResult& result) noexcept {
        for (auto& mb : mega_balls_) {
            if (!mb.active) {
                continue;
            }
            mb.ttl -= dt;
            if (mb.ttl <= 0.0f) {
                mb.active = false;
                continue;
            }

            if (std::fabs(mb.curve_spin) > 1e-4f && length(mb.vel) > 40.0f) {
                const Vec2 perp{-mb.vel.y, mb.vel.x};
                mb.vel += perp * (mb.curve_spin * dt);
                mb.curve_spin *= std::max(0.0f, 1.0f - 0.8f * dt);
            }

            mb.pos += mb.vel * dt;

            if (mb.pos.y - mb.radius < config_.top) {
                mb.pos.y = config_.top + mb.radius;
                if (mb.vel.y < 0.0f) {
                    mb.vel.y = -mb.vel.y * config_.wall_restitution;
                }
            } else if (mb.pos.y + mb.radius > config_.bottom) {
                mb.pos.y = config_.bottom - mb.radius;
                if (mb.vel.y > 0.0f) {
                    mb.vel.y = -mb.vel.y * config_.wall_restitution;
                }
            }

            const bool in_goal_mouth_y =
                (mb.pos.y >= config_.goal_top) && (mb.pos.y <= config_.goal_bottom);
            if (!in_goal_mouth_y) {
                if (mb.pos.x - mb.radius < config_.left) {
                    mb.pos.x = config_.left + mb.radius;
                    if (mb.vel.x < 0.0f) {
                        mb.vel.x = -mb.vel.x * config_.wall_restitution;
                    }
                } else if (mb.pos.x + mb.radius > config_.right) {
                    mb.pos.x = config_.right - mb.radius;
                    if (mb.vel.x > 0.0f) {
                        mb.vel.x = -mb.vel.x * config_.wall_restitution;
                    }
                }
            } else {
                if (mb.pos.x + mb.radius <= config_.left) {
                    ++score_right_;
                    last_goal_team_ = Team::Right;
                    result.scored_by = Team::Right;
                    if (config_.auto_reset_on_goal) {
                        reset_kickoff();
                    } else {
                        mb.active = false;
                    }
                    return;
                }
                if (mb.pos.x - mb.radius >= config_.right) {
                    ++score_left_;
                    last_goal_team_ = Team::Left;
                    result.scored_by = Team::Left;
                    if (config_.auto_reset_on_goal) {
                        reset_kickoff();
                    } else {
                        mb.active = false;
                    }
                    return;
                }
            }

            for (auto& p : players_) {
                if (!p.is_goalie() || p.team == mb.owner) {
                    continue;
                }
                const Vec2 delta = mb.pos - p.pos;
                const float min_dist = p.radius + mb.radius;
                if (dot(delta, delta) < min_dist * min_dist) {
                    mb.active = false;
                    if (!p.is_stunned()) {
                        const float mspeed = length(mb.vel);
                        const Vec2 impact_dir = (mspeed > 1e-4f)
                            ? (mb.vel * (1.0f / mspeed))
                            : Vec2{(p.team == Team::Right) ? 1.0f : -1.0f, 0.0f};
                        p.stun_timer = config_.mega_goalie_stun_duration;
                        p.vel = impact_dir * config_.mega_goalie_knockback_speed;
                        result.goalie_knocked_back = true;
                    }
                    break;
                }
            }
        }
    }

    PitchConfig config_{};
    BallState ball_{};
    std::array<MegaBall, kMaxMegaBalls> mega_balls_{};
    std::array<PlayerState, kTotalPlayers> players_{};
    std::array<WallSpark, 4> wall_sparks_{};
    size_t active_left_index_ = 0;
    int score_left_ = 0;
    int score_right_ = 0;
    Team last_goal_team_ = Team::None;
    bool prev_charge_shot_ = false;
};

}  // namespace strikers
