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

enum class PowerUpType : uint8_t {
    None = 0,
    FreezeField = 1,
    SpeedBoots = 2,
    Shockwave = 3,
    GiantBall = 4
};

enum class CaptainType : uint8_t {
    Striker = 0,
    Enforcer = 1,
    Playmaker = 2,
    Speedster = 3,
    Dynamo = 4,
    Valkyrie = 5
};

static constexpr size_t kCaptainCount = 6;

enum class HyperStrikeType : uint8_t {
    PlasmaVolley = 0,
    ThunderSlam = 1,
    PhantomCurve = 2,
    HyperBlitz = 3,
    VoltSurge = 4,
    NovaBurst = 5
};

enum class RelicType : uint8_t {
    BumperWalls = 0,
    MagneticBall = 1,
    GiantGoalposts = 2,
    TeleportPass = 3,
    ChainLightningTackles = 4
};

static constexpr size_t kRelicCount = 5;

struct CaptainProfile {
    CaptainType type = CaptainType::Striker;
    HyperStrikeType hyper_strike = HyperStrikeType::PlasmaVolley;
    const char* name = "Striker";
    const char* hyper_name = "Plasma Volley";
    float speed_mult = 1.0f;
    float shot_power_mult = 1.0f;
    float tackle_power_mult = 1.0f;
    float pass_speed_mult = 1.0f;
    float turbo_efficiency_mult = 1.0f;
    float charge_speed_mult = 1.0f;
    float curve_mult = 1.0f;
    float radius_mult = 1.0f;
};

constexpr CaptainProfile get_captain_profile(CaptainType type) noexcept {
    switch (type) {
        case CaptainType::Striker:
            return {CaptainType::Striker, HyperStrikeType::PlasmaVolley,
                    "Striker", "Plasma Volley",
                    1.02f, 1.12f, 0.95f, 1.00f, 1.00f, 1.05f, 1.00f, 1.00f};
        case CaptainType::Enforcer:
            return {CaptainType::Enforcer, HyperStrikeType::ThunderSlam,
                    "Enforcer", "Thunder Slam",
                    0.90f, 1.06f, 1.35f, 0.92f, 0.90f, 0.95f, 0.80f, 1.18f};
        case CaptainType::Playmaker:
            return {CaptainType::Playmaker, HyperStrikeType::PhantomCurve,
                    "Playmaker", "Phantom Curve",
                    1.04f, 0.98f, 0.95f, 1.22f, 1.08f, 1.15f, 1.65f, 1.00f};
        case CaptainType::Speedster:
            return {CaptainType::Speedster, HyperStrikeType::HyperBlitz,
                    "Speedster", "Hyper Blitz",
                    1.22f, 0.95f, 0.85f, 1.08f, 1.35f, 1.20f, 1.10f, 0.92f};
        case CaptainType::Dynamo:
            return {CaptainType::Dynamo, HyperStrikeType::VoltSurge,
                    "Dynamo", "Volt Surge",
                    1.08f, 1.05f, 1.08f, 1.16f, 1.22f, 1.28f, 1.30f, 0.98f};
        case CaptainType::Valkyrie:
            return {CaptainType::Valkyrie, HyperStrikeType::NovaBurst,
                    "Valkyrie", "Nova Burst",
                    1.12f, 1.18f, 1.15f, 1.05f, 1.10f, 1.10f, 1.15f, 1.05f};
    }
    return {};
}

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

    // On-pitch power-up crate parameters
    float crate_radius = 16.0f;
    float crate_spawn_interval = 6.5f;
    bool auto_spawn_crates = true;
    float freeze_field_duration = 3.5f;
    float freeze_speed_multiplier = 0.20f;
    float speed_boots_duration = 5.0f;
    float speed_boots_multiplier = 1.45f;
    float shockwave_radius = 220.0f;
    float shockwave_knockback_speed = 480.0f;
    float shockwave_stun_duration = 1.20f;
    float shockwave_fx_duration = 0.45f;
    float giant_ball_duration = 6.0f;
    float giant_ball_scale = 2.2f;

    // Between-match relic modifiers & optional AI outfielders
    float bumper_wall_restitution_mult = 1.30f;
    float magnetic_ball_range = 220.0f;
    float magnetic_ball_accel = 420.0f;
    float giant_goal_expand = 36.0f;
    float chain_lightning_radius = 240.0f;
    float chain_lightning_stun_mult = 0.85f;
    bool ai_outfielders_enabled = false;
    float ai_outfielder_speed_scale = 1.0f;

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
    HyperStrikeType hyper_strike = HyperStrikeType::PlasmaVolley;

    bool is_airborne() const noexcept { return z > 0.5f; }
};

