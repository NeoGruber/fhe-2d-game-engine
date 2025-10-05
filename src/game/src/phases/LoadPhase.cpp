//
// Created by neo on 1/4/25.
//

#include "phases/LoadPhase.hpp"

#include <iostream>

#include "concrete_entities/EnvironmentEntity.hpp"
#include "concrete_graphics_phases/PlayPhase.hpp"
#include "core/core_log.h"
#include "data/MetaEntitySystem.hpp"
#include "phases/PhaseManager.hpp"
#include "phases/PlayPhase.hpp"

namespace data {
    class EnvironmentEntity;
}
namespace game::phases {
    LoadPhase::LoadPhase() :
        dataLoadPhase_(data::LoadPhase()), gfxLoadPhase_(gfx::LoadPhase()), guiLoadPhase_(gui::LoadPhase()),
        logicLoadPhase_(logic::LoadPhase()) {}

    void LoadPhase::OnInternEnter() {
        CORE_LOGM("Enter Load Phase");
        dataLoadPhase_.LoadMap();
        ChangePhase(PlayPhase::GetInstance());
    }

    int LoadPhase::OnInternRun() { return 0; }

    void LoadPhase::OnInternExit() { CORE_LOGM("Exit Load Phase"); }
}  // namespace game::phases
