//
// Created by neo on 1/4/25.
//

#include "concrete_logic_phases/MenuPhase.hpp"

#include "core/core_log.h"
#include "phases/MenuPhase.hpp"

namespace game::phases {
    MenuPhase::MenuPhase() :
        dataMenuPhase_(data::MenuPhase()), gfxMenuPhase_(gfx::MenuPhase()), guiMenuPhase_(gui::MenuPhase()),
        logicMenuPhase_(logic::MenuPhase()) {}

    void MenuPhase::OnInternEnter() {
        CORE_LOGM("Enter Menu Phase");
        guiMenuPhase_.EnableInputListening();
    }

    int MenuPhase::OnInternRun() {
        guiMenuPhase_.ProcessInputs();
        guiMenuPhase_.RenderGui();
        return 0;
    }

    void MenuPhase::OnInternExit() {
        CORE_LOGM("Exit Menu Phase");
        guiMenuPhase_.DisableInputListening();
    }

}  // namespace game::phases
