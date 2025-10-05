//
// Created by neo on 3/24/25.
//

#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <unordered_map>

namespace gfx {
    class FontManager {
       public:
        static FontManager& GetInstance();

        bool LoadFont(const std::string& name, const std::string& filePath);
        sf::Font* GetFont(const std::string& name);

        void SetDefaultFont(const std::string& name);
        sf::Font* GetDefaultFont();

       private:
        FontManager() = default;
        ~FontManager() = default;

        FontManager(const FontManager&) = delete;
        FontManager& operator=(const FontManager&) = delete;

        std::unordered_map<std::string, std::unique_ptr<sf::Font>> fonts_;
        std::string defaultFontName_;
    };
}  // namespace gfx
