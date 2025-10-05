//
// Created by neo on 1/4/25.
//

#include "phases/UnloadPhase.hpp"

#include "core/core_log.h"
#include "data/EntitySystem.hpp"
#include "phases/MenuPhase.hpp"
#include "phases/PhaseManager.hpp"

namespace game::phases {
    UnloadPhase::UnloadPhase() = default;

    void UnloadPhase::OnInternEnter() {
        CORE_LOG("UnloadPhase::OnInternEnter");
        data::EntitySystem::Instance().ClearAllEntities();
        ChangePhase(MenuPhase::GetInstance());
    }
    int UnloadPhase::OnInternRun() { return 1; }

    void UnloadPhase::OnInternExit() { CORE_LOG("UnloadPhase::OnInternExit"); }
}  // namespace game::phases
