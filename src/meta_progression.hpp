#pragma once

#include "cage_pitch.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>

namespace strikers {

enum class PitchTheme : uint8_t {
    NeonCage = 0,
    CyberGrid = 1,
    IronForge = 2,
    FrostVault = 3
};

static constexpr size_t kPitchThemeCount = 4;

struct ColorRGBA {
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;
    uint8_t a = 255;
};

/** Visual palette and shop pricing for an unlockable arena pitch theme. */
struct PitchThemeProfile {
    PitchTheme theme = PitchTheme::NeonCage;
    const char* name = "NEON CAGE";
    const char* subtitle = "EMERALD TURF";
    uint32_t cost = 0;
    ColorRGBA turf_primary{18, 78, 42, 255};
    ColorRGBA turf_stripe{22, 92, 50, 255};
    ColorRGBA fence_primary{56, 189, 248, 255};
    ColorRGBA fence_arc{125, 211, 252, 180};
    ColorRGBA markings{226, 232, 240, 180};
};

constexpr PitchThemeProfile get_pitch_theme_profile(PitchTheme theme) noexcept {
    switch (theme) {
        case PitchTheme::NeonCage:
            return {PitchTheme::NeonCage, "NEON CAGE", "EMERALD TURF", 0,
                    {18, 78, 42, 255}, {22, 92, 50, 255},
                    {56, 189, 248, 255}, {125, 211, 252, 180}, {226, 232, 240, 180}};
        case PitchTheme::CyberGrid:
            return {PitchTheme::CyberGrid, "CYBER GRID", "NEON SYNTH", 40,
                    {22, 24, 58, 255}, {30, 34, 78, 255},
                    {232, 121, 249, 255}, {56, 189, 248, 190}, {192, 132, 252, 190}};
        case PitchTheme::IronForge:
            return {PitchTheme::IronForge, "IRON FORGE", "MOLTEN STEEL", 75,
                    {46, 24, 24, 255}, {62, 32, 28, 255},
                    {251, 146, 60, 255}, {250, 204, 21, 190}, {253, 186, 116, 180}};
        case PitchTheme::FrostVault:
            return {PitchTheme::FrostVault, "FROST VAULT", "GLACIER ICE", 100,
                    {18, 56, 78, 255}, {24, 74, 102, 255},
                    {165, 243, 252, 255}, {224, 242, 254, 200}, {224, 242, 254, 190}};
    }
    return {};
}

constexpr uint32_t get_captain_unlock_cost(CaptainType captain) noexcept {
    switch (captain) {
        case CaptainType::Striker:
        case CaptainType::Enforcer:
        case CaptainType::Playmaker:
        case CaptainType::Speedster:
            return 0;
        case CaptainType::Dynamo:
            return 50;
        case CaptainType::Valkyrie:
            return 80;
    }
    return 0;
}

enum class AchievementId : uint8_t {
    FirstStrike = 0,
    MegaOverdrive = 1,
    SweetSpotSniper = 2,
    HighVoltage = 3,
    SupplyDrop = 4,
    RelicHunter = 5,
    IronSlayer = 6,
    LockerRoomVIP = 7
};

static constexpr size_t kAchievementCount = 8;

/** Metadata and coin reward for a persistent achievement. */
struct AchievementProfile {
    AchievementId id = AchievementId::FirstStrike;
    const char* key = "first_strike";
    const char* title = "FIRST STRIKE";
    const char* description = "SCORE A GOAL";
    uint32_t coin_reward = 15;
};

constexpr AchievementProfile get_achievement_profile(AchievementId id) noexcept {
    switch (id) {
        case AchievementId::FirstStrike:
            return {AchievementId::FirstStrike, "first_strike", "FIRST STRIKE", "SCORE A GOAL", 15};
        case AchievementId::MegaOverdrive:
            return {AchievementId::MegaOverdrive, "mega_overdrive", "MEGA OVERDRIVE", "FIRE A MEGA STRIKE", 15};
        case AchievementId::SweetSpotSniper:
            return {AchievementId::SweetSpotSniper, "sweet_spot_sniper", "SWEET SPOT SNIPER", "PERFECT SKILL SHOT", 25};
        case AchievementId::HighVoltage:
            return {AchievementId::HighVoltage, "high_voltage", "HIGH VOLTAGE", "WALL SLAM OR CHAIN STUN", 15};
        case AchievementId::SupplyDrop:
            return {AchievementId::SupplyDrop, "supply_drop", "SUPPLY DROP", "GRAB POWER-UP CRATE", 15};
        case AchievementId::RelicHunter:
            return {AchievementId::RelicHunter, "relic_hunter", "RELIC HUNTER", "DRAFT A TOURNEY RELIC", 20};
        case AchievementId::IronSlayer:
            return {AchievementId::IronSlayer, "iron_slayer", "IRON SLAYER", "DEFEAT IRON STRIKERS", 50};
        case AchievementId::LockerRoomVIP:
            return {AchievementId::LockerRoomVIP, "locker_room_vip", "LOCKER ROOM VIP", "BUY A SHOP UNLOCK", 25};
    }
    return {};
}

enum class ToastKind : uint8_t {
    Achievement = 0,
    Unlock = 1,
    Warning = 2
};

struct ToastNotification {
    std::string title;
    std::string subtitle;
    float timer = 0.0f;
    float duration = 3.5f;
    ToastKind kind = ToastKind::Achievement;
    bool active = false;
};

/** Persistent Locker Room meta-shop, currency, achievements, and toast queue. */
class MetaProgression {
public:
    static constexpr size_t kMaxToasts = 8;
    static constexpr uint32_t kSaveVersion = 1;
    static constexpr uint32_t kGoalCoinReward = 5;
    static constexpr uint32_t kRoundWinCoinReward = 20;
    static constexpr uint32_t kBossBonusCoinReward = 30;
    static constexpr uint32_t kMatchLossCoinReward = 5;

