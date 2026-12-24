#if __has_include(<SDL2/SDL.h>)
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#if defined(WINAPI_FAMILY) && (WINAPI_FAMILY == WINAPI_FAMILY_APP)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
int SDL_main(int argc, char* argv[]);
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    return SDL_WinRTRunApp(SDL_main, nullptr);
}
#endif

#include "cage_pitch.hpp"
#include "meta_progression.hpp"
#include "tournament.hpp"
#include "xbox_cert.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>

namespace {

std::array<uint8_t, 7> glyph_rows(char ch) noexcept {
    const unsigned char uc = static_cast<unsigned char>(ch);
    const char c = static_cast<char>(std::toupper(uc));
    switch (c) {
        case 'A': return {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
        case 'B': return {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
        case 'C': return {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
        case 'D': return {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
        case 'E': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
        case 'F': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
        case 'G': return {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F};
        case 'H': return {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
        case 'I': return {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
        case 'J': return {0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C};
        case 'K': return {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11};
        case 'L': return {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
        case 'M': return {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
        case 'N': return {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
        case 'O': return {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
        case 'P': return {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
        case 'Q': return {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D};
        case 'R': return {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
        case 'S': return {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
        case 'T': return {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
        case 'U': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
        case 'V': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
        case 'W': return {0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11};
        case 'X': return {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
        case 'Y': return {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04};
        case 'Z': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
        case '0': return {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
        case '1': return {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
        case '2': return {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
        case '3': return {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
        case '4': return {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
        case '5': return {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E};
        case '6': return {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E};
        case '7': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
        case '8': return {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
        case '9': return {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E};
        case ':': return {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00};
        case '-': return {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
        case '+': return {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00};
        case '/': return {0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10};
        case '!': return {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04};
        case '.': return {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
        case '(': return {0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02};
        case ')': return {0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08};
        case '|': return {0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
        default:  return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    }
}

void draw_text(SDL_Renderer* renderer, int x, int y, int scale, std::string_view text,
               Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255) noexcept {
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    int cursor_x = x;
    for (char ch : text) {
        const auto rows = glyph_rows(ch);
        for (int row = 0; row < 7; ++row) {
            const uint8_t bits = rows[static_cast<size_t>(row)];
            for (int col = 0; col < 5; ++col) {
                if ((bits & (1u << (4 - col))) != 0u) {
                    SDL_Rect px{cursor_x + col * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(renderer, &px);
                }
            }
        }
        cursor_x += 6 * scale;
    }
}

int measure_text_width(std::string_view text, int scale) noexcept {
    if (text.empty()) {
        return 0;
    }
    return static_cast<int>(text.size()) * 6 * scale - scale;
}

void draw_text_centered(SDL_Renderer* renderer, int cx, int y, int scale, std::string_view text,
                        Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255) noexcept {
    const int w = measure_text_width(text, scale);
    draw_text(renderer, cx - w / 2, y, scale, text, r, g, b, a);
}

SDL_Rect to_sdl_rect(const strikers::RectF& r) noexcept {
    return SDL_Rect{
        static_cast<int>(std::lround(r.x)),
        static_cast<int>(std::lround(r.y)),
        static_cast<int>(std::lround(r.w)),
        static_cast<int>(std::lround(r.h))
    };
}

void draw_filled_circle(SDL_Renderer* renderer, float cx, float cy, float radius) noexcept {
    const int icx = static_cast<int>(std::lround(cx));
    const int icy = static_cast<int>(std::lround(cy));
    const int r = static_cast<int>(std::lround(radius));
    for (int dy = -r; dy <= r; ++dy) {
        const int dx = static_cast<int>(std::sqrt(static_cast<float>(r * r - dy * dy)));
        SDL_RenderDrawLine(renderer, icx - dx, icy + dy, icx + dx, icy + dy);
    }
}

void draw_circle_outline(SDL_Renderer* renderer, float cx, float cy, float radius, int segments = 24) noexcept {
    constexpr float kTwoPi = 6.28318530718f;
    for (int i = 0; i < segments; ++i) {
        const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(segments);
        const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(segments);
        const int x0 = static_cast<int>(std::lround(cx + std::cos(a0) * radius));
        const int y0 = static_cast<int>(std::lround(cy + std::sin(a0) * radius));
        const int x1 = static_cast<int>(std::lround(cx + std::cos(a1) * radius));
        const int y1 = static_cast<int>(std::lround(cy + std::sin(a1) * radius));
        SDL_RenderDrawLine(renderer, x0, y0, x1, y1);
    }
}

void draw_pitch_markings(SDL_Renderer* renderer, const strikers::PitchConfig& cfg,
                         const strikers::PitchThemeProfile& theme) noexcept {
    const SDL_Rect pitch = to_sdl_rect(cfg.pitch_rect());
    SDL_SetRenderDrawColor(renderer, theme.turf_primary.r, theme.turf_primary.g,
                           theme.turf_primary.b, theme.turf_primary.a);
    SDL_RenderFillRect(renderer, &pitch);

    // Alternating mowed turf stripes
    const int stripe_count = 10;
    const int stripe_w = pitch.w / stripe_count;
    SDL_SetRenderDrawColor(renderer, theme.turf_stripe.r, theme.turf_stripe.g,
                           theme.turf_stripe.b, theme.turf_stripe.a);
    for (int i = 0; i < stripe_count; i += 2) {
        SDL_Rect stripe{pitch.x + i * stripe_w, pitch.y, stripe_w, pitch.h};
        SDL_RenderFillRect(renderer, &stripe);
    }

    // Halfway line and center circle
    SDL_SetRenderDrawColor(renderer, theme.markings.r, theme.markings.g,
                           theme.markings.b, theme.markings.a);
    const int cx = static_cast<int>(std::lround(cfg.center_x()));
    const int cy = static_cast<int>(std::lround(cfg.center_y()));
    SDL_RenderDrawLine(renderer, cx, pitch.y, cx, pitch.y + pitch.h);
    draw_circle_outline(renderer, cfg.center_x(), cfg.center_y(), 72.0f, 32);
    draw_filled_circle(renderer, static_cast<float>(cx), static_cast<float>(cy), 4.0f);

    // Goalie crease boxes
    const int crease_w = 88;
    const int crease_h = static_cast<int>(std::lround(cfg.goal_bottom - cfg.goal_top)) + 40;
    const int crease_y = cy - crease_h / 2;
    SDL_Rect left_crease{pitch.x, crease_y, crease_w, crease_h};
    SDL_Rect right_crease{pitch.x + pitch.w - crease_w, crease_y, crease_w, crease_h};
    SDL_RenderDrawRect(renderer, &left_crease);
    SDL_RenderDrawRect(renderer, &right_crease);
}

void draw_goal_boxes(SDL_Renderer* renderer, const strikers::CagePitchSimulation& sim) noexcept {
    const auto& cfg = sim.config();
    const SDL_Rect left_box = to_sdl_rect(cfg.left_goal_box());
    const SDL_Rect right_box = to_sdl_rect(sim.right_goal_box_effective());

    auto render_box = [&](const SDL_Rect& box, Uint8 r, Uint8 g, Uint8 b) {
        SDL_SetRenderDrawColor(renderer, 15, 23, 42, 230);
        SDL_RenderFillRect(renderer, &box);

        // Net mesh lines
        SDL_SetRenderDrawColor(renderer, r, g, b, 110);
        for (int x = box.x + 10; x < box.x + box.w; x += 10) {
            SDL_RenderDrawLine(renderer, x, box.y, x, box.y + box.h);
        }
        for (int y = box.y + 12; y < box.y + box.h; y += 12) {
            SDL_RenderDrawLine(renderer, box.x, y, box.x + box.w, y);
        }

        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderDrawRect(renderer, &box);
    };

    render_box(left_box, 56, 189, 248);
    render_box(right_box, 244, 63, 94);

    // Goalposts
    for (const auto& post : sim.effective_goalposts()) {
        SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
        draw_filled_circle(renderer, post.x, post.y, cfg.post_radius);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        draw_circle_outline(renderer, post.x, post.y, cfg.post_radius, 16);
    }
}

void draw_electric_segment(SDL_Renderer* renderer, float x0, float y0, float x1, float y1,
                           int segments, float jitter, uint32_t seed) noexcept {
    float prev_x = x0;
    float prev_y = y0;
    const float dx = x1 - x0;
    const float dy = y1 - y0;
    const float len = std::hypot(dx, dy);
    const float nx = (len > 1e-4f) ? (-dy / len) : 0.0f;
    const float ny = (len > 1e-4f) ? (dx / len) : 0.0f;

    for (int i = 1; i <= segments; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(segments);
        float px = x0 + dx * t;
        float py = y0 + dy * t;
        if (i < segments) {
            const float wave = std::sin(static_cast<float>(i) * 2.7f + static_cast<float>(seed) * 0.025f);
            px += nx * wave * jitter;
            py += ny * wave * jitter;
        }
        SDL_RenderDrawLine(renderer,
                           static_cast<int>(std::lround(prev_x)),
                           static_cast<int>(std::lround(prev_y)),
                           static_cast<int>(std::lround(px)),
                           static_cast<int>(std::lround(py)));
        prev_x = px;
        prev_y = py;
    }
}

void draw_electric_fence(SDL_Renderer* renderer, const strikers::CagePitchSimulation& sim,
                         const strikers::PitchThemeProfile& theme, uint32_t ticks_ms) noexcept {
    const auto& cfg = sim.config();

    // Base electrified perimeter rails
    SDL_SetRenderDrawColor(renderer, theme.fence_primary.r, theme.fence_primary.g,
                           theme.fence_primary.b, theme.fence_primary.a);
    SDL_RenderDrawLine(renderer, static_cast<int>(cfg.left), static_cast<int>(cfg.top),
                       static_cast<int>(cfg.right), static_cast<int>(cfg.top));
    SDL_RenderDrawLine(renderer, static_cast<int>(cfg.left), static_cast<int>(cfg.bottom),
                       static_cast<int>(cfg.right), static_cast<int>(cfg.bottom));

    // Left & right walls outside goal mouths
    SDL_RenderDrawLine(renderer, static_cast<int>(cfg.left), static_cast<int>(cfg.top),
                       static_cast<int>(cfg.left), static_cast<int>(cfg.goal_top));
    SDL_RenderDrawLine(renderer, static_cast<int>(cfg.left), static_cast<int>(cfg.goal_bottom),
                       static_cast<int>(cfg.left), static_cast<int>(cfg.bottom));
    SDL_RenderDrawLine(renderer, static_cast<int>(cfg.right), static_cast<int>(cfg.top),
                       static_cast<int>(cfg.right), static_cast<int>(cfg.goal_top));
    SDL_RenderDrawLine(renderer, static_cast<int>(cfg.right), static_cast<int>(cfg.goal_bottom),
                       static_cast<int>(cfg.right), static_cast<int>(cfg.bottom));

    // Subtle ambient electric arcs along the cage walls
    SDL_SetRenderDrawColor(renderer, theme.fence_arc.r, theme.fence_arc.g,
                           theme.fence_arc.b, theme.fence_arc.a);
    draw_electric_segment(renderer, cfg.left, cfg.top, cfg.right, cfg.top, 28, 3.0f, ticks_ms);
    draw_electric_segment(renderer, cfg.left, cfg.bottom, cfg.right, cfg.bottom, 28, 3.0f, ticks_ms + 31);
    draw_electric_segment(renderer, cfg.left, cfg.top, cfg.left, cfg.goal_top, 8, 3.0f, ticks_ms + 67);
    draw_electric_segment(renderer, cfg.left, cfg.goal_bottom, cfg.left, cfg.bottom, 8, 3.0f, ticks_ms + 97);
    draw_electric_segment(renderer, cfg.right, cfg.top, cfg.right, cfg.goal_top, 8, 3.0f, ticks_ms + 131);
    draw_electric_segment(renderer, cfg.right, cfg.goal_bottom, cfg.right, cfg.bottom, 8, 3.0f, ticks_ms + 163);

    // Intense glowing fence arcs on wall slams
    for (const auto& spark : sim.wall_sparks()) {
        if (spark.timer <= 0.0f || spark.side == strikers::WallSide::None) {
            continue;
        }
        const float intensity = std::clamp(spark.timer / cfg.wall_spark_duration, 0.0f, 1.0f);
        const float span = 65.0f + 45.0f * intensity;
        float x0 = spark.pos.x;
        float y0 = spark.pos.y;
        float x1 = spark.pos.x;
        float y1 = spark.pos.y;

        if (spark.side == strikers::WallSide::Top || spark.side == strikers::WallSide::Bottom) {
            x0 = std::max(cfg.left, spark.pos.x - span);
            x1 = std::min(cfg.right, spark.pos.x + span);
        } else {
            y0 = std::max(cfg.top, spark.pos.y - span);
            y1 = std::min(cfg.bottom, spark.pos.y + span);
        }

        SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
        draw_circle_outline(renderer, spark.pos.x, spark.pos.y, 18.0f * intensity + 6.0f, 16);
        draw_electric_segment(renderer, x0, y0, x1, y1, 12, 9.0f * intensity + 2.0f, ticks_ms * 3);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        draw_electric_segment(renderer, x0, y0, x1, y1, 10, 5.0f * intensity + 1.0f, ticks_ms * 5 + 19);
    }
}

void draw_players(SDL_Renderer* renderer, const strikers::CagePitchSimulation& sim, uint32_t ticks_ms) noexcept {
    const auto& players = sim.players();
    for (size_t i = 0; i < players.size(); ++i) {
        const auto& p = players[i];
        const bool is_active = (i == sim.active_left_index());

        if (is_active) {
            SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius + 6.0f, 24);
        }

        if (p.is_using_turbo) {
            SDL_SetRenderDrawColor(renderer, 34, 211, 238, 220);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius + 9.0f, 16);
        }

        if (p.has_speed_boost()) {
            SDL_SetRenderDrawColor(renderer, 74, 222, 128, 255);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius + 11.0f, 20);
        }

        if (p.is_tackling()) {
            SDL_SetRenderDrawColor(renderer, 251, 146, 60, 255);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius + 11.0f, 18);
        }

        if (p.is_stunned()) {
            const bool flash = ((ticks_ms / 60) % 2) == 0;
            SDL_SetRenderDrawColor(renderer, flash ? 250 : 125, flash ? 204 : 211, flash ? 21 : 252, 255);
            draw_filled_circle(renderer, p.pos.x, p.pos.y, p.radius);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius + 8.0f, 12);
        } else if (p.is_frozen()) {
            SDL_SetRenderDrawColor(renderer, 165, 243, 252, 255);
            draw_filled_circle(renderer, p.pos.x, p.pos.y, p.radius);
            SDL_SetRenderDrawColor(renderer, 56, 189, 248, 255);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius + 5.0f, 16);
        } else if (p.team == strikers::Team::Left) {
            SDL_SetRenderDrawColor(renderer, p.is_captain ? 14 : 56, p.is_captain ? 165 : 189, 248, 255);
            draw_filled_circle(renderer, p.pos.x, p.pos.y, p.radius);
        } else {
            SDL_SetRenderDrawColor(renderer, p.is_captain ? 225 : 244, p.is_captain ? 29 : 63, p.is_captain ? 72 : 94, 255);
            draw_filled_circle(renderer, p.pos.x, p.pos.y, p.radius);
        }

        if (p.is_captain && !p.is_goalie()) {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 220);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius - 5.0f, 14);
        }

        // Goalie inner badge vs outfielder outline
        if (p.is_goalie()) {
            SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
            draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius - 4.0f, 16);
        }

        // Facing indicator
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        const float fx = p.pos.x + p.facing.x * (p.radius + 4.0f);
        const float fy = p.pos.y + p.facing.y * (p.radius + 4.0f);
        SDL_RenderDrawLine(renderer,
                           static_cast<int>(std::lround(p.pos.x)),
                           static_cast<int>(std::lround(p.pos.y)),
                           static_cast<int>(std::lround(fx)),
                           static_cast<int>(std::lround(fy)));

        // Shot charge & Mega-Strike skill meter above active player
        if (p.shot_charge > 0.01f) {
            const int bar_w = 36;
            const int bar_h = 5;
            const int bx = static_cast<int>(std::lround(p.pos.x)) - bar_w / 2;
            const int by = static_cast<int>(std::lround(p.pos.y - p.radius)) - 14;
            SDL_SetRenderDrawColor(renderer, 15, 23, 42, 230);
            SDL_Rect bg{bx - 1, by - 1, bar_w + 2, bar_h + 2};
            SDL_RenderFillRect(renderer, &bg);
            const bool max_charge = p.shot_charge >= sim.config().charged_shot_threshold;
            SDL_SetRenderDrawColor(renderer, max_charge ? 249 : 250, max_charge ? 115 : 204, max_charge ? 22 : 21, 255);
            SDL_Rect fill{bx, by, static_cast<int>(std::lround(bar_w * std::clamp(p.shot_charge, 0.0f, 1.0f))), bar_h};
            SDL_RenderFillRect(renderer, &fill);

            if (p.mega_charge > 0.01f) {
                const auto& cfg = sim.config();
                const bool in_sweet_spot =
                    (p.mega_charge >= cfg.skill_sweet_spot_min && p.mega_charge <= cfg.skill_sweet_spot_max);
                const bool mega_ready = (p.mega_charge >= cfg.mega_strike_threshold);
                const float pulse = 2.0f * std::sin(static_cast<float>(ticks_ms) * 0.025f);
                if (in_sweet_spot) {
                    SDL_SetRenderDrawColor(renderer, 34, 211, 238, 255);
                } else if (mega_ready) {
                    SDL_SetRenderDrawColor(renderer, 249, 115, 22, 255);
                } else {
                    SDL_SetRenderDrawColor(renderer, 250, 204, 21, 220);
                }
                draw_circle_outline(renderer, p.pos.x, p.pos.y, p.radius + 12.0f + pulse, 20);

                // Mega-Strike skill bar with highlighted sweet spot
                const int mby = by - 8;
                SDL_SetRenderDrawColor(renderer, 15, 23, 42, 230);
                SDL_Rect mbg{bx - 1, mby - 1, bar_w + 2, bar_h + 2};
                SDL_RenderFillRect(renderer, &mbg);

                const int sweet_x0 = bx + static_cast<int>(std::lround(bar_w * cfg.skill_sweet_spot_min));
                const int sweet_x1 = bx + static_cast<int>(std::lround(bar_w * cfg.skill_sweet_spot_max));
                SDL_SetRenderDrawColor(renderer, 34, 211, 238, 160);
                SDL_Rect sweet_zone{sweet_x0, mby, std::max(2, sweet_x1 - sweet_x0), bar_h};
                SDL_RenderFillRect(renderer, &sweet_zone);

                SDL_SetRenderDrawColor(renderer, in_sweet_spot ? 255 : 249, in_sweet_spot ? 255 : 115, in_sweet_spot ? 255 : 22, 255);
                SDL_Rect mfill{bx, mby, static_cast<int>(std::lround(bar_w * std::clamp(p.mega_charge, 0.0f, 1.0f))), bar_h};
                SDL_RenderFillRect(renderer, &mfill);
            }
        }
    }
}

void draw_ball(SDL_Renderer* renderer, const strikers::CagePitchSimulation& sim, uint32_t ticks_ms) noexcept {
    const auto& ball = sim.ball();

    // Render active multi-ball Mega-Strike projectiles
    for (const auto& mb : sim.mega_balls()) {
        if (!mb.active) {
            continue;
        }
        const float speed = strikers::length(mb.vel);
        if (speed > 1e-3f) {
            const strikers::Vec2 tail = mb.pos - mb.vel * (26.0f / speed);
            SDL_SetRenderDrawColor(renderer, 249, 115, 22, 220);
            SDL_RenderDrawLine(renderer,
                               static_cast<int>(std::lround(mb.pos.x)),
                               static_cast<int>(std::lround(mb.pos.y)),
                               static_cast<int>(std::lround(tail.x)),
                               static_cast<int>(std::lround(tail.y)));
        }
        SDL_SetRenderDrawColor(renderer, 249, 115, 22, 255);
        draw_filled_circle(renderer, mb.pos.x, mb.pos.y, mb.radius);
        SDL_SetRenderDrawColor(renderer, 34, 211, 238, 255);
        draw_circle_outline(renderer, mb.pos.x, mb.pos.y, mb.radius + 3.0f, 14);
    }

    // Ground shadow for 2.5D lob depth
    SDL_SetRenderDrawColor(renderer, 8, 28, 18, 180);
    const float shadow_r = std::max(4.0f, ball.radius * (1.0f - std::min(ball.z, 120.0f) * 0.003f));
    draw_filled_circle(renderer, ball.pos.x, ball.pos.y, shadow_r);

    const float draw_y = ball.pos.y - ball.z;
    const float draw_r = ball.radius * (1.0f + std::min(ball.z, 120.0f) * 0.004f);

    if (ball.is_mega_strike) {
        const float speed = strikers::length(ball.vel);
        if (speed > 1e-3f) {
            const strikers::Vec2 tail = ball.pos - ball.vel * (34.0f / speed);
            SDL_SetRenderDrawColor(renderer, 34, 211, 238, 230);
            SDL_RenderDrawLine(renderer,
                               static_cast<int>(std::lround(ball.pos.x)),
                               static_cast<int>(std::lround(draw_y)),
                               static_cast<int>(std::lround(tail.x)),
                               static_cast<int>(std::lround(tail.y - ball.z)));
        }
        const float aura = 4.0f + 2.0f * std::sin(static_cast<float>(ticks_ms) * 0.04f);
        SDL_SetRenderDrawColor(renderer, 249, 115, 22, 255);
        draw_circle_outline(renderer, ball.pos.x, draw_y, draw_r + aura, 18);
    }

    SDL_SetRenderDrawColor(renderer, ball.is_mega_strike ? 255 : 250, ball.is_mega_strike ? 165 : 204, ball.is_mega_strike ? 0 : 21, 255);
    draw_filled_circle(renderer, ball.pos.x, draw_y, draw_r);
    SDL_SetRenderDrawColor(renderer, 15, 23, 42, 255);
    draw_circle_outline(renderer, ball.pos.x, draw_y, draw_r, 16);
}

void draw_powerup_crates(SDL_Renderer* renderer, const strikers::CagePitchSimulation& sim) noexcept {
    for (const auto& crate : sim.crates()) {
        if (!crate.active) {
            continue;
        }
        Uint8 r = 250;
        Uint8 g = 204;
        Uint8 b = 21;
        switch (crate.type) {
            case strikers::PowerUpType::FreezeField:
                r = 103; g = 232; b = 249;
                break;
            case strikers::PowerUpType::SpeedBoots:
                r = 74; g = 222; b = 128;
                break;
            case strikers::PowerUpType::Shockwave:
                r = 250; g = 204; b = 21;
                break;
            case strikers::PowerUpType::GiantBall:
                r = 217; g = 70; b = 239;
                break;
            case strikers::PowerUpType::None:
            default:
                break;
        }
        const int half = static_cast<int>(std::lround(crate.radius));
        const int cx = static_cast<int>(std::lround(crate.pos.x));
        const int cy = static_cast<int>(std::lround(crate.pos.y));
        SDL_Rect box{cx - half, cy - half, half * 2, half * 2};
        SDL_SetRenderDrawColor(renderer, 15, 23, 42, 230);
        SDL_RenderFillRect(renderer, &box);
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderDrawRect(renderer, &box);
        const float pulse = 4.0f + 3.0f * std::sin(crate.pulse_phase);
        draw_circle_outline(renderer, crate.pos.x, crate.pos.y, crate.radius + pulse, 16);
        draw_filled_circle(renderer, crate.pos.x, crate.pos.y, crate.radius * 0.45f);
    }

    if (sim.shockwave_fx_timer() > 0.0f) {
        const float t = 1.0f - std::clamp(sim.shockwave_fx_timer() / sim.config().shockwave_fx_duration, 0.0f, 1.0f);
        const float radius = 24.0f + (sim.config().shockwave_radius - 24.0f) * t;
        SDL_SetRenderDrawColor(renderer, 250, 204, 21, 230);
        draw_circle_outline(renderer, sim.shockwave_fx_origin().x, sim.shockwave_fx_origin().y, radius, 32);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 200);
        draw_circle_outline(renderer, sim.shockwave_fx_origin().x, sim.shockwave_fx_origin().y, radius * 0.75f, 24);
    }
}

enum class LockerTab : uint8_t {
    Captains = 0,
    Pitches = 1,
    Achievements = 2
};

void set_captain_emblem_color(SDL_Renderer* renderer, strikers::CaptainType type) noexcept {
    switch (type) {
        case strikers::CaptainType::Striker:
            SDL_SetRenderDrawColor(renderer, 249, 115, 22, 255);
            break;
        case strikers::CaptainType::Enforcer:
            SDL_SetRenderDrawColor(renderer, 244, 63, 94, 255);
            break;
        case strikers::CaptainType::Playmaker:
            SDL_SetRenderDrawColor(renderer, 56, 189, 248, 255);
            break;
        case strikers::CaptainType::Speedster:
            SDL_SetRenderDrawColor(renderer, 74, 222, 128, 255);
            break;
        case strikers::CaptainType::Dynamo:
            SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
            break;
        case strikers::CaptainType::Valkyrie:
            SDL_SetRenderDrawColor(renderer, 192, 132, 252, 255);
            break;
    }
}

void draw_captain_draft_overlay(SDL_Renderer* renderer,
                                const strikers::MetaProgression& meta,
                                strikers::CaptainType selected) noexcept {
    SDL_SetRenderDrawColor(renderer, 10, 15, 30, 232);
    SDL_Rect backdrop{110, 70, 1060, 580};
    SDL_RenderFillRect(renderer, &backdrop);
    SDL_SetRenderDrawColor(renderer, 56, 189, 248, 255);
    SDL_RenderDrawRect(renderer, &backdrop);

    const auto pitch_prof = strikers::get_pitch_theme_profile(meta.selected_pitch());
    draw_text(renderer, 140, 92, 3, "CAPTAIN DRAFT", 248, 250, 252);
    const std::string header_right =
        std::string("COINS: ") + std::to_string(meta.coins()) + "  |  PITCH: " + pitch_prof.name;
    draw_text(renderer, 1140 - measure_text_width(header_right, 2), 96, 2, header_right, 250, 204, 21);

    for (size_t i = 0; i < strikers::kCaptainCount; ++i) {
        const auto cap_type = static_cast<strikers::CaptainType>(i);
        const auto prof = strikers::get_captain_profile(cap_type);
        const bool is_sel = (cap_type == selected);
        const bool unlocked = meta.is_captain_unlocked(cap_type);
        const uint32_t cost = strikers::get_captain_unlock_cost(cap_type);

        const int col = static_cast<int>(i % 3);
        const int row = static_cast<int>(i / 3);
        const int card_x = 140 + col * 340;
        const int card_y = 142 + row * 224;
        const int card_w = 320;
        const int card_h = 204;

        SDL_Rect card{card_x, card_y, card_w, card_h};
        SDL_SetRenderDrawColor(renderer, is_sel ? 30 : 15, is_sel ? 41 : 23, is_sel ? 59 : 42, 255);
        SDL_RenderFillRect(renderer, &card);
        SDL_SetRenderDrawColor(renderer, is_sel ? 250 : 71, is_sel ? 204 : 85, is_sel ? 21 : 105, 255);
        SDL_RenderDrawRect(renderer, &card);

        const float cx = static_cast<float>(card_x + 54);
        const float cy = static_cast<float>(card_y + 62);
        if (unlocked) {
            set_captain_emblem_color(renderer, cap_type);
        } else {
            SDL_SetRenderDrawColor(renderer, 71, 85, 105, 255);
        }
        draw_filled_circle(renderer, cx, cy, 28.0f * prof.radius_mult);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, unlocked ? 255 : 120);
        draw_circle_outline(renderer, cx, cy, 28.0f * prof.radius_mult, 20);

        draw_text(renderer, card_x + 104, card_y + 22, 2, prof.name,
                  unlocked ? 248 : 148, unlocked ? 250 : 163, unlocked ? 252 : 184);
        draw_text(renderer, card_x + 104, card_y + 46, 2, prof.hyper_name,
                  unlocked ? 56 : 100, unlocked ? 189 : 116, unlocked ? 248 : 139);

        if (!unlocked) {
            const std::string lock_txt = std::string("LOCKED - ") + std::to_string(cost) + " COINS";
            draw_text(renderer, card_x + 104, card_y + 72, 2, lock_txt, 250, 204, 21);
        } else {
            draw_text(renderer, card_x + 104, card_y + 72, 2, "READY", 74, 222, 128);
        }

        // Stat bars: Speed, Shot, Tackle, Curve
        const std::array<float, 4> stats{
            std::clamp((prof.speed_mult - 0.7f) / 0.6f, 0.1f, 1.0f),
            std::clamp((prof.shot_power_mult - 0.7f) / 0.6f, 0.1f, 1.0f),
            std::clamp((prof.tackle_power_mult - 0.7f) / 0.7f, 0.1f, 1.0f),
            std::clamp((prof.curve_mult - 0.6f) / 1.1f, 0.1f, 1.0f)
        };
        for (size_t s = 0; s < stats.size(); ++s) {
            const int bx = card_x + 22;
            const int by = card_y + 114 + static_cast<int>(s) * 20;
            const int bw = card_w - 44;
            SDL_Rect bg{bx, by, bw, 10};
            SDL_SetRenderDrawColor(renderer, 15, 23, 42, 255);
            SDL_RenderFillRect(renderer, &bg);
            SDL_Rect fill{bx, by, static_cast<int>(std::lround(bw * stats[s])), 10};
            if (!unlocked) {
                SDL_SetRenderDrawColor(renderer, 71, 85, 105, 255);
            } else if (is_sel) {
                SDL_SetRenderDrawColor(renderer, 34, 211, 238, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 148, 163, 184, 255);
            }
            SDL_RenderFillRect(renderer, &fill);
        }
    }

    draw_text_centered(renderer, 640, 610, 2,
                       "A: START RUN   |   Y: LOCKER ROOM   |   LB/RB: CYCLE PITCH",
                       203, 213, 225);
}

void draw_locker_room_overlay(SDL_Renderer* renderer,
                              const strikers::MetaProgression& meta,
                              LockerTab tab,
                              size_t item_index) noexcept {
    SDL_SetRenderDrawColor(renderer, 10, 15, 30, 240);
    SDL_Rect backdrop{100, 65, 1080, 590};
    SDL_RenderFillRect(renderer, &backdrop);
    SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
    SDL_RenderDrawRect(renderer, &backdrop);

    draw_text(renderer, 132, 88, 3, "LOCKER ROOM META-SHOP", 250, 204, 21);
    const std::string coin_str = std::string("VOLT COINS: ") + std::to_string(meta.coins());
    draw_text(renderer, 1148 - measure_text_width(coin_str, 2), 92, 2, coin_str, 74, 222, 128);

    // Tabs: CAPTAINS | PITCHES | TROPHIES
    constexpr std::array<const char*, 3> kTabLabels{"CAPTAINS", "PITCHES", "TROPHIES"};
    for (size_t t = 0; t < kTabLabels.size(); ++t) {
        const bool active_tab = (static_cast<size_t>(tab) == t);
        SDL_Rect tab_rect{132 + static_cast<int>(t) * 230, 134, 210, 34};
        SDL_SetRenderDrawColor(renderer, active_tab ? 30 : 15, active_tab ? 41 : 23, active_tab ? 59 : 42, 255);
        SDL_RenderFillRect(renderer, &tab_rect);
        SDL_SetRenderDrawColor(renderer, active_tab ? 56 : 71, active_tab ? 189 : 85, active_tab ? 248 : 105, 255);
        SDL_RenderDrawRect(renderer, &tab_rect);
        draw_text_centered(renderer, tab_rect.x + tab_rect.w / 2, tab_rect.y + 10, 2, kTabLabels[t],
                           active_tab ? 250 : 148, active_tab ? 204 : 163, active_tab ? 21 : 184);
    }

    if (tab == LockerTab::Captains) {
        for (size_t i = 0; i < strikers::kCaptainCount; ++i) {
            const auto cap_type = static_cast<strikers::CaptainType>(i);
            const auto prof = strikers::get_captain_profile(cap_type);
            const bool is_sel = (i == item_index);
            const bool unlocked = meta.is_captain_unlocked(cap_type);
            const bool equipped = (meta.selected_captain() == cap_type);
            const uint32_t cost = strikers::get_captain_unlock_cost(cap_type);

            const int col = static_cast<int>(i % 3);
            const int row = static_cast<int>(i / 3);
            SDL_Rect card{132 + col * 344, 192 + row * 195, 324, 175};
            SDL_SetRenderDrawColor(renderer, is_sel ? 30 : 15, is_sel ? 41 : 23, is_sel ? 59 : 42, 255);
            SDL_RenderFillRect(renderer, &card);
            SDL_SetRenderDrawColor(renderer, is_sel ? 250 : 71, is_sel ? 204 : 85, is_sel ? 21 : 105, 255);
            SDL_RenderDrawRect(renderer, &card);

            const float cx = static_cast<float>(card.x + 48);
            const float cy = static_cast<float>(card.y + 62);
            set_captain_emblem_color(renderer, cap_type);
            draw_filled_circle(renderer, cx, cy, 26.0f * prof.radius_mult);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            draw_circle_outline(renderer, cx, cy, 26.0f * prof.radius_mult, 18);

            draw_text(renderer, card.x + 92, card.y + 24, 2, prof.name, 248, 250, 252);
            draw_text(renderer, card.x + 92, card.y + 50, 2, prof.hyper_name, 56, 189, 248);

            if (equipped) {
                draw_text(renderer, card.x + 92, card.y + 114, 2, "EQUIPPED", 74, 222, 128);
            } else if (unlocked) {
                draw_text(renderer, card.x + 92, card.y + 114, 2, "A: EQUIP", 226, 232, 240);
            } else {
                const std::string price = std::string("A: BUY ") + std::to_string(cost) + " COINS";
                const bool afford = meta.coins() >= cost;
                draw_text(renderer, card.x + 92, card.y + 114, 2, price,
                          afford ? 250 : 244, afford ? 204 : 63, afford ? 21 : 94);
            }
        }
    } else if (tab == LockerTab::Pitches) {
        for (size_t i = 0; i < strikers::kPitchThemeCount; ++i) {
            const auto pitch_theme = static_cast<strikers::PitchTheme>(i);
            const auto prof = strikers::get_pitch_theme_profile(pitch_theme);
            const bool is_sel = (i == item_index);
            const bool unlocked = meta.is_pitch_unlocked(pitch_theme);
            const bool equipped = (meta.selected_pitch() == pitch_theme);

            const int col = static_cast<int>(i % 2);
            const int row = static_cast<int>(i / 2);
            SDL_Rect card{132 + col * 518, 192 + row * 195, 496, 175};
            SDL_SetRenderDrawColor(renderer, is_sel ? 30 : 15, is_sel ? 41 : 23, is_sel ? 59 : 42, 255);
            SDL_RenderFillRect(renderer, &card);
            SDL_SetRenderDrawColor(renderer, is_sel ? 250 : 71, is_sel ? 204 : 85, is_sel ? 21 : 105, 255);
            SDL_RenderDrawRect(renderer, &card);

            // Mini pitch preview swatch
            SDL_Rect preview{card.x + 22, card.y + 26, 140, 94};
            SDL_SetRenderDrawColor(renderer, prof.turf_primary.r, prof.turf_primary.g, prof.turf_primary.b, 255);
            SDL_RenderFillRect(renderer, &preview);
            SDL_Rect stripe1{preview.x + 28, preview.y, 28, preview.h};
            SDL_Rect stripe2{preview.x + 84, preview.y, 28, preview.h};
            SDL_SetRenderDrawColor(renderer, prof.turf_stripe.r, prof.turf_stripe.g, prof.turf_stripe.b, 255);
            SDL_RenderFillRect(renderer, &stripe1);
            SDL_RenderFillRect(renderer, &stripe2);
            SDL_SetRenderDrawColor(renderer, prof.fence_primary.r, prof.fence_primary.g, prof.fence_primary.b, 255);
            SDL_RenderDrawRect(renderer, &preview);

            draw_text(renderer, card.x + 184, card.y + 28, 2, prof.name, 248, 250, 252);
            draw_text(renderer, card.x + 184, card.y + 56, 2, prof.subtitle,
                      prof.fence_primary.r, prof.fence_primary.g, prof.fence_primary.b);

            if (equipped) {
                draw_text(renderer, card.x + 184, card.y + 106, 2, "EQUIPPED", 74, 222, 128);
            } else if (unlocked) {
                draw_text(renderer, card.x + 184, card.y + 106, 2, "A: EQUIP", 226, 232, 240);
            } else {
                const std::string price = std::string("A: BUY ") + std::to_string(prof.cost) + " COINS";
                const bool afford = meta.coins() >= prof.cost;
                draw_text(renderer, card.x + 184, card.y + 106, 2, price,
                          afford ? 250 : 244, afford ? 204 : 63, afford ? 21 : 94);
            }
        }
    } else {
        const std::string prog = std::string("UNLOCKED: ") +
            std::to_string(meta.unlocked_achievement_count()) + "/" +
            std::to_string(strikers::kAchievementCount);
        draw_text(renderer, 920, 144, 2, prog, 250, 204, 21);

        for (size_t i = 0; i < strikers::kAchievementCount; ++i) {
            const auto id = static_cast<strikers::AchievementId>(i);
            const auto prof = strikers::get_achievement_profile(id);
            const bool unlocked = meta.is_achievement_unlocked(id);
            const bool is_sel = (i == item_index);

            const int col = static_cast<int>(i % 2);
            const int row = static_cast<int>(i / 2);
            SDL_Rect card{132 + col * 518, 192 + row * 98, 496, 84};
            SDL_SetRenderDrawColor(renderer, is_sel ? 30 : 15, is_sel ? 41 : 23, is_sel ? 59 : 42, 255);
            SDL_RenderFillRect(renderer, &card);
            SDL_SetRenderDrawColor(renderer, unlocked ? 74 : (is_sel ? 250 : 71),
                                   unlocked ? 222 : (is_sel ? 204 : 85),
                                   unlocked ? 128 : (is_sel ? 21 : 105), 255);
            SDL_RenderDrawRect(renderer, &card);

            draw_text(renderer, card.x + 18, card.y + 14, 2, prof.title,
                      unlocked ? 250 : 148, unlocked ? 204 : 163, unlocked ? 21 : 184);
            draw_text(renderer, card.x + 18, card.y + 42, 2, prof.description,
                      unlocked ? 226 : 100, unlocked ? 232 : 116, unlocked ? 240 : 139);
            const std::string badge = unlocked
                ? "DONE"
                : (std::string("+") + std::to_string(prof.coin_reward) + "C");
            draw_text(renderer, card.x + card.w - 18 - measure_text_width(badge, 2), card.y + 14, 2,
                      badge, unlocked ? 74 : 250, unlocked ? 222 : 204, unlocked ? 128 : 21);
        }
    }

    draw_text_centered(renderer, 640, 616, 2,
                       "LB/RB: TAB   |   LEFT/RIGHT: SELECT   |   A: BUY/EQUIP   |   B/Y: BACK",
                       203, 213, 225);
}

void draw_toast_popup(SDL_Renderer* renderer, const strikers::ToastNotification* toast) noexcept {
    if (!toast || !toast->active) {
        return;
    }
    Uint8 ar = 250;
    Uint8 ag = 204;
    Uint8 ab = 21;
    if (toast->kind == strikers::ToastKind::Unlock) {
        ar = 56; ag = 189; ab = 248;
    } else if (toast->kind == strikers::ToastKind::Warning) {
        ar = 244; ag = 63; ab = 94;
    }

    const int box_w = 480;
    const int box_h = 66;
    const int box_x = 1280 - box_w - 24;
    const int box_y = 48;
    SDL_Rect box{box_x, box_y, box_w, box_h};
    SDL_SetRenderDrawColor(renderer, 15, 23, 42, 245);
    SDL_RenderFillRect(renderer, &box);
    SDL_SetRenderDrawColor(renderer, ar, ag, ab, 255);
    SDL_RenderDrawRect(renderer, &box);

    SDL_Rect stripe{box_x, box_y, 8, box_h};
    SDL_RenderFillRect(renderer, &stripe);

    draw_text(renderer, box_x + 22, box_y + 12, 2, toast->title, ar, ag, ab);
    draw_text(renderer, box_x + 22, box_y + 36, 2, toast->subtitle, 226, 232, 240);

    const float frac = (toast->duration > 1e-4f)
        ? std::clamp(toast->timer / toast->duration, 0.0f, 1.0f)
        : 0.0f;
    SDL_Rect timer_bar{box_x + 8, box_y + box_h - 4,
                       static_cast<int>(std::lround((box_w - 8) * frac)), 4};
    SDL_RenderFillRect(renderer, &timer_bar);
}

void draw_relic_draft_overlay(SDL_Renderer* renderer,
                              const strikers::TournamentRun& tournament,
                              size_t selected_idx) noexcept {
    SDL_SetRenderDrawColor(renderer, 10, 15, 30, 230);
    SDL_Rect backdrop{190, 120, 900, 480};
    SDL_RenderFillRect(renderer, &backdrop);
    SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
    SDL_RenderDrawRect(renderer, &backdrop);
    draw_text_centered(renderer, 640, 146, 3, "DRAFT A RELIC (1-OF-3)", 250, 204, 21);

    const auto& offer = tournament.relic_offer();
    for (size_t i = 0; i < offer.size(); ++i) {
        const strikers::RelicType relic = offer[i];
        const auto prof = strikers::get_relic_profile(relic);
        const bool is_sel = (i == selected_idx);
        const int card_x = 240 + static_cast<int>(i) * 280;
        const int card_y = 200;
        const int card_w = 240;
        const int card_h = 320;

        SDL_Rect card{card_x, card_y, card_w, card_h};
        SDL_SetRenderDrawColor(renderer, is_sel ? 30 : 15, is_sel ? 41 : 23, is_sel ? 59 : 42, 255);
        SDL_RenderFillRect(renderer, &card);
        SDL_SetRenderDrawColor(renderer, is_sel ? 250 : 71, is_sel ? 204 : 85, is_sel ? 21 : 105, 255);
        SDL_RenderDrawRect(renderer, &card);

        const float cx = static_cast<float>(card_x + card_w / 2);
        const float cy = static_cast<float>(card_y + 110);
        switch (relic) {
            case strikers::RelicType::BumperWalls:
                SDL_SetRenderDrawColor(renderer, 249, 115, 22, 255);
                break;
            case strikers::RelicType::MagneticBall:
                SDL_SetRenderDrawColor(renderer, 56, 189, 248, 255);
                break;
            case strikers::RelicType::GiantGoalposts:
                SDL_SetRenderDrawColor(renderer, 74, 222, 128, 255);
                break;
            case strikers::RelicType::TeleportPass:
                SDL_SetRenderDrawColor(renderer, 192, 132, 252, 255);
                break;
            case strikers::RelicType::ChainLightningTackles:
                SDL_SetRenderDrawColor(renderer, 250, 204, 21, 255);
                break;
        }
        draw_filled_circle(renderer, cx, cy, 42.0f);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        draw_circle_outline(renderer, cx, cy, is_sel ? 50.0f : 42.0f, 24);
        draw_text_centered(renderer, card_x + card_w / 2, card_y + 205, 2, prof.name, 248, 250, 252);
    }
    draw_text_centered(renderer, 640, 550, 2, "LEFT/RIGHT: SELECT   |   A: EQUIP RELIC", 203, 213, 225);
}

void draw_end_run_overlay(SDL_Renderer* renderer, bool champion, uint32_t coins) noexcept {
    SDL_SetRenderDrawColor(renderer, 10, 15, 30, 230);
    SDL_Rect backdrop{320, 195, 640, 330};
    SDL_RenderFillRect(renderer, &backdrop);
    SDL_SetRenderDrawColor(renderer, champion ? 250 : 244, champion ? 204 : 63, champion ? 21 : 94, 255);
    SDL_RenderDrawRect(renderer, &backdrop);
    draw_filled_circle(renderer, 640.0f, 345.0f, 56.0f);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    draw_circle_outline(renderer, 640.0f, 345.0f, 68.0f, 32);
    draw_text_centered(renderer, 640, 222, 3,
                       champion ? "TOURNAMENT CHAMPION!" : "KNOCKED OUT!",
                       champion ? 250 : 244, champion ? 204 : 63, champion ? 21 : 94);
    const std::string bank = std::string("VOLT COINS: ") + std::to_string(coins);
    draw_text_centered(renderer, 640, 434, 2, bank, 74, 222, 128);
    draw_text_centered(renderer, 640, 470, 2, "A: NEW RUN   |   Y: LOCKER ROOM", 203, 213, 225);
}

void draw_controller_disconnected_overlay(SDL_Renderer* renderer) noexcept {
    SDL_SetRenderDrawColor(renderer, 10, 15, 30, 235);
    SDL_Rect backdrop{240, 220, 800, 280};
    SDL_RenderFillRect(renderer, &backdrop);
    SDL_SetRenderDrawColor(renderer, 244, 63, 94, 255);
    SDL_RenderDrawRect(renderer, &backdrop);

    draw_text_centered(renderer, 640, 265, 3, "CONTROLLER DISCONNECTED", 244, 63, 94);
    draw_text_centered(renderer, 640, 340, 2,
                       "RECONNECT XBOX CONTROLLER TO RESUME", 248, 250, 252);
    draw_text_centered(renderer, 640, 410, 2,
                       "OR PRESS ENTER / SPACE FOR KEYBOARD", 203, 213, 225);
}

void draw_hud(SDL_Renderer* renderer,
              const strikers::CagePitchSimulation& sim,
              const strikers::TournamentRun& tournament,
              const strikers::MetaProgression& meta) noexcept {
    const int safe_x = strikers::kTvSafeMarginX;
    const int safe_y = strikers::kTvSafeMarginY;
    const int safe_right = strikers::kLogicalWidth - strikers::kTvSafeMarginX;
    const int left_pips = std::min(sim.score_left(), 10);
    const int right_pips = std::min(sim.score_right(), 10);

    SDL_SetRenderDrawColor(renderer, 56, 189, 248, 255);
    for (int i = 0; i < left_pips; ++i) {
        SDL_Rect pip{590 - i * 18, safe_y, 12, 18};
        SDL_RenderFillRect(renderer, &pip);
    }

    SDL_SetRenderDrawColor(renderer, 244, 63, 94, 255);
    for (int i = 0; i < right_pips; ++i) {
        SDL_Rect pip{678 + i * 18, safe_y, 12, 18};
        SDL_RenderFillRect(renderer, &pip);
    }

    // Active player Turbo Stamina gauge (top-left, inside 90% TV safe zone)
    const auto& active = sim.player(sim.active_left_index());
    const int stamina_w = 140;
    const int stamina_h = 10;
    SDL_Rect frame{safe_x, safe_y + 4, stamina_w + 4, stamina_h + 4};
    SDL_SetRenderDrawColor(renderer, 30, 41, 59, 255);
    SDL_RenderFillRect(renderer, &frame);
    SDL_SetRenderDrawColor(renderer, active.is_using_turbo ? 250 : 34, active.is_using_turbo ? 204 : 211, active.is_using_turbo ? 21 : 238, 255);
    SDL_Rect fill{safe_x + 2, safe_y + 6, static_cast<int>(std::lround(stamina_w * std::clamp(active.turbo_stamina, 0.0f, 1.0f))), stamina_h};
    SDL_RenderFillRect(renderer, &fill);

    const std::string coins_txt = std::string("COINS ") + std::to_string(meta.coins());
    draw_text(renderer, safe_x + 162, safe_y + 2, 2, coins_txt, 250, 204, 21);

    // 4-Round Tournament Bracket pips (top-right, inside 90% TV safe zone)
    const int bracket_start_x = safe_right - (static_cast<int>(strikers::TournamentRun::kTotalRounds) * 32 - 10);
    for (size_t r = 0; r < strikers::TournamentRun::kTotalRounds; ++r) {
        const int px = bracket_start_x + static_cast<int>(r) * 32;
        const int py = safe_y + 2;
        SDL_Rect pip{px, py, 22, 14};
        if (r < tournament.current_round() || tournament.phase() == strikers::TournamentPhase::Champion) {
            SDL_SetRenderDrawColor(renderer, 74, 222, 128, 255);
            SDL_RenderFillRect(renderer, &pip);
        } else if (r == tournament.current_round()) {
            SDL_SetRenderDrawColor(renderer, (r == 3) ? 244 : 250, (r == 3) ? 63 : 204, (r == 3) ? 94 : 21, 255);
            SDL_RenderFillRect(renderer, &pip);
        } else {
            SDL_SetRenderDrawColor(renderer, 51, 65, 85, 255);
            SDL_RenderDrawRect(renderer, &pip);
        }
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
        return 1;
    }

    std::string save_file_path;
    std::string legacy_cfg_path;
    if (char* pref_dir = SDL_GetPrefPath("drtootsie", "StrikersRoguelite")) {
        save_file_path = std::string(pref_dir) + "strikers_save.json";
        legacy_cfg_path = std::string(pref_dir) + "strikers_save.cfg";
        SDL_free(pref_dir);
    }

    strikers::MetaProgression meta{};
    if (!save_file_path.empty()) {
        if (!meta.load_from_file(save_file_path) && !legacy_cfg_path.empty()) {
            if (meta.load_from_file(legacy_cfg_path)) {
                meta.save_to_file(save_file_path);
            }
        }
    }

    SDL_Window* window = SDL_CreateWindow(
        "Strikers Roguelite - 0 : 0",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1280, 720, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) {
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_RenderSetLogicalSize(renderer, 1280, 720);

    strikers::XboxCertRuntime xbox_cert{};
    SDL_GameController* controller = nullptr;
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (SDL_IsGameController(i)) {
            controller = SDL_GameControllerOpen(i);
            if (controller) {
                xbox_cert.controller.on_controller_connected();
                break;
            }
        }
    }

    strikers::CagePitchSimulation sim{};
    sim.select_left_captain(meta.selected_captain());
    strikers::TournamentRun tournament{};
    bool in_draft_screen = true;
    bool in_locker_room = false;
    LockerTab locker_tab = LockerTab::Captains;
    size_t locker_item_index = static_cast<size_t>(meta.selected_captain());
    int draft_index = static_cast<int>(meta.selected_captain());
    size_t relic_draft_index = 0;
    bool prev_nav_left = false;
    bool prev_nav_right = false;
    bool prev_nav_up = false;
    bool prev_nav_down = false;
    bool prev_lb_pressed = false;
    bool prev_rb_pressed = false;
    bool prev_draft_toggle = false;
    int last_left_score = -1;
    int last_right_score = -1;
    strikers::TournamentPhase last_phase = strikers::TournamentPhase::CaptainDraft;
    uint32_t last_coins_title = UINT32_MAX;
    strikers::PitchTheme last_pitch_title = meta.selected_pitch();
    bool prev_pass_pressed = false;
    bool prev_tackle_pressed = false;
    bool prev_lob_pressed = false;
    bool running = true;
    uint64_t last = SDL_GetPerformanceCounter();
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());

    while (running) {
        uint64_t now = SDL_GetPerformanceCounter();
        float dt = static_cast<float>((now - last) / freq);
        if (dt > 0.05f) {
            dt = 0.05f;
        }
        last = now;

        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = false;
            } else if (e.type == SDL_APP_TERMINATING) {
                xbox_cert.lifecycle.on_terminating();
                if (xbox_cert.lifecycle.consume_save_requested() && !save_file_path.empty()) {
                    meta.save_to_file(save_file_path);
                }
                running = false;
            } else if (e.type == SDL_APP_WILLENTERBACKGROUND || e.type == SDL_APP_DIDENTERBACKGROUND) {
                xbox_cert.lifecycle.on_will_enter_background();
                if (xbox_cert.lifecycle.consume_save_requested() && !save_file_path.empty()) {
                    meta.save_to_file(save_file_path);
                }
            } else if (e.type == SDL_APP_WILLENTERFOREGROUND || e.type == SDL_APP_DIDENTERFOREGROUND) {
                xbox_cert.lifecycle.on_did_enter_foreground();
                last = SDL_GetPerformanceCounter();
            } else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            } else if (e.type == SDL_KEYDOWN && xbox_cert.controller.is_prompt_active() &&
                       (e.key.keysym.sym == SDLK_RETURN || e.key.keysym.sym == SDLK_SPACE)) {
                xbox_cert.controller.dismiss_prompt_with_keyboard();
            } else if (e.type == SDL_CONTROLLERDEVICEADDED) {
                if (!controller && SDL_IsGameController(e.cdevice.which)) {
                    controller = SDL_GameControllerOpen(e.cdevice.which);
                }
                if (controller) {
                    xbox_cert.controller.on_controller_connected();
                }
            } else if (e.type == SDL_CONTROLLERDEVICEREMOVED && controller) {
                SDL_Joystick* joy = SDL_GameControllerGetJoystick(controller);
                if (joy && SDL_JoystickInstanceID(joy) == e.cdevice.which) {
                    SDL_GameControllerClose(controller);
                    controller = nullptr;
                    xbox_cert.controller.on_controller_disconnected();
                }
            }
        }

        const uint8_t* keys = SDL_GetKeyboardState(nullptr);
        strikers::PlayerInput input{};
        if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) input.move.x -= 1.0f;
        if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) input.move.x += 1.0f;
        if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) input.move.y -= 1.0f;
        if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) input.move.y += 1.0f;

        bool pass_held = (keys[SDL_SCANCODE_K] != 0) || (keys[SDL_SCANCODE_E] != 0) || (keys[SDL_SCANCODE_RETURN] != 0);
        bool tackle_held = (keys[SDL_SCANCODE_L] != 0) || (keys[SDL_SCANCODE_C] != 0);
        bool lob_held = (keys[SDL_SCANCODE_U] != 0) || (keys[SDL_SCANCODE_Q] != 0);
        input.charge_shot = (keys[SDL_SCANCODE_SPACE] != 0) || (keys[SDL_SCANCODE_J] != 0);
        input.turbo = (keys[SDL_SCANCODE_LSHIFT] != 0);
        bool lb_held = (keys[SDL_SCANCODE_LEFTBRACKET] != 0) || (keys[SDL_SCANCODE_1] != 0);
        bool rb_held = (keys[SDL_SCANCODE_RIGHTBRACKET] != 0) || (keys[SDL_SCANCODE_2] != 0);
        bool reset_pressed = (keys[SDL_SCANCODE_R] != 0);
        bool draft_toggle_held = (keys[SDL_SCANCODE_TAB] != 0);

        if (controller) {
            const float ax = static_cast<float>(SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX)) / 32767.0f;
            const float ay = static_cast<float>(SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY)) / 32767.0f;
            if (std::fabs(ax) > 0.2f) input.move.x = ax;
            if (std::fabs(ay) > 0.2f) input.move.y = ay;

            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_LEFT)) input.move.x = -1.0f;
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) input.move.x = 1.0f;
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_UP)) input.move.y = -1.0f;
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_DPAD_DOWN)) input.move.y = 1.0f;

            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_A)) {
                pass_held = true;
            }
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_B)) {
                tackle_held = true;
            }
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_X)) {
                input.charge_shot = true;
            }
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_Y)) {
                lob_held = true;
            }
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_LEFTSHOULDER)) {
                lb_held = true;
            }
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) {
                input.turbo = true;
                rb_held = true;
            }
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_START)) {
                reset_pressed = true;
            }
            if (SDL_GameControllerGetButton(controller, SDL_CONTROLLER_BUTTON_BACK)) {
                draft_toggle_held = true;
            }
        }

        const bool nav_left_held = (input.move.x < -0.5f);
        const bool nav_right_held = (input.move.x > 0.5f);
        const bool nav_up_held = (input.move.y < -0.5f);
        const bool nav_down_held = (input.move.y > 0.5f);
        const bool nav_left_edge = nav_left_held && !prev_nav_left;
        const bool nav_right_edge = nav_right_held && !prev_nav_right;
        const bool nav_up_edge = nav_up_held && !prev_nav_up;
        const bool nav_down_edge = nav_down_held && !prev_nav_down;
        prev_nav_left = nav_left_held;
        prev_nav_right = nav_right_held;
        prev_nav_up = nav_up_held;
        prev_nav_down = nav_down_held;

        const bool lb_edge = lb_held && !prev_lb_pressed;
        const bool rb_edge = rb_held && !prev_rb_pressed;
        prev_lb_pressed = lb_held;
        prev_rb_pressed = rb_held;

        const bool draft_toggle_edge = draft_toggle_held && !prev_draft_toggle;
        prev_draft_toggle = draft_toggle_held;

        input.pass_or_switch = pass_held && !prev_pass_pressed;
        prev_pass_pressed = pass_held;

        input.tackle = tackle_held && !prev_tackle_pressed;
        prev_tackle_pressed = tackle_held;

        input.lob = lob_held && !prev_lob_pressed;
        prev_lob_pressed = lob_held;

        if (draft_toggle_edge) {
            if (xbox_cert.should_pause_simulation()) {
            // Hold simulation & menu state while suspended or awaiting controller reconnect.
        } else if (in_locker_room) {
                in_locker_room = false;
                in_draft_screen = true;
            } else {
                in_draft_screen = !in_draft_screen;
            }
        }

        if (xbox_cert.should_pause_simulation()) {
            // Hold simulation & menu state while suspended or awaiting controller reconnect.
        } else if (in_locker_room) {
            auto tab_item_count = [](LockerTab t) noexcept -> size_t {
                switch (t) {
                    case LockerTab::Captains: return strikers::kCaptainCount;
                    case LockerTab::Pitches: return strikers::kPitchThemeCount;
                    case LockerTab::Achievements: return strikers::kAchievementCount;
                }
                return 1;
            };

            if (lb_edge || nav_up_edge) {
                const int next_tab = (static_cast<int>(locker_tab) + 2) % 3;
                locker_tab = static_cast<LockerTab>(next_tab);
                locker_item_index = 0;
            } else if (rb_edge || nav_down_edge) {
                const int next_tab = (static_cast<int>(locker_tab) + 1) % 3;
                locker_tab = static_cast<LockerTab>(next_tab);
                locker_item_index = 0;
            }

            const size_t count = tab_item_count(locker_tab);
            if (nav_left_edge) {
                locker_item_index = (locker_item_index + count - 1) % count;
            }
            if (nav_right_edge) {
                locker_item_index = (locker_item_index + 1) % count;
            }

            if (input.pass_or_switch) {
                if (locker_tab == LockerTab::Captains) {
                    const auto cap = static_cast<strikers::CaptainType>(locker_item_index);
                    if (meta.buy_or_equip_captain(cap)) {
                        draft_index = static_cast<int>(cap);
                        sim.select_left_captain(cap);
                    }
                } else if (locker_tab == LockerTab::Pitches) {
                    meta.buy_or_equip_pitch(static_cast<strikers::PitchTheme>(locker_item_index));
                }
            }

            if (input.tackle || input.lob) {
                in_locker_room = false;
                in_draft_screen = true;
                draft_index = static_cast<int>(meta.selected_captain());
                sim.select_left_captain(meta.selected_captain());
            }
        } else if (in_draft_screen) {
            constexpr int kCapCount = static_cast<int>(strikers::kCaptainCount);
            if (nav_left_edge) {
                draft_index = (draft_index + kCapCount - 1) % kCapCount;
            }
            if (nav_right_edge) {
                draft_index = (draft_index + 1) % kCapCount;
            }
            if (nav_up_edge || nav_down_edge) {
                draft_index = (draft_index + 3) % kCapCount;
            }
            if (lb_edge) {
                meta.cycle_unlocked_pitch(-1);
            }
            if (rb_edge) {
                meta.cycle_unlocked_pitch(1);
            }
            const auto chosen = static_cast<strikers::CaptainType>(draft_index);
            if (chosen != sim.left_captain()) {
                sim.select_left_captain(chosen);
                last_left_score = -1;
            }
            if (input.lob) {
                in_locker_room = true;
                locker_tab = LockerTab::Captains;
                locker_item_index = static_cast<size_t>(draft_index);
            } else if (input.pass_or_switch) {
                if (!meta.is_captain_unlocked(chosen)) {
                    meta.push_toast("CAPTAIN LOCKED",
                                    "PRESS Y FOR LOCKER ROOM",
                                    2.5f, strikers::ToastKind::Warning);
                } else {
                    meta.select_captain(chosen);
                    tournament.start_new_run(chosen, SDL_GetTicks());
                    tournament.configure_match(sim, true);
                    relic_draft_index = 0;
                    in_draft_screen = false;
                    last_left_score = -1;
                }
            }
        } else if (tournament.phase() == strikers::TournamentPhase::RelicDraft) {
            if (nav_left_edge) {
                relic_draft_index = (relic_draft_index + strikers::TournamentRun::kDraftOfferCount - 1) % strikers::TournamentRun::kDraftOfferCount;
            }
            if (nav_right_edge) {
                relic_draft_index = (relic_draft_index + 1) % strikers::TournamentRun::kDraftOfferCount;
            }
            if (input.pass_or_switch) {
                tournament.pick_relic(relic_draft_index);
                meta.record_relic_drafted();
                tournament.configure_match(sim, true);
                relic_draft_index = 0;
                last_left_score = -1;
            }
        } else if (tournament.phase() == strikers::TournamentPhase::Champion ||
                   tournament.phase() == strikers::TournamentPhase::Eliminated) {
            if (input.lob) {
                in_locker_room = true;
                locker_tab = LockerTab::Captains;
                locker_item_index = static_cast<size_t>(meta.selected_captain());
            } else if (input.pass_or_switch || reset_pressed) {
                in_draft_screen = true;
                draft_index = static_cast<int>(meta.selected_captain());
                last_left_score = -1;
            }
        } else {
            if (reset_pressed) {
                tournament.configure_match(sim, true);
            }
            const auto step_res = sim.step(dt, input);
            meta.record_step_events(step_res, true);

            const auto& opp = tournament.current_opponent();
            if (sim.score_left() >= opp.goals_to_win || sim.score_right() >= opp.goals_to_win) {
                const bool player_won = (sim.score_left() > sim.score_right());
                const bool is_boss = opp.is_boss;
                tournament.record_match_result(sim.score_left(), sim.score_right());
                meta.record_match_completed(player_won, is_boss);
                relic_draft_index = 0;
                last_left_score = -1;
            }
        }

        meta.update_toasts(dt);

        if (meta.consume_dirty() && !save_file_path.empty()) {
            meta.save_to_file(save_file_path);
        }

        if (sim.score_left() != last_left_score || sim.score_right() != last_right_score ||
            tournament.phase() != last_phase || meta.coins() != last_coins_title ||
            meta.selected_pitch() != last_pitch_title) {
            last_left_score = sim.score_left();
            last_right_score = sim.score_right();
            last_phase = tournament.phase();
            last_coins_title = meta.coins();
            last_pitch_title = meta.selected_pitch();
            const auto prof = strikers::get_captain_profile(sim.left_captain());
            const auto pitch_prof = strikers::get_pitch_theme_profile(meta.selected_pitch());
            const auto& opp = tournament.current_opponent();
            std::string title = std::string("Strikers Roguelite [") + prof.name + " @ " +
                pitch_prof.name + "] | " + opp.round_label + " vs " + opp.squad_name + " (" +
                std::to_string(last_left_score) + " : " + std::to_string(last_right_score) +
                ") | Coins: " + std::to_string(last_coins_title);
            if (xbox_cert.should_pause_simulation()) {
            // Hold simulation & menu state while suspended or awaiting controller reconnect.
        } else if (in_locker_room) {
                title = std::string("Strikers Locker Room | Coins: ") + std::to_string(last_coins_title) +
                    " | Achievements: " + std::to_string(meta.unlocked_achievement_count()) + "/" +
                    std::to_string(strikers::kAchievementCount);
            } else if (tournament.phase() == strikers::TournamentPhase::RelicDraft) {
                const auto relic_prof = strikers::get_relic_profile(tournament.relic_offer()[relic_draft_index]);
                title = std::string("Relic Draft (1-of-3): ") + relic_prof.name + " - " + relic_prof.effect_summary;
            } else if (tournament.phase() == strikers::TournamentPhase::Champion) {
                title = "Strikers Roguelite - TOURNAMENT CHAMPION! (Defeated Iron Strikers)";
            } else if (tournament.phase() == strikers::TournamentPhase::Eliminated) {
                title = "Strikers Roguelite - KNOCKED OUT! Press A/Start for New Run";
            }
            SDL_SetWindowTitle(window, title.c_str());
        }

        const auto active_pitch = strikers::get_pitch_theme_profile(meta.selected_pitch());
        const uint32_t ticks_ms = SDL_GetTicks();
        SDL_SetRenderDrawColor(renderer, 15, 23, 42, 255);
        SDL_RenderClear(renderer);

        draw_pitch_markings(renderer, sim.config(), active_pitch);
        draw_goal_boxes(renderer, sim);
        draw_electric_fence(renderer, sim, active_pitch, ticks_ms);
        draw_powerup_crates(renderer, sim);
        draw_players(renderer, sim, ticks_ms);
        draw_ball(renderer, sim, ticks_ms);
        draw_hud(renderer, sim, tournament, meta);
        if (xbox_cert.should_pause_simulation()) {
            // Hold simulation & menu state while suspended or awaiting controller reconnect.
        } else if (in_locker_room) {
            draw_locker_room_overlay(renderer, meta, locker_tab, locker_item_index);
        } else if (in_draft_screen) {
            draw_captain_draft_overlay(renderer, meta, sim.left_captain());
        } else if (tournament.phase() == strikers::TournamentPhase::RelicDraft) {
            draw_relic_draft_overlay(renderer, tournament, relic_draft_index);
        } else if (tournament.phase() == strikers::TournamentPhase::Champion) {
            draw_end_run_overlay(renderer, true, meta.coins());
        } else if (tournament.phase() == strikers::TournamentPhase::Eliminated) {
            draw_end_run_overlay(renderer, false, meta.coins());
        }
        if (xbox_cert.controller.is_prompt_active()) {
            draw_controller_disconnected_overlay(renderer);
        }
        draw_toast_popup(renderer, meta.active_toast());

        SDL_RenderPresent(renderer);
    }

    if (!save_file_path.empty()) {
        meta.save_to_file(save_file_path);
    }

    if (controller) {
        SDL_GameControllerClose(controller);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
