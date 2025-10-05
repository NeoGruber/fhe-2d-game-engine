//
// Created by neo on 1/29/25.
//

#include "concrete_data_phases/LoadPhase.hpp"

namespace data {
    LoadPhase::LoadPhase() : mapLoader_(MapLoader()) {}

    void LoadPhase::LoadMap() { mapLoader_.LoadMapFile("assets/data/Map.xml"); }
}  // namespace data
