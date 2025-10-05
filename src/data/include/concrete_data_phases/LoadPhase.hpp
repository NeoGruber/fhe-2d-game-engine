//
// Created by neo on 1/29/25.
//

#pragma once
#include "data/MapLoader.hpp"

namespace data {
    class LoadPhase {
       public:
        LoadPhase();

       public:
        void LoadMap();

       private:
        MapLoader mapLoader_;
    };
}  // namespace data
