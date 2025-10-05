//
// Created by neo on 3/30/25.
//

#include "data/MetaEntitySystem.hpp"

#include <iostream>
#include <tinyxml2.h>

#include "concrete_entities//EnvironmentEntity.hpp"
#include "concrete_entities/PlayerEntity.hpp"
#include "core/core_log.h"
#include "data/EntityCategory.hpp"

using namespace tinyxml2;

namespace data {
    MetaEntitySystem& MetaEntitySystem::Instance() {
        static MetaEntitySystem instance;
        return instance;
    }

    static EntityCategory ParseCategory(const std::string& value) {
        if (value == "Player") return EntityCategory::kPlayer;
        if (value == "Environment") return EntityCategory::kEnvironment;
        return EntityCategory::kUndefined;
    }

    bool MetaEntitySystem::LoadFromFile(const std::string& filepath) {
        CORE_LOG("start loading entities from file %s", filepath);
        XMLDocument doc;
        if (doc.LoadFile(filepath.c_str()) != XML_SUCCESS) {
            std::cerr << "Failed to load entity types from file: " << filepath << "\n";
            return false;
        }

        XMLElement* root = doc.FirstChildElement("EntityTypes");
        if (!root) {
            std::cerr << "Missing <EntityTypes> root element\n";
            return false;
        }

        for (XMLElement* elem = root->FirstChildElement("EntityType"); elem;
             elem = elem->NextSiblingElement("EntityType")) {
            const char* nameAttr = elem->Attribute("name");
            if (!nameAttr) continue;

            CORE_LOG("Loading entity type %s", nameAttr);

            std::string name = nameAttr;

            const char* categoryText = elem->FirstChildElement("Category")->GetText();
            EntityCategory category = ParseCategory(categoryText ? categoryText : "");

            XMLElement* sizeElem = elem->FirstChildElement("Size");
            core::Vector2f size(sizeElem->FloatAttribute("x"), sizeElem->FloatAttribute("y"));

            XMLElement* colorElem = elem->FirstChildElement("Color");
            core::ColorRGB color(colorElem->IntAttribute("r"), colorElem->IntAttribute("g"),
                                 colorElem->IntAttribute("b"));

            // Fixed origin position (0,0) for all stored templates
            core::Vector2f position(0.0f, 0.0f);

            std::unique_ptr<Entity> entity;

            if (category == EntityCategory::kPlayer) {
                entity = std::make_unique<PlayerEntity>(category, position, size, color);
            } else if (category == EntityCategory::kEnvironment) {
                entity = std::make_unique<EnvironmentEntity>(category, position, size, color);
            }

            if (entity) {
                core::AABB2Float aabb(position, position + size);
                entity->SetAABB(aabb);
                spawnables_[name] = std::move(entity);
            }
        }

        return true;
    }

    Entity* MetaEntitySystem::Get(const std::string& key) {
        auto it = spawnables_.find(key);
        return it != spawnables_.end() ? it->second.get() : nullptr;
    }

    const Entity* MetaEntitySystem::Get(const std::string& key) const {
        auto it = spawnables_.find(key);
        return it != spawnables_.end() ? it->second.get() : nullptr;
    }

    bool MetaEntitySystem::Has(const std::string& key) const { return spawnables_.find(key) != spawnables_.end(); }

    void MetaEntitySystem::Clear() { spawnables_.clear(); }
}  // namespace data