    MetaProgression() noexcept {
        reset_defaults();
    }

    void reset_defaults() noexcept {
        coins_ = 0;
        total_goals_ = 0;
        total_wins_ = 0;
        championships_ = 0;
        selected_captain_ = CaptainType::Striker;
        selected_pitch_ = PitchTheme::NeonCage;
        unlocked_captains_.fill(false);
        unlocked_pitches_.fill(false);
        unlocked_achievements_.fill(false);
        ensure_starter_unlocks();
        clear_toasts();
        dirty_ = false;
    }

    uint32_t coins() const noexcept { return coins_; }
    uint32_t total_goals() const noexcept { return total_goals_; }
    uint32_t total_wins() const noexcept { return total_wins_; }
    uint32_t championships() const noexcept { return championships_; }

    CaptainType selected_captain() const noexcept { return selected_captain_; }
    PitchTheme selected_pitch() const noexcept { return selected_pitch_; }

    void add_coins(uint32_t amount) noexcept {
        if (amount == 0) {
            return;
        }
        coins_ += amount;
        dirty_ = true;
    }

    bool is_captain_unlocked(CaptainType captain) const noexcept {
        const size_t idx = static_cast<size_t>(captain);
        return (idx < unlocked_captains_.size()) ? unlocked_captains_[idx] : false;
    }

    bool is_pitch_unlocked(PitchTheme pitch) const noexcept {
        const size_t idx = static_cast<size_t>(pitch);
        return (idx < unlocked_pitches_.size()) ? unlocked_pitches_[idx] : false;
    }

    bool is_achievement_unlocked(AchievementId id) const noexcept {
        const size_t idx = static_cast<size_t>(id);
        return (idx < unlocked_achievements_.size()) ? unlocked_achievements_[idx] : false;
    }

    size_t unlocked_achievement_count() const noexcept {
        size_t count = 0;
        for (bool unlocked : unlocked_achievements_) {
            if (unlocked) {
                ++count;
            }
        }
        return count;
    }

    bool select_captain(CaptainType captain) noexcept {
        if (!is_captain_unlocked(captain)) {
            return false;
        }
        if (selected_captain_ != captain) {
            selected_captain_ = captain;
            dirty_ = true;
        }
        return true;
    }

    bool select_pitch(PitchTheme pitch) noexcept {
        if (!is_pitch_unlocked(pitch)) {
            return false;
        }
        if (selected_pitch_ != pitch) {
            selected_pitch_ = pitch;
            dirty_ = true;
        }
        return true;
    }

