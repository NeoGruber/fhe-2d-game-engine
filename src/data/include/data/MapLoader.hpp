//
// Created by neo on 3/30/25.
//

#pragma once

#include <string>

namespace data {

    class MapLoader {
    public:
        MapLoader() = default;
        ~MapLoader() = default;

        bool LoadMapFile(const std::string& filepath);
    };

}  // namespace data
