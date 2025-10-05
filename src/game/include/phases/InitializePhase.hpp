//
// Created by neo on 1/4/25.
//
#pragma once

#include "Phase.hpp"
#include "concrete_data_phases/InititalizePhase.hpp"
#include "concrete_graphics_phases/InitializePhase.hpp"
#include "concrete_gui_phases/InitializePhase.hpp"
#include "concrete_logic_phases/InitializePhase.hpp"

namespace game::phases {
    class InitializePhase final : public Phase {
       public:
        [[nodiscard]] Type GetPhaseType() const override { return Initialize; }

        static InitializePhase& GetInstance() {
            static InitializePhase instance;
            return instance;
        }

       protected:
        void OnInternEnter() override;
        int OnInternRun() override;
        void OnInternExit() override;

       private:
        InitializePhase();
        ~InitializePhase() override = default;

        InitializePhase(const InitializePhase&) = delete;
        InitializePhase& operator=(const InitializePhase&) = delete;
        InitializePhase(InitializePhase&&) = delete;
        InitializePhase& operator=(InitializePhase&&) = delete;

       private:
        data::InitializePhase dataInitializePhase_;
        gfx::InitializePhase graphicsInitializePhase_;
        gui::InitializePhase guiInitializePhase_;
        logic::InitializePhase logicInitializePhase_;
    };
}  // namespace game::phases