    bool purchase_captain(CaptainType captain) {
        const size_t idx = static_cast<size_t>(captain);
        if (idx >= unlocked_captains_.size() || unlocked_captains_[idx]) {
            return false;
        }
        const uint32_t cost = get_captain_unlock_cost(captain);
        if (coins_ < cost) {
            push_toast("NEED MORE COINS",
                       std::string("COST ") + std::to_string(cost) + " COINS",
                       2.2f, ToastKind::Warning);
            return false;
        }
        coins_ -= cost;
        unlocked_captains_[idx] = true;
        selected_captain_ = captain;
        dirty_ = true;
        const auto prof = get_captain_profile(captain);
        push_toast(std::string("CAPTAIN UNLOCKED: ") + prof.name,
                   std::string("HYPER: ") + prof.hyper_name,
                   3.5f, ToastKind::Unlock);
        unlock_achievement(AchievementId::LockerRoomVIP);
        return true;
    }

    bool purchase_pitch(PitchTheme pitch) {
        const size_t idx = static_cast<size_t>(pitch);
        if (idx >= unlocked_pitches_.size() || unlocked_pitches_[idx]) {
            return false;
        }
        const auto prof = get_pitch_theme_profile(pitch);
        if (coins_ < prof.cost) {
            push_toast("NEED MORE COINS",
                       std::string("COST ") + std::to_string(prof.cost) + " COINS",
                       2.2f, ToastKind::Warning);
            return false;
        }
        coins_ -= prof.cost;
        unlocked_pitches_[idx] = true;
        selected_pitch_ = pitch;
        dirty_ = true;
        push_toast(std::string("PITCH UNLOCKED: ") + prof.name,
                   prof.subtitle,
                   3.5f, ToastKind::Unlock);
        unlock_achievement(AchievementId::LockerRoomVIP);
        return true;
    }

    bool buy_or_equip_captain(CaptainType captain) {
        if (is_captain_unlocked(captain)) {
            const bool ok = select_captain(captain);
            if (ok) {
                const auto prof = get_captain_profile(captain);
                push_toast(std::string("CAPTAIN EQUIPPED"), prof.name, 2.0f, ToastKind::Unlock);
            }
            return ok;
        }
        return purchase_captain(captain);
    }

    bool buy_or_equip_pitch(PitchTheme pitch) {
        if (is_pitch_unlocked(pitch)) {
            const bool ok = select_pitch(pitch);
            if (ok) {
                const auto prof = get_pitch_theme_profile(pitch);
                push_toast(std::string("PITCH EQUIPPED"), prof.name, 2.0f, ToastKind::Unlock);
            }
            return ok;
        }
        return purchase_pitch(pitch);
    }

    PitchTheme cycle_unlocked_pitch(int delta) noexcept {
        const int total = static_cast<int>(kPitchThemeCount);
        int cur = static_cast<int>(selected_pitch_);
        for (int step = 0; step < total; ++step) {
            cur = (cur + delta + total * 4) % total;
            const auto candidate = static_cast<PitchTheme>(cur);
            if (is_pitch_unlocked(candidate)) {
                select_pitch(candidate);
                return candidate;
            }
        }
        return selected_pitch_;
    }

    bool unlock_achievement(AchievementId id) {
        const size_t idx = static_cast<size_t>(id);
        if (idx >= unlocked_achievements_.size() || unlocked_achievements_[idx]) {
            return false;
        }
        unlocked_achievements_[idx] = true;
        const auto prof = get_achievement_profile(id);
        coins_ += prof.coin_reward;
        dirty_ = true;
        push_toast(std::string("ACHIEVEMENT: ") + prof.title,
                   std::string(prof.description) + " +" + std::to_string(prof.coin_reward) + " COINS",
                   3.8f, ToastKind::Achievement);
        return true;
    }

    void record_step_events(const StepResult& res, bool active_match = true) {
        if (!active_match) {
            return;
        }
        if (res.scored_by == Team::Left) {
            ++total_goals_;
            coins_ += kGoalCoinReward;
            dirty_ = true;
            unlock_achievement(AchievementId::FirstStrike);
        }
        if (res.mega_strike_fired) {
            unlock_achievement(AchievementId::MegaOverdrive);
        }
        if (res.perfect_skill_shot) {
            unlock_achievement(AchievementId::SweetSpotSniper);
        }
        if (res.player_wall_stun || res.chain_lightning_triggered) {
            unlock_achievement(AchievementId::HighVoltage);
        }
        if (res.powerup_collected != PowerUpType::None &&
            res.powerup_collector_team == Team::Left) {
            unlock_achievement(AchievementId::SupplyDrop);
        }
    }

