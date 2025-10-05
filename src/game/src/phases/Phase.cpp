//
// Created by neo on 1/4/25.
//


#include "phases/Phase.hpp"

#include "input_events/InputEventSystem.hpp"

namespace game::phases {
    void Phase::OnEnter() { OnInternEnter(); }

    int Phase::OnRun() { return OnInternRun(); }

    void Phase::OnExit() { OnInternExit(); }
}  // namespace game::phases
