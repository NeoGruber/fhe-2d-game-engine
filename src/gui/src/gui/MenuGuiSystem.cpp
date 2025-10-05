//
// Created by neo on 3/25/25.
//

#include "gui/MenuGuiSystem.hpp"

#include <iostream>

#include "core/core_log.h"
#include "graphics/FontManager.hpp"
#include "graphics/WindowSystem.hpp"
#include "phases/FinalizePhase.hpp"
#include "phases/LoadPhase.hpp"
#include "phases/PhaseManager.hpp"
#include "phases/UnloadPhase.hpp"

namespace gui {
    MenuGuiSystem::MenuGuiSystem() : isPlaySelected_(true), isExitSelected_(false) {}

    MenuGuiSystem::~MenuGuiSystem() = default;

    void MenuGuiSystem::RenderGui() {
        const core::ColorRGB& playButtonColor = isPlaySelected_ ? buttonSelectedColor_ : buttonUnselectedColor_;
        const core::ColorRGB& exitButtonColor = isExitSelected_ ? buttonSelectedColor_ : buttonUnselectedColor_;

        const core::Rectf& playButtonRect = isPlaySelected_ ? playButtonRect_ : playButtonSelectedRect_;
        const core::Rectf& exitButtonRect = isExitSelected_ ? exitButtonRect_ : exitButtonSelectedRect_;

        gfx::WindowSystem::Instance().DrawRectangle(playButtonRect, playButtonColor);
        gfx::WindowSystem::Instance().DrawRectangle(exitButtonRect, exitButtonColor);

        const sf::Font* font = gfx::FontManager::GetInstance().GetDefaultFont();

        gfx::WindowSystem::Instance().DrawText(playButtonText, *font, fontSize_, core::Vector2f(900, 360), fontColor_);
        gfx::WindowSystem::Instance().DrawText(exitButtonText, *font, fontSize_, core::Vector2f(900, 550), fontColor_);

        gfx::WindowSystem::Instance().DrawText("Menu Controls:", *font, fontSize_, core::Vector2f(10, 10), fontColor_);
        gfx::WindowSystem::Instance().DrawText("\tW - Select Play", *font, fontSize_, core::Vector2f(10, 60),
                                               fontColor_);
        gfx::WindowSystem::Instance().DrawText("\tS - Select Exit", *font, fontSize_, core::Vector2f(10, 110),
                                               fontColor_);
        gfx::WindowSystem::Instance().DrawText("\tEnter - Submit", *font, fontSize_, core::Vector2f(10, 160),
                                               fontColor_);

        gfx::WindowSystem::Instance().DrawText("Game Controls:", *font, fontSize_, core::Vector2f(10, 250), fontColor_);
        gfx::WindowSystem::Instance().DrawText("\tA - Left", *font, fontSize_, core::Vector2f(10, 310), fontColor_);
        gfx::WindowSystem::Instance().DrawText("\tD - Right", *font, fontSize_, core::Vector2f(10, 360), fontColor_);
        gfx::WindowSystem::Instance().DrawText("\tSpace - Jump", *font, fontSize_, core::Vector2f(10, 410), fontColor_);
    }

    void MenuGuiSystem::OnMenuUp() {
        isPlaySelected_ = true;
        isExitSelected_ = false;
    }

    void MenuGuiSystem::OnMenuDown() {
        isPlaySelected_ = false;
        isExitSelected_ = true;
    }

    void MenuGuiSystem::OnSelect() {
        if (isPlaySelected_) {
            CORE_LOG("Play is selected");
            game::phases::ChangePhase(game::phases::LoadPhase::GetInstance());
        } else {
            CORE_LOG("Exit is selected");
            game::phases::ChangePhase(game::phases::FinalizePhase::GetInstance());
        }
    }
}  // namespace gui
