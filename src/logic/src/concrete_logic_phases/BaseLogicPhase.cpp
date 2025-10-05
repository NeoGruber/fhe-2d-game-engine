//
// Created by neo on 3/23/25.
//

#include "concrete_logic_phases/BaseLogicPhase.hpp"

#include "logic/TurnSystem.hpp"

namespace logic {
    void BaseLogicPhase::OnUpdate() {
        TurnSystem::GetInstance().Update();

        while (TurnSystem::GetInstance().ShouldProcessTurn()) {
            OnTurnInternal();
        }
    }
}  // namespace logic
