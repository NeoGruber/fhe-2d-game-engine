//
// Created by neo on 1/29/25.
//

#pragma once

#include "graphics/GraphicsFacetSystem.hpp"

namespace gfx {
    class InitializePhase {
       public:
        InitializePhase();

        void InitializeWindowSystem();

       private:
        GraphicsFacetSystem graphicsFacetSystem_;
    };
}  // namespace gfx
