#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace strikers {

inline constexpr int kLogicalWidth = 1280;
inline constexpr int kLogicalHeight = 720;
inline constexpr int kTvSafeMarginX = 64;  // 5% horizontal title-safe margin (90% safe zone)
inline constexpr int kTvSafeMarginY = 36;  // 5% vertical title-safe margin (90% safe zone)

struct SafeRect {
    int x{0};
    int y{0};
    int w{0};
    int h{0};
};

[[nodiscard]] constexpr SafeRect tv_safe_bounds(int width = kLogicalWidth,
                                                int height = kLogicalHeight) noexcept {
    const int margin_x = (width * 5) / 100;
    const int margin_y = (height * 5) / 100;
    return SafeRect{
        margin_x,
        margin_y,
        std::max(0, width - 2 * margin_x),
        std::max(0, height - 2 * margin_y),
    };
}

[[nodiscard]] constexpr bool is_within_tv_safe_zone(int x, int y, int w, int h,
                                                    int width = kLogicalWidth,
                                                    int height = kLogicalHeight) noexcept {
    const SafeRect bounds = tv_safe_bounds(width, height);
    return x >= bounds.x && y >= bounds.y &&
           (x + w) <= (bounds.x + bounds.w) &&
           (y + h) <= (bounds.y + bounds.h);
}

[[nodiscard]] constexpr SafeRect clamp_to_tv_safe_zone(int x, int y, int w, int h,
                                                       int width = kLogicalWidth,
                                                       int height = kLogicalHeight) noexcept {
    const SafeRect bounds = tv_safe_bounds(width, height);
    const int clamped_w = std::min(std::max(0, w), bounds.w);
    const int clamped_h = std::min(std::max(0, h), bounds.h);
    const int max_x = bounds.x + bounds.w - clamped_w;
    const int max_y = bounds.y + bounds.h - clamped_h;
    return SafeRect{
        std::clamp(x, bounds.x, max_x),
        std::clamp(y, bounds.y, max_y),
        clamped_w,
        clamped_h,
    };
}

class ControllerDisconnectGuard {
public:
    void on_controller_connected() noexcept {
        controller_ever_connected_ = true;
        has_active_controller_ = true;
        disconnect_prompt_active_ = false;
    }

    void on_controller_disconnected() noexcept {
        has_active_controller_ = false;
        if (controller_ever_connected_) {
            disconnect_prompt_active_ = true;
        }
    }

    void dismiss_prompt_with_keyboard() noexcept {
        disconnect_prompt_active_ = false;
    }

    [[nodiscard]] bool is_prompt_active() const noexcept { return disconnect_prompt_active_; }
    [[nodiscard]] bool has_active_controller() const noexcept { return has_active_controller_; }
    [[nodiscard]] bool controller_ever_connected() const noexcept { return controller_ever_connected_; }

private:
    bool controller_ever_connected_{false};
    bool has_active_controller_{false};
    bool disconnect_prompt_active_{false};
};

class SuspendResumeGuard {
public:
    void on_will_enter_background() noexcept {
        suspended_ = true;
        save_requested_ = true;
    }

    void on_did_enter_foreground() noexcept {
        suspended_ = false;
    }

    void on_terminating() noexcept {
        save_requested_ = true;
    }

    [[nodiscard]] bool is_suspended() const noexcept { return suspended_; }

    [[nodiscard]] bool consume_save_requested() noexcept {
        const bool was_requested = save_requested_;
        save_requested_ = false;
        return was_requested;
    }

private:
    bool suspended_{false};
    bool save_requested_{false};
};

struct XboxCertRuntime {
    ControllerDisconnectGuard controller{};
    SuspendResumeGuard lifecycle{};

    [[nodiscard]] bool should_pause_simulation() const noexcept {
        return controller.is_prompt_active() || lifecycle.is_suspended();
    }
};

enum class CertGateStatus : uint8_t {
    Pending = 0,
    InProgress = 1,
    Verified = 2,
};

struct CertGateItem {
    const char* id;
    const char* title;
    CertGateStatus status;
};

[[nodiscard]] constexpr std::array<CertGateItem, 6> default_xbox_cert_checklist() noexcept {
    return {{
        {"CI-UWP", "CI UWP Build (strikers-roguelite-xbox-uwp)", CertGateStatus::Verified},
        {"XR-CONTROLLER", "Controller Disconnect Prompt", CertGateStatus::Verified},
        {"XR-SUSPEND", "Suspend/Resume State Saving", CertGateStatus::Verified},
        {"XR-SAFEZONE", "10-Foot TV 90% Safe Zones", CertGateStatus::Verified},
        {"DEV-MODE", "Xbox One Dev Mode Sideloading", CertGateStatus::Pending},
        {"STORE-ID", "Partner Center / ID@Xbox & IARC", CertGateStatus::Pending},
    }};
}

template <size_t N>
[[nodiscard]] constexpr size_t count_verified_cert_gates(
    const std::array<CertGateItem, N>& items) noexcept {
    size_t count = 0;
    for (const auto& item : items) {
        if (item.status == CertGateStatus::Verified) {
            ++count;
        }
    }
    return count;
}

}  // namespace strikers