    void record_match_completed(bool player_won, bool is_boss_round) {
        if (player_won) {
            ++total_wins_;
            uint32_t reward = kRoundWinCoinReward;
            if (is_boss_round) {
                ++championships_;
                reward += kBossBonusCoinReward;
            }
            coins_ += reward;
            dirty_ = true;
            if (is_boss_round) {
                unlock_achievement(AchievementId::IronSlayer);
            }
        } else {
            coins_ += kMatchLossCoinReward;
            dirty_ = true;
        }
    }

    void record_relic_drafted() {
        unlock_achievement(AchievementId::RelicHunter);
    }

    void push_toast(std::string title, std::string subtitle,
                    float duration = 3.5f, ToastKind kind = ToastKind::Achievement) {
        if (toast_count_ >= kMaxToasts) {
            // Drop oldest queued toast to keep the queue bounded.
            for (size_t i = 1; i < kMaxToasts; ++i) {
                toasts_[i - 1] = std::move(toasts_[i]);
            }
            toast_count_ = kMaxToasts - 1;
        }
        toasts_[toast_count_] = ToastNotification{
            std::move(title),
            std::move(subtitle),
            duration,
            duration,
            kind,
            true
        };
        ++toast_count_;
    }

    void update_toasts(float dt) noexcept {
        if (dt <= 0.0f || toast_count_ == 0) {
            return;
        }
        toasts_[0].timer -= dt;
        while (toast_count_ > 0 && toasts_[0].timer <= 0.0f) {
            for (size_t i = 1; i < toast_count_; ++i) {
                toasts_[i - 1] = std::move(toasts_[i]);
            }
            --toast_count_;
            toasts_[toast_count_] = ToastNotification{};
        }
    }

    const ToastNotification* active_toast() const noexcept {
        return (toast_count_ > 0 && toasts_[0].active) ? &toasts_[0] : nullptr;
    }

    size_t toast_count() const noexcept { return toast_count_; }

    void clear_toasts() noexcept {
        toasts_ = {};
        toast_count_ = 0;
    }

    bool is_dirty() const noexcept { return dirty_; }
    bool consume_dirty() noexcept {
        const bool was_dirty = dirty_;
        dirty_ = false;
        return was_dirty;
    }

    std::string serialize() const {
        std::ostringstream out;
        out << "{\n";
        out << "  \"version\": " << kSaveVersion << ",\n";
        out << "  \"coins\": " << coins_ << ",\n";
        out << "  \"total_goals\": " << total_goals_ << ",\n";
        out << "  \"total_wins\": " << total_wins_ << ",\n";
        out << "  \"championships\": " << championships_ << ",\n";
        out << "  \"selected_captain\": " << static_cast<unsigned>(selected_captain_) << ",\n";
        out << "  \"selected_pitch\": " << static_cast<unsigned>(selected_pitch_) << ",\n";

        out << "  \"unlocked_captains\": [";
        bool first = true;
        for (size_t i = 0; i < kCaptainCount; ++i) {
            if (unlocked_captains_[i]) {
                if (!first) {
                    out << ", ";
                }
                out << i;
                first = false;
            }
        }
        out << "],\n";

        out << "  \"unlocked_pitches\": [";
        first = true;
        for (size_t i = 0; i < kPitchThemeCount; ++i) {
            if (unlocked_pitches_[i]) {
                if (!first) {
                    out << ", ";
                }
                out << i;
                first = false;
            }
        }
        out << "],\n";

        out << "  \"unlocked_achievements\": [";
        first = true;
        for (size_t i = 0; i < kAchievementCount; ++i) {
            if (unlocked_achievements_[i]) {
                if (!first) {
                    out << ", ";
                }
                const auto prof = get_achievement_profile(static_cast<AchievementId>(i));
                out << "\"" << prof.key << "\"";
                first = false;
            }
        }
        out << "]\n";
        out << "}\n";
        return out.str();
    }

    bool deserialize(std::string_view data) noexcept {
        reset_defaults();
        const std::string_view trimmed = trim_all_ws(data);
        if (trimmed.empty()) {
            return false;
        }
        const bool parsed_any = (trimmed.front() == '{')
            ? deserialize_json(trimmed)
            : deserialize_legacy_cfg(data);

        ensure_starter_unlocks();
        if (!is_captain_unlocked(selected_captain_)) {
            selected_captain_ = CaptainType::Striker;
        }
        if (!is_pitch_unlocked(selected_pitch_)) {
            selected_pitch_ = PitchTheme::NeonCage;
        }
        dirty_ = false;
        return parsed_any;
    }

