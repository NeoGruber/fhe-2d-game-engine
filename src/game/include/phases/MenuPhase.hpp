//
// Created by neo on 1/4/25.
//
#pragma once

#include "Phase.hpp"
#include "concrete_data_phases/MenuPhase.hpp"
#include "concrete_graphics_phases/MenuPhase.hpp"
#include "concrete_gui_phases/MenuPhase.hpp"
#include "concrete_logic_phases/MenuPhase.hpp"

namespace game::phases {
    class MenuPhase final : public Phase {
       public:
        [[nodiscard]] Type GetPhaseType() const override { return MainMenu; }

        static MenuPhase& GetInstance() {
            static MenuPhase instance;
            return instance;
        }

       protected:
        void OnInternEnter() override;
        int OnInternRun() override;
        void OnInternExit() override;

       private:
        MenuPhase();
        ~MenuPhase() override = default;

        MenuPhase(const MenuPhase&) = delete;
        MenuPhase& operator=(const MenuPhase&) = delete;
        MenuPhase(MenuPhase&&) = delete;
        MenuPhase& operator=(MenuPhase&&) = delete;

       private:
        data::MenuPhase dataMenuPhase_;
        gfx::MenuPhase gfxMenuPhase_;
        gui::MenuPhase guiMenuPhase_;
        logic::MenuPhase logicMenuPhase_;
    };
}  // namespace game::phases