struct PowerUpCrate {
    Vec2 pos{0.0f, 0.0f};
    float radius = 16.0f;
    PowerUpType type = PowerUpType::None;
    bool active = false;
    float pulse_phase = 0.0f;
};

struct MegaBall {
    Vec2 pos{0.0f, 0.0f};
    Vec2 vel{0.0f, 0.0f};
    float radius = 10.0f;
    float curve_spin = 0.0f;
    float ttl = 0.0f;
    Team owner = Team::None;
    HyperStrikeType hyper_strike = HyperStrikeType::PlasmaVolley;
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
    CaptainType captain = CaptainType::Striker;
    bool is_captain = false;
    Vec2 pos{0.0f, 0.0f};
    Vec2 vel{0.0f, 0.0f};
    Vec2 facing{1.0f, 0.0f};
    float radius = 16.0f;
    float stun_timer = 0.0f;
    float dive_cooldown = 0.0f;
    float tackle_timer = 0.0f;
    float tackle_cooldown = 0.0f;
    float speed_boost_timer = 0.0f;
    float freeze_timer = 0.0f;
    float turbo_stamina = 1.0f;
    float shot_charge = 0.0f;
    float mega_charge = 0.0f;
    bool is_using_turbo = false;

    bool is_stunned() const noexcept { return stun_timer > 0.0f; }
    bool is_tackling() const noexcept { return tackle_timer > 0.0f; }
    bool is_goalie() const noexcept { return role == PlayerRole::Goalie; }
    bool has_speed_boost() const noexcept { return speed_boost_timer > 0.0f; }
    bool is_frozen() const noexcept { return freeze_timer > 0.0f; }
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
    PowerUpType powerup_collected = PowerUpType::None;
    Team powerup_collector_team = Team::None;
    HyperStrikeType hyper_strike_type = HyperStrikeType::PlasmaVolley;
    bool teleport_pass_triggered = false;
    bool chain_lightning_triggered = false;
};

class CagePitchSimulation {
public:
    static constexpr size_t kPlayersPerTeam = 3;
    static constexpr size_t kTotalPlayers = 6;
    static constexpr size_t kMaxMegaBalls = 3;
    static constexpr size_t kMaxCrates = 2;

