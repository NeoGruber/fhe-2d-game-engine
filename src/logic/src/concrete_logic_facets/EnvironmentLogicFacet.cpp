//
// Created by neo on 3/22/25.
//

#include "concrete_logic_facets/EnvironmentLogicFacet.hpp"

namespace logic {

    EnvironmentLogicFacet::EnvironmentLogicFacet(data::EnvironmentEntity& environmentEntity) :
        environmentEntity_(environmentEntity) {}

    void EnvironmentLogicFacet::ProcessTurnInternal() {}
}  // namespace logic
