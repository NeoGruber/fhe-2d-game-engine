//
// Created by neo on 1/29/25.
//

#pragma once
#include "../logic/LogicFacetSystem.hpp"

namespace logic {
    class InitializePhase {
       public:
        InitializePhase();

       private:
        LogicFacetSystem logicFacetSystem_;
    };
}  // namespace logic