    explicit CagePitchSimulation(const PitchConfig& config = PitchConfig{}) noexcept
        : config_(config) {
        reset_match();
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
    const std::array<PowerUpCrate, kMaxCrates>& crates() const noexcept { return crates_; }
    size_t active_powerup_crate_count() const noexcept {
        size_t count = 0;
        for (const auto& c : crates_) {
            if (c.active) {
                ++count;
            }
        }
        return count;
    }
    float giant_ball_timer() const noexcept { return giant_ball_timer_; }
    float shockwave_fx_timer() const noexcept { return shockwave_fx_timer_; }
    Vec2 shockwave_fx_origin() const noexcept { return shockwave_fx_origin_; }

    CaptainType left_captain() const noexcept { return left_captain_; }
    CaptainType right_captain() const noexcept { return right_captain_; }

    void select_left_captain(CaptainType captain) noexcept {
        left_captain_ = captain;
        apply_captain_to_team(Team::Left, captain);
    }

    void select_right_captain(CaptainType captain) noexcept {
        right_captain_ = captain;
        apply_captain_to_team(Team::Right, captain);
    }

    void add_relic(RelicType relic) noexcept {
        const size_t idx = static_cast<size_t>(relic);
        if (idx < relics_.size()) {
            relics_[idx] = true;
        }
    }

    void clear_relics() noexcept {
        relics_.fill(false);
    }

    bool has_relic(RelicType relic) const noexcept {
        const size_t idx = static_cast<size_t>(relic);
        return (idx < relics_.size()) ? relics_[idx] : false;
    }

    size_t active_relic_count() const noexcept {
        size_t count = 0;
        for (bool active : relics_) {
            if (active) {
                ++count;
            }
        }
        return count;
    }

    void set_ai_outfielders_enabled(bool enabled, float speed_scale = 1.0f) noexcept {
        config_.ai_outfielders_enabled = enabled;
        config_.ai_outfielder_speed_scale = std::max(0.4f, speed_scale);
    }

    float right_goal_top() const noexcept {
        if (!has_relic(RelicType::GiantGoalposts)) {
            return config_.goal_top;
        }
        return std::max(config_.top + 20.0f, config_.goal_top - config_.giant_goal_expand);
    }

    float right_goal_bottom() const noexcept {
        if (!has_relic(RelicType::GiantGoalposts)) {
            return config_.goal_bottom;
        }
        return std::min(config_.bottom - 20.0f, config_.goal_bottom + config_.giant_goal_expand);
    }

    RectF right_goal_box_effective() const noexcept {
        const float top = right_goal_top();
        const float bottom = right_goal_bottom();
        return {config_.right, top, config_.goal_depth, bottom - top};
    }

    std::array<Vec2, 4> effective_goalposts() const noexcept {
        return {{
            {config_.left, config_.goal_top},
            {config_.left, config_.goal_bottom},
            {config_.right, right_goal_top()},
            {config_.right, right_goal_bottom()},
        }};
    }

    bool spawn_powerup_crate(PowerUpType type, Vec2 pos) noexcept {
        if (type == PowerUpType::None) {
            return false;
        }
        for (auto& c : crates_) {
            if (!c.active) {
                c.pos.x = std::clamp(pos.x, config_.left + 70.0f, config_.right - 70.0f);
                c.pos.y = std::clamp(pos.y, config_.top + 50.0f, config_.bottom - 50.0f);
                c.radius = config_.crate_radius;
                c.type = type;
                c.active = true;
                c.pulse_phase = 0.0f;
                return true;
            }
        }
        return false;
    }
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
        ball_.hyper_strike = HyperStrikeType::PlasmaVolley;
        mega_balls_ = {};
        giant_ball_timer_ = 0.0f;
        shockwave_fx_timer_ = 0.0f;

        const float cx = config_.center_x();
        const float cy = config_.center_y();
        const float r = config_.player_radius;

        auto make_player = [r](uint8_t id, Team team, PlayerRole role,
                              CaptainType cap, bool is_cap, Vec2 pos, Vec2 facing) noexcept {
            PlayerState p{};
            p.id = id;
            p.team = team;
            p.role = role;
            p.captain = cap;
            p.is_captain = is_cap;
            p.pos = pos;
            p.facing = facing;
            p.radius = is_cap ? (r * get_captain_profile(cap).radius_mult) : r;
            p.turbo_stamina = 1.0f;
            return p;
        };

        players_[0] = make_player(0, Team::Left, PlayerRole::Outfielder, left_captain_, true, {cx - 140.0f, cy - 90.0f}, {1.0f, 0.0f});
        players_[1] = make_player(1, Team::Left, PlayerRole::Outfielder, left_captain_, false, {cx - 140.0f, cy + 90.0f}, {1.0f, 0.0f});
        players_[2] = make_player(2, Team::Left, PlayerRole::Goalie, left_captain_, false, {config_.left + config_.goalie_crease_offset, cy}, {1.0f, 0.0f});

        players_[3] = make_player(3, Team::Right, PlayerRole::Outfielder, right_captain_, true, {cx + 140.0f, cy - 90.0f}, {-1.0f, 0.0f});
        players_[4] = make_player(4, Team::Right, PlayerRole::Outfielder, right_captain_, false, {cx + 140.0f, cy + 90.0f}, {-1.0f, 0.0f});
        players_[5] = make_player(5, Team::Right, PlayerRole::Goalie, right_captain_, false, {config_.right - config_.goalie_crease_offset, cy}, {-1.0f, 0.0f});

        wall_sparks_ = {};
        prev_charge_shot_ = false;
    }

