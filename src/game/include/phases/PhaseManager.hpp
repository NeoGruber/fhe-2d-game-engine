//
// Created by neo on 1/4/25.
//

#pragma once

#include "Phase.hpp"

namespace game::phases {
    int Run();
    void ChangePhase(Phase& newPhase);
    // Ich hatte einen Linker error der mir mehr schmerzen bereitet hat als diese notlösung.
    void ChangeToUnloadPhase();
    void PushPhase(Phase& newPhase);
    void PopPhase();
}  // namespace game::phases
