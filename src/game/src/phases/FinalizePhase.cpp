//
// Created by neo on 1/4/25.
//

#include "phases/FinalizePhase.hpp"

#include "core/core_log.h"

namespace game::phases {
    FinalizePhase::FinalizePhase() :
        dataFinalizePhase_(data::FinalizePhase()), gfxFinalizePhase_(gfx::FinalizePhase()),
        guiFinalizePhase_(gui::FinalizePhase()), logicFinalizePhase_(logic::FinalizePhase()) {}

    void FinalizePhase::OnInternEnter() { CORE_LOGM("Enter Finalize Phase"); }

    int FinalizePhase::OnInternRun() { return -1; }

    void FinalizePhase::OnInternExit() { CORE_LOGM("Enter Finalize Phase"); }
}  // namespace game::phases
