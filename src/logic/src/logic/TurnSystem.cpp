//
// Created by neo on 3/23/25.
//

#include "logic/TurnSystem.hpp"

#include <iostream>

#include "core/core_log.h"
#include "core/core_time.h"

namespace logic {
    TurnSystem& TurnSystem::GetInstance() {
        static TurnSystem instance;
        return instance;
    }

    TurnSystem::TurnSystem() :
        accumulatedTime_(0.0), turnInterval_(1.0 / 60.0), turnsPerSecond_(60), turnCount_(0), isInitialized_(false) {}

    void TurnSystem::Initialize(const std::size_t turnsPerSecond) {
        if (isInitialized_) return;

        CORE_LOG("Turn System is initialized with %d turns", turnsPerSecond_);

        turnsPerSecond_ = turnsPerSecond;
        turnInterval_ = 1.0 / static_cast<double>(turnsPerSecond);
        accumulatedTime_ = 0.0;
        turnCount_ = 0;

        core::time::Reset();  // Reset internal clock
        isInitialized_ = true;
    }

    void TurnSystem::Shutdown() { isInitialized_ = false; }

    void TurnSystem::Update() {
        if (!isInitialized_) return;

        core::time::OnFrame();  // Drive the internal core clock

        // Get smoothed delta time for the frame
        const double deltaTime = core::time::GetDurationOfFrame();

        // Accumulate time toward the next logic update
        accumulatedTime_ += deltaTime;
    }

    bool TurnSystem::ShouldProcessTurn() {
        if (accumulatedTime_ >= turnInterval_) {
            accumulatedTime_ -= turnInterval_;
            ++turnCount_;
            return true;
        }
        return false;
    }

    std::size_t TurnSystem::GetTurnCount() const { return turnCount_; }
}  // namespace logic
