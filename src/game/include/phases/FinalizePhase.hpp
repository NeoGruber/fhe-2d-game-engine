//
// Created by neo on 1/4/25.
//

#pragma once

#include "Phase.hpp"
#include "concrete_data_phases/FinalizePhase.hpp"
#include "concrete_graphics_phases/FinalizePhase.hpp"
#include "concrete_gui_phases/FinalizePhase.hpp"
#include "concrete_logic_phases/FinalizePhase.hpp"

namespace game::phases {
    class FinalizePhase final : public Phase {
       public:
        [[nodiscard]] Type GetPhaseType() const override { return Finalize; }

        static FinalizePhase& GetInstance() {
            static FinalizePhase instance;
            return instance;
        }

       protected:
        void OnInternEnter() override;
        int OnInternRun() override;
        void OnInternExit() override;

       private:
        FinalizePhase();
        ~FinalizePhase() override = default;

        FinalizePhase(const FinalizePhase&) = delete;
        FinalizePhase& operator=(const FinalizePhase&) = delete;
        FinalizePhase(FinalizePhase&&) = delete;
        FinalizePhase& operator=(FinalizePhase&&) = delete;

       private:
        data::FinalizePhase dataFinalizePhase_;
        gfx::FinalizePhase gfxFinalizePhase_;
        gui::FinalizePhase guiFinalizePhase_;
        logic::FinalizePhase logicFinalizePhase_;
    };
}  // namespace game::phases