    bool load_from_file(const std::string& path) {
        if (path.empty()) {
            return false;
        }
        std::ifstream in(path, std::ios::in | std::ios::binary);
        if (!in.is_open()) {
            return false;
        }
        std::ostringstream ss;
        ss << in.rdbuf();
        return deserialize(ss.str());
    }

    bool save_to_file(const std::string& path) const {
        if (path.empty()) {
            return false;
        }
        std::ofstream out(path, std::ios::out | std::ios::binary | std::ios::trunc);
        if (!out.is_open()) {
            return false;
        }
        const std::string data = serialize();
        out.write(data.data(), static_cast<std::streamsize>(data.size()));
        out.flush();
        return out.good();
    }

private:
    void ensure_starter_unlocks() noexcept {
        for (size_t i = 0; i < kCaptainCount; ++i) {
            if (get_captain_unlock_cost(static_cast<CaptainType>(i)) == 0) {
                unlocked_captains_[i] = true;
            }
        }
        for (size_t i = 0; i < kPitchThemeCount; ++i) {
            if (get_pitch_theme_profile(static_cast<PitchTheme>(i)).cost == 0) {
                unlocked_pitches_[i] = true;
            }
        }
    }

    template <size_t N>
    static uint32_t pack_mask(const std::array<bool, N>& flags) noexcept {
        uint32_t mask = 0;
        for (size_t i = 0; i < N && i < 32; ++i) {
            if (flags[i]) {
                mask |= (1u << i);
            }
        }
        return mask;
    }

    template <size_t N>
    static void unpack_mask(uint32_t mask, std::array<bool, N>& flags) noexcept {
        for (size_t i = 0; i < N && i < 32; ++i) {
            flags[i] = ((mask & (1u << i)) != 0u);
        }
    }

    static bool is_ws(char c) noexcept {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }

    static std::string_view trim_ws(std::string_view sv) noexcept {
        while (!sv.empty() && (sv.front() == ' ' || sv.front() == '\t')) {
            sv.remove_prefix(1);
        }
        while (!sv.empty() && (sv.back() == ' ' || sv.back() == '\t')) {
            sv.remove_suffix(1);
        }
        return sv;
    }

    static std::string_view trim_all_ws(std::string_view sv) noexcept {
        while (!sv.empty() && is_ws(sv.front())) {
            sv.remove_prefix(1);
        }
        while (!sv.empty() && is_ws(sv.back())) {
            sv.remove_suffix(1);
        }
        return sv;
    }

    static void skip_ws(std::string_view data, size_t& pos) noexcept {
        while (pos < data.size() && is_ws(data[pos])) {
            ++pos;
        }
    }

    static bool parse_json_string(std::string_view data, size_t& pos, std::string_view& out) noexcept {
        skip_ws(data, pos);
        if (pos >= data.size() || data[pos] != '"') {
            return false;
        }
        ++pos;
        const size_t start = pos;
        while (pos < data.size()) {
            const char c = data[pos];
            if (c == '\\') {
                pos += 2;
                continue;
            }
            if (c == '"') {
                out = data.substr(start, pos - start);
                ++pos;
                return true;
            }
            ++pos;
        }
        return false;
    }

    static bool parse_json_u32(std::string_view data, size_t& pos, uint32_t& out) noexcept {
        skip_ws(data, pos);
        const size_t start = pos;
        while (pos < data.size() && data[pos] >= '0' && data[pos] <= '9') {
            ++pos;
        }
        if (pos == start) {
            return false;
        }
        return parse_u32(data.substr(start, pos - start), out);
    }

    static bool skip_json_value(std::string_view data, size_t& pos) noexcept {
        skip_ws(data, pos);
        if (pos >= data.size()) {
            return false;
        }
        const char c = data[pos];
        if (c == '"') {
            std::string_view dummy;
            return parse_json_string(data, pos, dummy);
        }
        if (c == '{' || c == '[') {
            const char open = c;
            const char close = (c == '{') ? '}' : ']';
            int depth = 0;
            while (pos < data.size()) {
                if (data[pos] == '"') {
                    std::string_view dummy;
                    if (!parse_json_string(data, pos, dummy)) {
                        return false;
                    }
                    continue;
                }
                if (data[pos] == open) {
                    ++depth;
                } else if (data[pos] == close) {
                    --depth;
                    ++pos;
                    if (depth == 0) {
                        return true;
                    }
                    continue;
                }
                ++pos;
            }
            return false;
        }
        const size_t start = pos;
        while (pos < data.size() && data[pos] != ',' && data[pos] != '}' &&
               data[pos] != ']' && !is_ws(data[pos])) {
            ++pos;
        }
        return pos > start;
    }

