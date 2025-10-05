//
// Created by neo on 3/22/25.
//

#pragma once

#include "../logic/BaseLogicFacet.hpp"
#include "concrete_entities/PlayerEntity.hpp"
#include "logic/CommandListener.hpp"

namespace logic {
    class PlayerLogicFacet final : public BaseLogicFacet, CommandListener {
       public:
        explicit PlayerLogicFacet(data::PlayerEntity& playerEntity);
        ~PlayerLogicFacet() override;

       protected:
        void ProcessTurnInternal() override;

        void OnCommandInternal(data::InputEventData* commandData) override;

       private:
        void ResolveCollisions(core::Vector2f& position, core::Vector2f& velocity);

       private:
        data::PlayerEntity& playerEntity_;
        bool isADown_;
        bool isDDown_;
        bool isSDown_;
        bool wantsToJump_;
    };
}  // namespace logic
