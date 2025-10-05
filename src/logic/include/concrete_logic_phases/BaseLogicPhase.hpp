//
// Created by neo on 3/23/25.
//

#pragma once

namespace logic {
    class BaseLogicPhase {
       public:
        virtual ~BaseLogicPhase() = default;

        void OnUpdate();

       protected:
        virtual void OnTurnInternal() = 0;
    };
}  // namespace logic
