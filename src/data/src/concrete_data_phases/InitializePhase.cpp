//
// Created by neo on 1/29/25.
//

#include <string>

#include "../../../../cmake-build-debug/_deps/sfml-src/include/SFML/System/Exception.hpp"
#include "concrete_data_phases/InititalizePhase.hpp"
#include "core/core_log.h"
#include "data/MetaEntitySystem.hpp"

namespace data {
    InitializePhase::InitializePhase() = default;

    void InitializePhase::SetupMetaEntitySystem() {
        if (!MetaEntitySystem::Instance().LoadFromFile("assets/data/EntityTypes.xml")) {
            CORE_LOG("Failed to load entity types from file assets/data/EntityTypes.xml");
            throw sf::Exception("Failed to load entity types from xml file");
        }
    }

}  // namespace data