    template <size_t N>
    static bool parse_json_index_array(std::string_view data, size_t& pos, std::array<bool, N>& flags) noexcept {
        skip_ws(data, pos);
        if (pos < data.size() && data[pos] >= '0' && data[pos] <= '9') {
            uint32_t mask = 0;
            if (!parse_json_u32(data, pos, mask)) {
                return false;
            }
            unpack_mask(mask, flags);
            return true;
        }
        if (pos >= data.size() || data[pos] != '[') {
            return false;
        }
        ++pos;
        flags.fill(false);
        skip_ws(data, pos);
        if (pos < data.size() && data[pos] == ']') {
            ++pos;
            return true;
        }
        while (pos < data.size()) {
            uint32_t idx = 0;
            if (!parse_json_u32(data, pos, idx)) {
                return false;
            }
            if (idx < N) {
                flags[idx] = true;
            }
            skip_ws(data, pos);
            if (pos < data.size() && data[pos] == ',') {
                ++pos;
                continue;
            }
            if (pos < data.size() && data[pos] == ']') {
                ++pos;
                return true;
            }
            return false;
        }
        return false;
    }

    bool parse_json_achievements(std::string_view data, size_t& pos) noexcept {
        skip_ws(data, pos);
        if (pos < data.size() && data[pos] >= '0' && data[pos] <= '9') {
            uint32_t mask = 0;
            if (!parse_json_u32(data, pos, mask)) {
                return false;
            }
            unpack_mask(mask, unlocked_achievements_);
            return true;
        }
        if (pos >= data.size() || data[pos] != '[') {
            return false;
        }
        ++pos;
        unlocked_achievements_.fill(false);
        skip_ws(data, pos);
        if (pos < data.size() && data[pos] == ']') {
            ++pos;
            return true;
        }
        while (pos < data.size()) {
            skip_ws(data, pos);
            if (pos < data.size() && data[pos] == '"') {
                std::string_view key_sv;
                if (!parse_json_string(data, pos, key_sv)) {
                    return false;
                }
                for (size_t i = 0; i < kAchievementCount; ++i) {
                    const auto prof = get_achievement_profile(static_cast<AchievementId>(i));
                    if (key_sv == prof.key) {
                        unlocked_achievements_[i] = true;
                        break;
                    }
                }
            } else {
                uint32_t idx = 0;
                if (!parse_json_u32(data, pos, idx)) {
                    return false;
                }
                if (idx < kAchievementCount) {
                    unlocked_achievements_[idx] = true;
                }
            }
            skip_ws(data, pos);
            if (pos < data.size() && data[pos] == ',') {
                ++pos;
                continue;
            }
            if (pos < data.size() && data[pos] == ']') {
                ++pos;
                return true;
            }
            return false;
        }
        return false;
    }

