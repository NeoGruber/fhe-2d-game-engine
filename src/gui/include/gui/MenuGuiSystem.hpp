//
// Created by neo on 1/28/25.
//

#pragma once

#include "core/ColorRGB.hpp"
#include "core/rect.hpp"

namespace gui {
    class MenuGuiSystem {
       public:
        MenuGuiSystem();
        ~MenuGuiSystem();

        void RenderGui();

        void OnMenuUp();
        void OnMenuDown();
        void OnSelect();

       private:
        const int fontSize_ = 50;
        core::Rectf playButtonRect_ = core::Rectf(20, 13, 20, 5);
        core::Rectf playButtonSelectedRect_ = core::Rectf(19, 13, 22, 5);

        core::Rectf exitButtonRect_ = core::Rectf(20, 19, 20, 5);
        core::Rectf exitButtonSelectedRect_ = core::Rectf(19, 19, 22, 5);

        core::ColorRGB buttonSelectedColor_ = core::ColorRGB(150, 150, 150);
        core::ColorRGB buttonUnselectedColor_ = core::ColorRGB(200, 200, 200);
        core::ColorRGB fontColor_ = core::ColorRGB(0, 0, 0);

        const char* playButtonText = "Play";
        const char* exitButtonText = "Exit";

        bool isPlaySelected_;
        bool isExitSelected_;
    };

}  // namespace gui
