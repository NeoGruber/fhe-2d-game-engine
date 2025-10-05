//
// Created by neo on 3/22/25.
//

#pragma once

namespace logic {
    class BaseLogicFacet {
       public:
        BaseLogicFacet() = default;
        virtual ~BaseLogicFacet() = default;

       public:
        void ProcessTurn();

       protected:
        virtual void ProcessTurnInternal() = 0;
    };
}  // namespace logic
