#pragma once

#include "cage_pitch.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace strikers {

struct RelicProfile {
    RelicType type = RelicType::BumperWalls;
    const char* name = "Bumper Walls";
    const char* effect_summary = "Walls ricochet the ball faster.";
};

constexpr RelicProfile get_relic_profile(RelicType type) noexcept {
    switch (type) {
        case RelicType::BumperWalls:
            return {RelicType::BumperWalls, "Bumper Walls", "Cage walls bounce the ball +30% harder."};
        case RelicType::MagneticBall:
            return {RelicType::MagneticBall, "Magnetic Ball", "Loose ball curves gently toward your active player."};
        case RelicType::GiantGoalposts:
            return {RelicType::GiantGoalposts, "Giant Goalposts", "Widens the opponent goal mouth by 72px."};
        case RelicType::TeleportPass:
            return {RelicType::TeleportPass, "Teleport Pass", "Passes warp directly to your open teammate."};
        case RelicType::ChainLightningTackles:
            return {RelicType::ChainLightningTackles, "Chain Lightning Tackles", "Slide tackles arc stun to nearby foes."};
    }
    return {};
}

struct OpponentSquad {
    size_t round_index = 0;
    const char* round_label = "Round 1: Opening Clash";
    const char* squad_name = "Neon Wolves";
    CaptainType captain = CaptainType::Speedster;
    float ai_speed_scale = 0.85f;
    int goals_to_win = 2;
    bool is_boss = false;
};

struct MatchScoreRecord {
    int left_score = 0;
    int right_score = 0;
    bool completed = false;
    bool player_won = false;
};

enum class TournamentPhase : uint8_t {
    CaptainDraft = 0,
    InMatch = 1,
    RelicDraft = 2,
    Champion = 3,
    Eliminated = 4
};

class TournamentRun {
public:
    static constexpr size_t kTotalRounds = 4;
    static constexpr size_t kDraftOfferCount = 3;

    TournamentRun() noexcept {
        start_new_run(CaptainType::Striker, 1);
    }

    void start_new_run(CaptainType player_captain, uint32_t seed = 1) noexcept {
        player_captain_ = player_captain;
        seed_ = (seed == 0) ? 1u : seed;
        current_round_ = 0;
        phase_ = TournamentPhase::InMatch;
        owned_relics_.fill(false);
        round_records_ = {};
        relic_offer_ = {
            RelicType::BumperWalls,
            RelicType::MagneticBall,
            RelicType::GiantGoalposts
        };
    }

    TournamentPhase phase() const noexcept { return phase_; }
    CaptainType player_captain() const noexcept { return player_captain_; }
    size_t current_round() const noexcept { return current_round_; }
    size_t rounds_cleared() const noexcept {
        size_t count = 0;
        for (const auto& rec : round_records_) {
            if (rec.completed && rec.player_won) {
                ++count;
            }
        }
        return count;
    }

    static constexpr std::array<OpponentSquad, kTotalRounds> default_bracket() noexcept {
        return {{
            {0, "Round 1: Opening Clash", "Neon Wolves", CaptainType::Speedster, 0.82f, 2, false},
            {1, "Round 2: Quarterfinal", "Volt Vipers", CaptainType::Playmaker, 0.92f, 2, false},
            {2, "Round 3: Semifinal", "Apex Titans", CaptainType::Enforcer, 1.02f, 2, false},
            {3, "Round 4: Boss Final", "Iron Strikers", CaptainType::Enforcer, 1.18f, 3, true},
        }};
    }

    const OpponentSquad& current_opponent() const noexcept {
        static constexpr auto kBracket = default_bracket();
        const size_t idx = (current_round_ < kTotalRounds) ? current_round_ : (kTotalRounds - 1);
        return kBracket[idx];
    }

    const MatchScoreRecord& round_record(size_t round_idx) const noexcept {
        return round_records_[round_idx < kTotalRounds ? round_idx : (kTotalRounds - 1)];
    }

    const std::array<RelicType, kDraftOfferCount>& relic_offer() const noexcept {
        return relic_offer_;
    }

    bool has_relic(RelicType relic) const noexcept {
        const size_t idx = static_cast<size_t>(relic);
        return (idx < owned_relics_.size()) ? owned_relics_[idx] : false;
    }

    size_t owned_relic_count() const noexcept {
        size_t count = 0;
        for (bool owned : owned_relics_) {
            if (owned) {
                ++count;
            }
        }
        return count;
    }

    bool record_match_result(int left_score, int right_score) noexcept {
        if (phase_ != TournamentPhase::InMatch || current_round_ >= kTotalRounds) {
            return false;
        }
        const bool won = (left_score > right_score);
        round_records_[current_round_] = {left_score, right_score, true, won};
        if (!won) {
            phase_ = TournamentPhase::Eliminated;
            return false;
        }

        if (current_round_ + 1 >= kTotalRounds) {
            phase_ = TournamentPhase::Champion;
            return true;
        }

        generate_relic_offer();
        phase_ = TournamentPhase::RelicDraft;
        return true;
    }

    bool pick_relic(size_t choice_index) noexcept {
        if (phase_ != TournamentPhase::RelicDraft || choice_index >= kDraftOfferCount) {
            return false;
        }
        const size_t relic_idx = static_cast<size_t>(relic_offer_[choice_index]);
        if (relic_idx < owned_relics_.size()) {
            owned_relics_[relic_idx] = true;
        }
        ++current_round_;
        phase_ = TournamentPhase::InMatch;
        return true;
    }

    void configure_match(CagePitchSimulation& sim, bool enable_ai_outfielders = true) const noexcept {
        const OpponentSquad& opp = current_opponent();
        sim.select_left_captain(player_captain_);
        sim.select_right_captain(opp.captain);
        sim.clear_relics();
        for (size_t i = 0; i < owned_relics_.size(); ++i) {
            if (owned_relics_[i]) {
                sim.add_relic(static_cast<RelicType>(i));
            }
        }
        sim.set_ai_outfielders_enabled(enable_ai_outfielders, opp.ai_speed_scale);
        sim.reset_match();
    }

private:
    void generate_relic_offer() noexcept {
        std::array<RelicType, kRelicCount> pool{};
        size_t pool_size = 0;
        for (size_t i = 0; i < kRelicCount; ++i) {
            if (!owned_relics_[i]) {
                pool[pool_size++] = static_cast<RelicType>(i);
            }
        }

        // Deterministic xorshift32 shuffle over unowned relics
        uint32_t state = seed_ ^ static_cast<uint32_t>((current_round_ + 1) * 0x9E3779B9u);
        if (state == 0) {
            state = 0xA5A5A5A5u;
        }
        for (size_t i = pool_size; i > 1; --i) {
            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;
            const size_t j = static_cast<size_t>(state % i);
            const RelicType tmp = pool[i - 1];
            pool[i - 1] = pool[j];
            pool[j] = tmp;
        }

        for (size_t k = 0; k < kDraftOfferCount; ++k) {
            relic_offer_[k] = (k < pool_size) ? pool[k] : static_cast<RelicType>(k % kRelicCount);
        }
    }

    CaptainType player_captain_ = CaptainType::Striker;
    uint32_t seed_ = 1;
    size_t current_round_ = 0;
    TournamentPhase phase_ = TournamentPhase::InMatch;
    std::array<bool, kRelicCount> owned_relics_{};
    std::array<MatchScoreRecord, kTotalRounds> round_records_{};
    std::array<RelicType, kDraftOfferCount> relic_offer_{};
};

}  // namespace strikers
