//
// Created by neo on 1/4/25.
//

#include "phases/PlayPhase.hpp"

#include <iostream>
#include <ostream>

#include "core/core_log.h"
#include "data/EntitySystem.hpp"
#include "graphics/RenderingSystem.hpp"

namespace game::phases {
    PlayPhase::PlayPhase() :
        dataPlayPhase_(data::PlayPhase()), graphicsPlayPhase_(gfx::PlayPhase()), guiPlayPhase_(gui::PlayPhase()),
        logicPlayPhase_(logic::PlayPhase()) {}

    void PlayPhase::OnInternEnter() {
        CORE_LOGM("Enter Play Phase");
        guiPlayPhase_.EnableInputListening();
    }

    int PlayPhase::OnInternRun() {
        guiPlayPhase_.ProcessInputEvents();
        logicPlayPhase_.OnUpdate();
        graphicsPlayPhase_.RenderScreen();

        return 0;
    }

    void PlayPhase::OnInternExit() {
        CORE_LOGM("Exit Play Phase");
        guiPlayPhase_.DisableInputListening();
    }
}  // namespace game::phases
