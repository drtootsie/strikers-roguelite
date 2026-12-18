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
    float max_ball_speed = 1100.0f;
    bool auto_reset_on_goal = true;

    // 3v3 player & electric fence parameters
    float player_radius = 16.0f;
    float player_speed = 320.0f;
    float player_drag = 6.0f;
    float player_kick_speed = 680.0f;
    float player_tackle_speed = 520.0f;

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
};

struct PlayerInput {
    Vec2 move{0.0f, 0.0f};
    bool kick = false;
    bool tackle = false;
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

    bool is_stunned() const noexcept { return stun_timer > 0.0f; }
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
};

class CagePitchSimulation {
public:
    static constexpr size_t kPlayersPerTeam = 3;
    static constexpr size_t kTotalPlayers = 6;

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

        const float cx = config_.center_x();
        const float cy = config_.center_y();
        const float r = config_.player_radius;

        players_[0] = {0, Team::Left, PlayerRole::Outfielder, {cx - 140.0f, cy - 90.0f}, {0.0f, 0.0f}, {1.0f, 0.0f}, r, 0.0f, 0.0f};
        players_[1] = {1, Team::Left, PlayerRole::Outfielder, {cx - 140.0f, cy + 90.0f}, {0.0f, 0.0f}, {1.0f, 0.0f}, r, 0.0f, 0.0f};
        players_[2] = {2, Team::Left, PlayerRole::Goalie, {config_.left + config_.goalie_crease_offset, cy}, {0.0f, 0.0f}, {1.0f, 0.0f}, r, 0.0f, 0.0f};

        players_[3] = {3, Team::Right, PlayerRole::Outfielder, {cx + 140.0f, cy - 90.0f}, {0.0f, 0.0f}, {-1.0f, 0.0f}, r, 0.0f, 0.0f};
        players_[4] = {4, Team::Right, PlayerRole::Outfielder, {cx + 140.0f, cy + 90.0f}, {0.0f, 0.0f}, {-1.0f, 0.0f}, r, 0.0f, 0.0f};
        players_[5] = {5, Team::Right, PlayerRole::Goalie, {config_.right - config_.goalie_crease_offset, cy}, {0.0f, 0.0f}, {-1.0f, 0.0f}, r, 0.0f, 0.0f};

        wall_sparks_ = {};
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

        update_players(dt, active_input, result);
        resolve_player_collisions();

        // Clamp speed before integration
        const float speed = length(ball_.vel);
        if (speed > config_.max_ball_speed && speed > 1e-6f) {
            ball_.vel *= (config_.max_ball_speed / speed);
        }

        // Integrate position and apply turf drag
        ball_.pos += ball_.vel * dt;
        if (config_.ball_drag > 0.0f) {
            const float damp = std::max(0.0f, 1.0f - config_.ball_drag * dt);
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
            resolve_player_ball_interactions(active_input, result);
        }

        return result;
    }

private:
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

    void update_players(float dt, const PlayerInput& active_input, StepResult& result) noexcept {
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

            bool actively_driven = false;
            if (!p.is_stunned()) {
                if (i == active_left_index_) {
                    const float move_len = length(active_input.move);
                    if (move_len > 1e-4f) {
                        const Vec2 dir = active_input.move * (1.0f / move_len);
                        const Vec2 clamped_move = (move_len > 1.0f) ? dir : active_input.move;
                        p.vel = clamped_move * config_.player_speed;
                        p.facing = dir;
                        actively_driven = true;
                    }
                    if (active_input.tackle) {
                        p.vel = p.facing * config_.player_tackle_speed;
                        actively_driven = true;
                    }
                } else if (p.is_goalie()) {
                    update_goalie_ai(p);
                    actively_driven = true;
                }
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

    void resolve_player_collisions() noexcept {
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
                }
            }
        }
    }

    void resolve_player_ball_interactions(const PlayerInput& active_input, StepResult& result) noexcept {
        for (size_t i = 0; i < players_.size(); ++i) {
            const PlayerState& p = players_[i];
            const Vec2 delta = ball_.pos - p.pos;
            const float min_dist = p.radius + ball_.radius;
            const float dist_sq = dot(delta, delta);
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
                    const float clear_x = (p.team == Team::Left) ? 1.0f : -1.0f;
                    const float clear_y = std::clamp(normal.y * 0.5f, -0.45f, 0.45f);
                    Vec2 clear_dir{clear_x, clear_y};
                    const float len = length(clear_dir);
                    if (len > 1e-5f) {
                        clear_dir *= (1.0f / len);
                    }
                    ball_.vel = clear_dir * config_.goalie_clear_speed;
                    result.goalie_cleared = true;
                } else if (i == active_left_index_ && active_input.kick) {
                    ball_.vel = p.facing * config_.player_kick_speed;
                } else {
                    const float vn = dot(ball_.vel - p.vel, normal);
                    if (vn < 0.0f) {
                        ball_.vel += normal * (-1.35f * vn);
                    }
                    ball_.vel += p.vel * 0.35f;
                }
            }
        }
    }

    PitchConfig config_{};
    BallState ball_{};
    std::array<PlayerState, kTotalPlayers> players_{};
    std::array<WallSpark, 4> wall_sparks_{};
    size_t active_left_index_ = 0;
    int score_left_ = 0;
    int score_right_ = 0;
    Team last_goal_team_ = Team::None;
};

}  // namespace strikers
