//
// Created by neo on 3/22/25.
//

#pragma once

#include "concrete_entities/EnvironmentEntity.hpp"
#include "logic/BaseLogicFacet.hpp"

namespace logic {
    class EnvironmentLogicFacet final : public BaseLogicFacet {
       public:
        explicit EnvironmentLogicFacet(data::EnvironmentEntity& environmentEntity);

       protected:
        void ProcessTurnInternal() override;

       private:
        data::EnvironmentEntity environmentEntity_;
    };
}  // namespace logic
