//
// Created by neo on 1/4/25.
//

#pragma once

#include "Phase.hpp"

namespace game::phases {
    class UnloadPhase final : public Phase {
       public:
        [[nodiscard]] Type GetPhaseType() const override { return Unload; }

        static UnloadPhase& GetInstance() {
            static UnloadPhase instance;
            return instance;
        }

       protected:
        void OnInternEnter() override;
        int OnInternRun() override;
        void OnInternExit() override;

       private:
        UnloadPhase();
        ~UnloadPhase() override = default;

        UnloadPhase(const UnloadPhase&) = delete;
        UnloadPhase& operator=(const UnloadPhase&) = delete;
        UnloadPhase(UnloadPhase&&) = delete;
        UnloadPhase& operator=(UnloadPhase&&) = delete;
    };
}  // namespace game::phases