    bool deserialize_json(std::string_view data) noexcept {
        size_t pos = 0;
        skip_ws(data, pos);
        if (pos >= data.size() || data[pos] != '{') {
            return false;
        }
        ++pos;
        skip_ws(data, pos);
        if (pos < data.size() && data[pos] == '}') {
            return false;
        }

        bool parsed_any = false;
        while (pos < data.size()) {
            std::string_view key;
            if (!parse_json_string(data, pos, key)) {
                reset_defaults();
                return false;
            }
            skip_ws(data, pos);
            if (pos >= data.size() || data[pos] != ':') {
                reset_defaults();
                return false;
            }
            ++pos;
            skip_ws(data, pos);

            if (key == "version") {
                uint32_t v = 0;
                if (!parse_json_u32(data, pos, v)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else if (key == "coins") {
                if (!parse_json_u32(data, pos, coins_)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else if (key == "total_goals") {
                if (!parse_json_u32(data, pos, total_goals_)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else if (key == "total_wins") {
                if (!parse_json_u32(data, pos, total_wins_)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else if (key == "championships") {
                if (!parse_json_u32(data, pos, championships_)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else if (key == "selected_captain") {
                uint32_t num = 0;
                if (!parse_json_u32(data, pos, num)) {
                    reset_defaults();
                    return false;
                }
                if (num < kCaptainCount) {
                    selected_captain_ = static_cast<CaptainType>(num);
                }
                parsed_any = true;
            } else if (key == "selected_pitch") {
                uint32_t num = 0;
                if (!parse_json_u32(data, pos, num)) {
                    reset_defaults();
                    return false;
                }
                if (num < kPitchThemeCount) {
                    selected_pitch_ = static_cast<PitchTheme>(num);
                }
                parsed_any = true;
            } else if (key == "unlocked_captains") {
                if (!parse_json_index_array(data, pos, unlocked_captains_)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else if (key == "unlocked_pitches") {
                if (!parse_json_index_array(data, pos, unlocked_pitches_)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else if (key == "unlocked_achievements") {
                if (!parse_json_achievements(data, pos)) {
                    reset_defaults();
                    return false;
                }
                parsed_any = true;
            } else {
                if (!skip_json_value(data, pos)) {
                    reset_defaults();
                    return false;
                }
            }

            skip_ws(data, pos);
            if (pos < data.size() && data[pos] == ',') {
                ++pos;
                continue;
            }
            if (pos < data.size() && data[pos] == '}') {
                ++pos;
                return parsed_any;
            }
            reset_defaults();
            return false;
        }
        reset_defaults();
        return false;
    }

    bool deserialize_legacy_cfg(std::string_view data) noexcept {
        bool parsed_any = false;
        size_t pos = 0;
        while (pos < data.size()) {
            const size_t nl = data.find('\n', pos);
            std::string_view line = (nl == std::string_view::npos)
                ? data.substr(pos)
                : data.substr(pos, nl - pos);
            pos = (nl == std::string_view::npos) ? data.size() : nl + 1;

            if (!line.empty() && line.back() == '\r') {
                line.remove_suffix(1);
            }
            const size_t eq = line.find('=');
            if (eq == std::string_view::npos) {
                continue;
            }
            const std::string_view key = trim_ws(line.substr(0, eq));
            const std::string_view val = trim_ws(line.substr(eq + 1));

            uint32_t num = 0;
            if (!parse_u32(val, num)) {
                continue;
            }

            if (key == "coins") {
                coins_ = num;
                parsed_any = true;
            } else if (key == "total_goals") {
                total_goals_ = num;
                parsed_any = true;
            } else if (key == "total_wins") {
                total_wins_ = num;
                parsed_any = true;
            } else if (key == "championships") {
                championships_ = num;
                parsed_any = true;
            } else if (key == "selected_captain") {
                if (num < kCaptainCount) {
                    selected_captain_ = static_cast<CaptainType>(num);
                }
                parsed_any = true;
            } else if (key == "selected_pitch") {
                if (num < kPitchThemeCount) {
                    selected_pitch_ = static_cast<PitchTheme>(num);
                }
                parsed_any = true;
            } else if (key == "unlocked_captains") {
                unpack_mask(num, unlocked_captains_);
                parsed_any = true;
            } else if (key == "unlocked_pitches") {
                unpack_mask(num, unlocked_pitches_);
                parsed_any = true;
            } else if (key == "unlocked_achievements") {
                unpack_mask(num, unlocked_achievements_);
                parsed_any = true;
            } else if (key == "version") {
                parsed_any = true;
            }
        }
        return parsed_any;
    }

    static bool parse_u32(std::string_view sv, uint32_t& out) noexcept {
        if (sv.empty()) {
            return false;
        }
        const char* begin = sv.data();
        const char* end = sv.data() + sv.size();
        const auto res = std::from_chars(begin, end, out);
        return res.ec == std::errc{} && res.ptr == end;
    }

    uint32_t coins_ = 0;
    uint32_t total_goals_ = 0;
    uint32_t total_wins_ = 0;
    uint32_t championships_ = 0;
    CaptainType selected_captain_ = CaptainType::Striker;
    PitchTheme selected_pitch_ = PitchTheme::NeonCage;
    std::array<bool, kCaptainCount> unlocked_captains_{};
    std::array<bool, kPitchThemeCount> unlocked_pitches_{};
    std::array<bool, kAchievementCount> unlocked_achievements_{};
    std::array<ToastNotification, kMaxToasts> toasts_{};
    size_t toast_count_ = 0;
    bool dirty_ = false;
};

}  // namespace strikers