    void reset_match() noexcept {
        score_left_ = 0;
        score_right_ = 0;
        last_goal_team_ = Team::None;
        active_left_index_ = 0;
        crates_ = {};
        crate_spawn_timer_ = config_.crate_spawn_interval * 0.5f;
        crate_spawn_seq_ = 0;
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
        update_powerup_crates(dt, result);

        if (giant_ball_timer_ > 0.0f) {
            giant_ball_timer_ = std::max(0.0f, giant_ball_timer_ - dt);
            ball_.radius = (giant_ball_timer_ > 0.0f)
                ? (config_.ball_radius * config_.giant_ball_scale)
                : config_.ball_radius;
        }
        if (shockwave_fx_timer_ > 0.0f) {
            shockwave_fx_timer_ = std::max(0.0f, shockwave_fx_timer_ - dt);
        }

        // Magnetic Ball relic: gently pull loose ball toward active Left player
        if (has_relic(RelicType::MagneticBall) && !ball_.is_mega_strike) {
            const PlayerState& active = players_[active_left_index_];
            if (!active.is_stunned()) {
                const Vec2 to_player = active.pos - ball_.pos;
                const float dist = length(to_player);
                if (dist > 1e-3f && dist <= config_.magnetic_ball_range) {
                    ball_.vel += (to_player * (1.0f / dist)) * (config_.magnetic_ball_accel * dt);
                }
            }
        }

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

        const float wall_restitution = config_.wall_restitution *
            (has_relic(RelicType::BumperWalls) ? config_.bumper_wall_restitution_mult : 1.0f);

        // Top and bottom electrified cage walls
        if (ball_.pos.y - ball_.radius < config_.top) {
            ball_.pos.y = config_.top + ball_.radius;
            if (ball_.vel.y < 0.0f) {
                ball_.vel.y = -ball_.vel.y * wall_restitution;
            }
            result.hit_wall = true;
        } else if (ball_.pos.y + ball_.radius > config_.bottom) {
            ball_.pos.y = config_.bottom - ball_.radius;
            if (ball_.vel.y > 0.0f) {
                ball_.vel.y = -ball_.vel.y * wall_restitution;
            }
            result.hit_wall = true;
        }

        // Goalpost circle-circle deflections
        const float min_post_dist = ball_.radius + config_.post_radius;
        const float min_post_dist_sq = min_post_dist * min_post_dist;
        for (const Vec2& post : effective_goalposts()) {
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
        const float side_goal_top = (ball_.pos.x <= config_.center_x()) ? config_.goal_top : right_goal_top();
        const float side_goal_bottom = (ball_.pos.x <= config_.center_x()) ? config_.goal_bottom : right_goal_bottom();
        const bool in_goal_mouth_y =
            (ball_.pos.y >= side_goal_top) && (ball_.pos.y <= side_goal_bottom);

        if (!in_goal_mouth_y) {
            if (ball_.pos.x - ball_.radius < config_.left) {
                ball_.pos.x = config_.left + ball_.radius;
                if (ball_.vel.x < 0.0f) {
                    ball_.vel.x = -ball_.vel.x * wall_restitution;
                }
                result.hit_wall = true;
            } else if (ball_.pos.x + ball_.radius > config_.right) {
                ball_.pos.x = config_.right - ball_.radius;
                if (ball_.vel.x > 0.0f) {
                    ball_.vel.x = -ball_.vel.x * wall_restitution;
                }
                result.hit_wall = true;
            }
        } else {
            // Keep ball inside goal box side/back nets if it enters the mouth
            if (ball_.pos.x < config_.left || ball_.pos.x > config_.right) {
                if (ball_.pos.y - ball_.radius < side_goal_top) {
                    ball_.pos.y = side_goal_top + ball_.radius;
                    if (ball_.vel.y < 0.0f) {
                        ball_.vel.y = -ball_.vel.y * wall_restitution;
                    }
                } else if (ball_.pos.y + ball_.radius > side_goal_bottom) {
                    ball_.pos.y = side_goal_bottom - ball_.radius;
                    if (ball_.vel.y > 0.0f) {
                        ball_.vel.y = -ball_.vel.y * wall_restitution;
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
    static CaptainProfile player_profile(const PlayerState& p) noexcept {
        if (p.is_captain) {
            return get_captain_profile(p.captain);
        }
        return CaptainProfile{};
    }

    void apply_captain_to_team(Team team, CaptainType captain) noexcept {
        const CaptainProfile profile = get_captain_profile(captain);
        for (auto& p : players_) {
            if (p.team == team) {
                p.captain = captain;
                if (p.is_captain) {
                    p.radius = config_.player_radius * profile.radius_mult;
                }
            }
        }
    }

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

            const CaptainProfile profile = player_profile(active);
            if (has_relic(RelicType::TeleportPass)) {
                Vec2 recv_dir = teammate.facing;
                const float rlen = length(recv_dir);
                if (rlen > 1e-4f) {
                    recv_dir *= (1.0f / rlen);
                } else {
                    recv_dir = {1.0f, 0.0f};
                }
                ball_.pos = teammate.pos + recv_dir * (teammate.radius + ball_.radius + 4.0f);
                ball_.vel = recv_dir * (config_.pass_speed * 0.65f * profile.pass_speed_mult);
                result.teleport_pass_triggered = true;
            } else {
                ball_.vel = dir * (config_.pass_speed * profile.pass_speed_mult);
                ball_.pos = active.pos + dir * (active.radius + ball_.radius + 2.0f);
            }
            ball_.z = 0.0f;
            ball_.vz = 0.0f;
            ball_.curve_spin = 0.0f;
            ball_.is_mega_strike = false;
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
        const float g_top = is_left ? config_.goal_top : right_goal_top();
        const float g_bottom = is_left ? config_.goal_bottom : right_goal_bottom();
        const float min_y = g_top + goalie.radius;
        const float max_y = g_bottom - goalie.radius;
        const float target_y = std::clamp(ball_.pos.y, min_y, max_y);

        const Vec2 to_ball = ball_.pos - goalie.pos;
        const float dist_to_ball = length(to_ball);
        const bool ball_on_my_half = is_left
            ? (ball_.pos.x < config_.center_x())
            : (ball_.pos.x > config_.center_x());
        const bool ball_approaching = is_left
            ? (ball_.vel.x < -40.0f)
            : (ball_.vel.x > 40.0f);

        const bool frozen = goalie.is_frozen();
        if (!frozen &&
            ball_on_my_half &&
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
            const float max_speed = config_.goalie_speed * (frozen ? config_.freeze_speed_multiplier : 1.0f);
            const float speed = std::min(max_speed, dist * 12.0f);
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
            p.speed_boost_timer = std::max(0.0f, p.speed_boost_timer - dt);
            p.freeze_timer = std::max(0.0f, p.freeze_timer - dt);

            const CaptainProfile profile = player_profile(p);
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
                    const float freeze_mult = p.is_frozen() ? config_.freeze_speed_multiplier : 1.0f;
                    p.vel = p.facing * (config_.player_tackle_speed * profile.speed_mult * freeze_mult);
                    p.tackle_timer = config_.tackle_duration;
                    p.tackle_cooldown = config_.tackle_cooldown;
                    p.shot_charge = 0.0f;
                    p.mega_charge = 0.0f;
                    p.is_using_turbo = false;
                    actively_driven = true;
                } else if (p.is_tackling()) {
                    actively_driven = true;
                } else {
                    float speed_mult = profile.speed_mult;
                    if (p.has_speed_boost()) {
                        speed_mult *= config_.speed_boots_multiplier;
                    }
                    if (p.is_frozen()) {
                        speed_mult *= config_.freeze_speed_multiplier;
                    }
                    if (active_input.turbo && move_len > 1e-4f && (p.turbo_stamina > 0.0f || p.has_speed_boost())) {
                        speed_mult *= config_.turbo_speed_multiplier;
                        if (!p.has_speed_boost()) {
                            p.turbo_stamina = std::max(0.0f, p.turbo_stamina - (config_.turbo_drain_rate / profile.turbo_efficiency_mult) * dt);
                        }
                        p.is_using_turbo = true;
                    } else {
                        p.is_using_turbo = false;
                        if (!active_input.turbo) {
                            p.turbo_stamina = std::min(1.0f, p.turbo_stamina + (config_.turbo_regen_rate * profile.turbo_efficiency_mult) * dt);
                        }
                    }

                    if (active_input.charge_shot) {
                        if (p.shot_charge < 1.0f) {
                            p.shot_charge = std::min(1.0f, p.shot_charge + (dt * profile.charge_speed_mult) / config_.shot_charge_time);
                        } else {
                            p.mega_charge = std::min(1.0f, p.mega_charge + (dt * profile.charge_speed_mult) / config_.mega_charge_time);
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
            } else if (config_.ai_outfielders_enabled && p.team == Team::Right) {
                const CaptainProfile ai_prof = player_profile(p);
                const float freeze_mult = p.is_frozen() ? config_.freeze_speed_multiplier : 1.0f;
                const float ai_speed = config_.player_speed * ai_prof.speed_mult * config_.ai_outfielder_speed_scale * freeze_mult;
                const Vec2 target = (i == 3)
                    ? ball_.pos
                    : Vec2{std::clamp(ball_.pos.x + 110.0f, config_.center_x() - 40.0f, config_.right - 90.0f),
                           config_.center_y() + (ball_.pos.y > config_.center_y() ? -95.0f : 95.0f)};
                const Vec2 delta = target - p.pos;
                const float dist = length(delta);
                if (dist > 4.0f) {
                    const Vec2 dir = delta * (1.0f / dist);
                    p.vel = dir * ai_speed;
                    p.facing = dir;
                    actively_driven = true;
                }
                const float kick_dist = p.radius + ball_.radius + config_.kick_reach * 0.75f;
                if (length(ball_.pos - p.pos) <= kick_dist && ball_.z <= config_.lob_clearance_height) {
                    Vec2 goal_dir = Vec2{config_.left, config_.center_y()} - ball_.pos;
                    const float glen = length(goal_dir);
                    if (glen > 1e-4f) {
                        goal_dir *= (1.0f / glen);
                    } else {
                        goal_dir = {-1.0f, 0.0f};
                    }
                    ball_.vel = goal_dir * (config_.player_kick_speed * ai_prof.shot_power_mult * config_.ai_outfielder_speed_scale);
                    ball_.z = 0.0f;
                    ball_.vz = 0.0f;
                    ball_.is_mega_strike = false;
                }
            } else {
                p.is_using_turbo = false;
                p.shot_charge = 0.0f;
                p.mega_charge = 0.0f;
                p.turbo_stamina = std::min(1.0f, p.turbo_stamina + (config_.turbo_regen_rate * profile.turbo_efficiency_mult) * dt);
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

    void apply_slide_tackle_hit(const PlayerState& tackler, PlayerState& victim,
                                size_t victim_idx, Vec2 knock_dir,
                                StepResult& result) noexcept {
        const CaptainProfile prof = player_profile(tackler);
        victim.vel = knock_dir * (config_.tackle_knockback_speed * prof.tackle_power_mult);
        victim.stun_timer = std::max(victim.stun_timer, config_.tackle_stun_duration * prof.tackle_power_mult);
        result.tackle_hit = true;

        // Knock loose / steal the ball if the tackled opponent was in control range
        const float steal_reach = victim.radius + ball_.radius + config_.kick_reach;
        const Vec2 ball_delta = ball_.pos - victim.pos;
        if (ball_.z <= config_.lob_clearance_height &&
            dot(ball_delta, ball_delta) <= steal_reach * steal_reach) {
            const float flen = length(tackler.facing);
            const Vec2 steal_dir = (flen > 1e-4f) ? (tackler.facing * (1.0f / flen)) : knock_dir;
            ball_.vel = steal_dir * (config_.player_tackle_speed * 0.85f);
            ball_.is_mega_strike = false;
            ball_.curve_spin = 0.0f;
        }

        if (tackler.team == Team::Left && has_relic(RelicType::ChainLightningTackles)) {
            trigger_chain_lightning(victim_idx, victim.team, prof.tackle_power_mult, result);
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
                            apply_slide_tackle_hit(a, b, j, normal, result);
                        }
                        if (b.is_tackling() && !a.is_stunned()) {
                            apply_slide_tackle_hit(b, a, i, normal * -1.0f, result);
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
                    const CaptainProfile profile = player_profile(p);
                    const float charge = std::clamp(p.shot_charge, 0.0f, 1.0f);
                    const float mega = std::clamp(p.mega_charge, 0.0f, 1.0f);
                    const bool is_mega = (charge >= 0.99f && mega >= config_.mega_strike_threshold);
                    const float sweet_min = (profile.hyper_strike == HyperStrikeType::PhantomCurve)
                        ? std::max(0.45f, config_.skill_sweet_spot_min - 0.08f)
                        : config_.skill_sweet_spot_min;
                    const float sweet_max = (profile.hyper_strike == HyperStrikeType::PhantomCurve)
                        ? std::min(0.98f, config_.skill_sweet_spot_max + 0.03f)
                        : config_.skill_sweet_spot_max;
                    const bool is_perfect = is_mega && (mega >= sweet_min && mega <= sweet_max);

                    Vec2 shot_dir = p.facing;
                    const float dir_len = length(shot_dir);
                    shot_dir = (dir_len > 1e-5f) ? (shot_dir * (1.0f / dir_len)) : Vec2{1.0f, 0.0f};

                    float curve_spin = 0.0f;
                    const float move_len = length(active_input.move);
                    if (move_len > 1e-4f && charge >= config_.charged_shot_threshold) {
                        const Vec2 move_dir = active_input.move * (1.0f / move_len);
                        const float cross = shot_dir.x * move_dir.y - shot_dir.y * move_dir.x;
                        curve_spin = cross * config_.shot_curve_strength * profile.curve_mult;
                    }

                    if (is_mega) {
                        float speed = config_.mega_strike_speed +
                            (is_perfect ? config_.skill_perfect_speed_bonus : 0.0f);
                        if (profile.hyper_strike == HyperStrikeType::PlasmaVolley) {
                            speed *= 1.12f;
                        } else if (profile.hyper_strike == HyperStrikeType::HyperBlitz) {
                            speed *= 1.10f;
                            p.speed_boost_timer = std::max(p.speed_boost_timer, 3.0f);
                        } else if (profile.hyper_strike == HyperStrikeType::PhantomCurve) {
                            curve_spin *= 1.45f;
                            if (std::fabs(curve_spin) < 0.2f) {
                                const float goal_dir_y = (p.pos.y > config_.center_y()) ? -1.0f : 1.0f;
                                curve_spin = goal_dir_y * config_.shot_curve_strength * profile.curve_mult;
                            }
                        } else if (profile.hyper_strike == HyperStrikeType::VoltSurge) {
                            speed *= 1.14f;
                            p.turbo_stamina = 1.0f;
                            p.speed_boost_timer = std::max(p.speed_boost_timer, 2.0f);
                        } else if (profile.hyper_strike == HyperStrikeType::NovaBurst) {
                            speed *= 1.18f;
                        }

                        ball_.vel = shot_dir * speed;
                        ball_.z = 0.0f;
                        ball_.vz = 0.0f;
                        ball_.curve_spin = curve_spin;
                        ball_.is_mega_strike = true;
                        ball_.hyper_strike = profile.hyper_strike;
                        spawn_mega_balls(p.team, profile.hyper_strike, ball_.pos, shot_dir, speed * 0.95f, curve_spin, is_perfect);
                        result.shot_fired = true;
                        result.charged_shot = true;
                        result.mega_strike_fired = true;
                        result.perfect_skill_shot = is_perfect;
                        result.hyper_strike_type = profile.hyper_strike;
                    } else {
                        const float speed = (config_.player_kick_speed +
                            (config_.charged_shot_speed - config_.player_kick_speed) * charge) * profile.shot_power_mult;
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
                        const bool is_thunder = (ball_.hyper_strike == HyperStrikeType::ThunderSlam ||
                                                 ball_.hyper_strike == HyperStrikeType::NovaBurst);
                        p.stun_timer = config_.mega_goalie_stun_duration * (is_thunder ? 1.65f : 1.0f);
                        p.vel = impact_dir * (config_.mega_goalie_knockback_speed * (is_thunder ? 1.35f : 1.0f));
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

    void spawn_mega_balls(Team owner, HyperStrikeType hyper_strike, Vec2 origin, Vec2 dir,
                          float speed, float curve_spin, bool is_perfect) noexcept {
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
            mb.hyper_strike = hyper_strike;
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

            const float wall_restitution = config_.wall_restitution *
                (has_relic(RelicType::BumperWalls) ? config_.bumper_wall_restitution_mult : 1.0f);

            if (mb.pos.y - mb.radius < config_.top) {
                mb.pos.y = config_.top + mb.radius;
                if (mb.vel.y < 0.0f) {
                    mb.vel.y = -mb.vel.y * wall_restitution;
                }
            } else if (mb.pos.y + mb.radius > config_.bottom) {
                mb.pos.y = config_.bottom - mb.radius;
                if (mb.vel.y > 0.0f) {
                    mb.vel.y = -mb.vel.y * wall_restitution;
                }
            }

            const float side_goal_top = (mb.pos.x <= config_.center_x()) ? config_.goal_top : right_goal_top();
            const float side_goal_bottom = (mb.pos.x <= config_.center_x()) ? config_.goal_bottom : right_goal_bottom();
            const bool in_goal_mouth_y =
                (mb.pos.y >= side_goal_top) && (mb.pos.y <= side_goal_bottom);
            if (!in_goal_mouth_y) {
                if (mb.pos.x - mb.radius < config_.left) {
                    mb.pos.x = config_.left + mb.radius;
                    if (mb.vel.x < 0.0f) {
                        mb.vel.x = -mb.vel.x * wall_restitution;
                    }
                } else if (mb.pos.x + mb.radius > config_.right) {
                    mb.pos.x = config_.right - mb.radius;
                    if (mb.vel.x > 0.0f) {
                        mb.vel.x = -mb.vel.x * wall_restitution;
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
                        const bool is_thunder = (mb.hyper_strike == HyperStrikeType::ThunderSlam ||
                                                 mb.hyper_strike == HyperStrikeType::NovaBurst);
                        p.stun_timer = config_.mega_goalie_stun_duration * (is_thunder ? 1.65f : 1.0f);
                        p.vel = impact_dir * (config_.mega_goalie_knockback_speed * (is_thunder ? 1.35f : 1.0f));
                        result.goalie_knocked_back = true;
                    }
                    break;
                }
            }
        }
    }

    void update_powerup_crates(float dt, StepResult& result) noexcept {
        if (config_.auto_spawn_crates) {
            crate_spawn_timer_ -= dt;
            if (crate_spawn_timer_ <= 0.0f) {
                crate_spawn_timer_ = config_.crate_spawn_interval;
                if (active_powerup_crate_count() < kMaxCrates) {
                    static constexpr std::array<PowerUpType, 4> kTypes{
                        PowerUpType::FreezeField,
                        PowerUpType::SpeedBoots,
                        PowerUpType::Shockwave,
                        PowerUpType::GiantBall
                    };
                    static constexpr std::array<Vec2, 4> kSpots{{
                        {440.0f, 220.0f},
                        {840.0f, 500.0f},
                        {640.0f, 180.0f},
                        {640.0f, 540.0f}
                    }};
                    const size_t idx = crate_spawn_seq_ % kTypes.size();
                    ++crate_spawn_seq_;
                    spawn_powerup_crate(kTypes[idx], kSpots[(idx + crate_spawn_seq_) % kSpots.size()]);
                }
            }
        }

        for (auto& crate : crates_) {
            if (!crate.active) {
                continue;
            }
            crate.pulse_phase += dt * 4.0f;

            for (auto& p : players_) {
                if (p.is_goalie() || p.is_stunned()) {
                    continue;
                }
                const Vec2 delta = p.pos - crate.pos;
                const float min_dist = p.radius + crate.radius;
                if (dot(delta, delta) <= min_dist * min_dist) {
                    const PowerUpType collected_type = crate.type;
                    crate.active = false;
                    apply_powerup(p, collected_type, result);
                    break;
                }
            }
        }
    }

    void apply_powerup(PlayerState& collector, PowerUpType type, StepResult& result) noexcept {
        result.powerup_collected = type;
        result.powerup_collector_team = collector.team;

        switch (type) {
            case PowerUpType::FreezeField: {
                for (auto& p : players_) {
                    if (p.team != collector.team) {
                        p.freeze_timer = std::max(p.freeze_timer, config_.freeze_field_duration);
                    }
                }
                break;
            }
            case PowerUpType::SpeedBoots: {
                collector.speed_boost_timer = std::max(collector.speed_boost_timer, config_.speed_boots_duration);
                collector.turbo_stamina = 1.0f;
                break;
            }
            case PowerUpType::Shockwave: {
                shockwave_fx_origin_ = collector.pos;
                shockwave_fx_timer_ = config_.shockwave_fx_duration;
                const float r_sq = config_.shockwave_radius * config_.shockwave_radius;
                for (auto& p : players_) {
                    if (p.team == collector.team) {
                        continue;
                    }
                    const Vec2 delta = p.pos - collector.pos;
                    const float d_sq = dot(delta, delta);
                    if (d_sq <= r_sq) {
                        const float d = std::sqrt(d_sq);
                        const Vec2 dir = (d > 1e-4f) ? (delta * (1.0f / d)) : Vec2{(collector.team == Team::Left) ? 1.0f : -1.0f, 0.0f};
                        p.vel = dir * config_.shockwave_knockback_speed;
                        p.stun_timer = std::max(p.stun_timer, config_.shockwave_stun_duration);
                    }
                }
                const Vec2 ball_delta = ball_.pos - collector.pos;
                const float bd_sq = dot(ball_delta, ball_delta);
                if (bd_sq <= r_sq) {
                    const float bd = std::sqrt(bd_sq);
                    const Vec2 bdir = (bd > 1e-4f) ? (ball_delta * (1.0f / bd)) : collector.facing;
                    ball_.vel += bdir * (config_.shockwave_knockback_speed * 0.75f);
                }
                break;
            }
            case PowerUpType::GiantBall: {
                giant_ball_timer_ = config_.giant_ball_duration;
                ball_.radius = config_.ball_radius * config_.giant_ball_scale;
                break;
            }
            case PowerUpType::None:
            default:
                break;
        }
    }

    void trigger_chain_lightning(size_t primary_victim_idx, Team victim_team,
                                 float tackle_power_mult, StepResult& result) noexcept {
        const Vec2 origin = players_[primary_victim_idx].pos;
        const float r_sq = config_.chain_lightning_radius * config_.chain_lightning_radius;
        for (size_t k = 0; k < players_.size(); ++k) {
            if (k == primary_victim_idx || players_[k].team != victim_team || players_[k].is_stunned()) {
                continue;
            }
            const Vec2 d = players_[k].pos - origin;
            const float d_sq = dot(d, d);
            if (d_sq <= r_sq) {
                const float dist = std::sqrt(d_sq);
                const Vec2 dir = (dist > 1e-4f) ? (d * (1.0f / dist)) : Vec2{1.0f, 0.0f};
                players_[k].vel = dir * (config_.tackle_knockback_speed * 0.75f * tackle_power_mult);
                players_[k].stun_timer = std::max(
                    players_[k].stun_timer,
                    config_.tackle_stun_duration * config_.chain_lightning_stun_mult * tackle_power_mult);
                result.chain_lightning_triggered = true;
            }
        }
    }

    PitchConfig config_{};
    BallState ball_{};
    std::array<MegaBall, kMaxMegaBalls> mega_balls_{};
    std::array<PowerUpCrate, kMaxCrates> crates_{};
    std::array<PlayerState, kTotalPlayers> players_{};
    std::array<WallSpark, 4> wall_sparks_{};
    size_t active_left_index_ = 0;
    int score_left_ = 0;
    int score_right_ = 0;
    Team last_goal_team_ = Team::None;
    bool prev_charge_shot_ = false;
    float crate_spawn_timer_ = 3.25f;
    size_t crate_spawn_seq_ = 0;
    float giant_ball_timer_ = 0.0f;
    float shockwave_fx_timer_ = 0.0f;
    Vec2 shockwave_fx_origin_{0.0f, 0.0f};
    CaptainType left_captain_ = CaptainType::Striker;
    CaptainType right_captain_ = CaptainType::Enforcer;
    std::array<bool, kRelicCount> relics_{};
};

}  // namespace strikers
