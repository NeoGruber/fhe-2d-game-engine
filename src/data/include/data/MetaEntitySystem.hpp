//
// Created by neo on 3/30/25.
//

#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "data/Entity.hpp"

namespace data {
    class MetaEntitySystem {
       public:
        // Singleton access
        static MetaEntitySystem& Instance();

        // Public API
        bool LoadFromFile(const std::string& filepath);

        Entity* Get(const std::string& key);
        const Entity* Get(const std::string& key) const;
        bool Has(const std::string& key) const;

        void Clear();

       private:
        // Internal storage
        std::unordered_map<std::string, std::unique_ptr<Entity>> spawnables_;

        // Singleton mechanics
        MetaEntitySystem() = default;
        ~MetaEntitySystem() = default;

        MetaEntitySystem(const MetaEntitySystem&) = delete;
        MetaEntitySystem& operator=(const MetaEntitySystem&) = delete;

        MetaEntitySystem(MetaEntitySystem&&) = delete;
        MetaEntitySystem& operator=(MetaEntitySystem&&) = delete;
    };
}  // namespace data
