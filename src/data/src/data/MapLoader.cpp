//
// Created by neo on 3/30/25.
//

#include "data/MapLoader.hpp"

#include <iostream>
#include <tinyxml2.h>

#include "core/core_vector.h"
#include "data/EntitySystem.hpp"
#include "data/MetaEntitySystem.hpp"

namespace data {

    bool MapLoader::LoadMapFile(const std::string& filepath) {
        using namespace tinyxml2;

        XMLDocument doc;
        if (doc.LoadFile(filepath.c_str()) != XML_SUCCESS) {
            std::cerr << "[MapLoader] Failed to load file: " << filepath << "\n";
            return false;
        }

        XMLElement* root = doc.FirstChildElement("Map");
        if (!root) {
            std::cerr << "[MapLoader] Missing <Map> root node.\n";
            return false;
        }

        for (XMLElement* instance = root->FirstChildElement("EntityInstance"); instance != nullptr;
             instance = instance->NextSiblingElement("EntityInstance")) {
            const char* name = instance->Attribute("name");
            if (!name) {
                std::cerr << "[MapLoader] EntityInstance missing 'name' attribute.\n";
                continue;
            }

            float x = instance->FloatAttribute("x");
            float y = instance->FloatAttribute("y");

            core::Vector2f position(x, y);

            // Check if this type exists in the MetaEntitySystem first
            if (!MetaEntitySystem::Instance().Has(name)) {
                std::cerr << "[MapLoader] Unknown entity type: " << name << "\n";
                continue;
            }

            // Use the EntitySystem to spawn the actual entity
            EntitySystem::Instance().SpawnEntity(name, position);
        }
        return true;
    }
}  // namespace data
