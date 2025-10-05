//
// Created by neo on 1/4/25.
//

#pragma once

#include "Phase.hpp"
#include "concrete_data_phases/LoadPhase.hpp"
#include "concrete_graphics_phases/LoadPhase.hpp"
#include "concrete_gui_phases/LoadPhase.hpp"
#include "concrete_logic_phases/LoadPhase.hpp"

namespace game::phases {
    class LoadPhase final : public Phase {
       public:
        [[nodiscard]] Type GetPhaseType() const override { return Load; }

        static LoadPhase& GetInstance() {
            static LoadPhase instance;
            return instance;
        }

       protected:
        void OnInternEnter() override;
        int OnInternRun() override;
        void OnInternExit() override;

       private:
        LoadPhase();
        ~LoadPhase() override = default;

        LoadPhase(const LoadPhase&) = delete;
        LoadPhase& operator=(const LoadPhase&) = delete;
        LoadPhase(LoadPhase&&) = delete;
        LoadPhase& operator=(LoadPhase&&) = delete;

       private:
        data::LoadPhase dataLoadPhase_;
        gfx::LoadPhase gfxLoadPhase_;
        gui::LoadPhase guiLoadPhase_;
        logic::LoadPhase logicLoadPhase_;
    };
}  // namespace game::phases
