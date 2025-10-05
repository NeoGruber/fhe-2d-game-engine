//
// Created by neo on 1/29/25.
//

#include "concrete_logic_phases/InitializePhase.hpp"

#include "core/Constants.hpp"
#include "logic/TurnSystem.hpp"

namespace logic {
    InitializePhase::InitializePhase() : logicFacetSystem_(LogicFacetSystem()) {
        TurnSystem::GetInstance().Initialize(core::constants::TURNS_PER_SECOND);
    }
}  // namespace logic
