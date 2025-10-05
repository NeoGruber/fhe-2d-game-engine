//
// Created by neo on 1/4/25.
//

#include "phases/InitializePhase.hpp"

#include "concrete_logic_phases/MenuPhase.hpp"
#include "core/core_log.h"
#include "phases/MenuPhase.hpp"
#include "phases/PhaseManager.hpp"
#include "phases/PlayPhase.hpp"

namespace game::phases {
    InitializePhase::InitializePhase() :
        dataInitializePhase_(data::InitializePhase()), graphicsInitializePhase_(gfx::InitializePhase()),
        guiInitializePhase_(gui::InitializePhase()), logicInitializePhase_(logic::InitializePhase()) {}

    void InitializePhase::OnInternEnter() {
        CORE_LOGM("Enter Initialize Phase");
        dataInitializePhase_.SetupMetaEntitySystem();
        graphicsInitializePhase_.InitializeWindowSystem();
        guiInitializePhase_.InitializeFonts();
        ChangePhase(MenuPhase::GetInstance());
    }

    int InitializePhase::OnInternRun() { return 0; }

    void InitializePhase::OnInternExit() { CORE_LOGM("Exit Initialize Phase"); }
}  // namespace game::phases
