//
// Created by neo on 3/23/25.
//

#pragma once

#include <cstdint>
#include <string>

namespace core {
    namespace constants {

        // ─────────────── Engine Info ───────────────

        inline constexpr const char* ENGINE_NAME       = "Visual Computing Engine";
        inline constexpr const char* ENGINE_VERSION    = "0.1.0";
        inline constexpr const char* ENGINE_AUTHOR     = "Neo Gruber";

        // ─────────────── Window / Renderer ───────────────

        inline constexpr uint32_t DEFAULT_SCREEN_WIDTH     = 1280;
        inline constexpr uint32_t DEFAULT_SCREEN_HEIGHT    = 720;
        inline constexpr bool     FULLSCREEN_ENABLED       = false;

        // ─────────────── Logic ───────────────

        inline constexpr int        TURNS_PER_SECOND        = 60;
    } // namespace constants
} // namespace core