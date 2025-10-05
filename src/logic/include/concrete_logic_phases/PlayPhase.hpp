//
// Created by neo on 1/29/25.
//

#pragma once

#include "BaseLogicPhase.hpp"

namespace logic {
    class PlayPhase final : public BaseLogicPhase {
       protected:
        void OnTurnInternal() override;
    };
}  // namespace logic
