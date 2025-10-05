//
// Created by neo on 3/23/25.
//
#pragma once

#include <cstddef>

namespace logic {
    class TurnSystem {
       public:
        static TurnSystem& GetInstance();

        void Initialize(std::size_t turnsPerSecond = 60);
        void Shutdown();

        void Update();  // Call once per frame

        bool ShouldProcessTurn();  // Logic consumer calls this in a loop
        std::size_t GetTurnCount() const;

       private:
        TurnSystem();
        ~TurnSystem() = default;

        TurnSystem(const TurnSystem&) = delete;
        TurnSystem& operator=(const TurnSystem&) = delete;

       private:
        double accumulatedTime_;
        double turnInterval_;
        std::size_t turnsPerSecond_;
        std::size_t turnCount_;
        bool isInitialized_;
    };
}  // namespace logic
