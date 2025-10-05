//
// Created by neo on 3/24/25.
//

#include "graphics/FontManager.hpp"

#include <iostream>

namespace gfx {
    FontManager& FontManager::GetInstance() {
        static FontManager instance;
        return instance;
    }

    bool FontManager::LoadFont(const std::string& name, const std::string& filePath) {
        if (fonts_.contains(name)) {
            return true;  // Already loaded
        }

        auto font = std::make_unique<sf::Font>();
        if (!font->openFromFile(filePath)) {  // ✅ SFML 3: openFromFile
            std::cerr << "FontManager: Failed to load font '" << name << "' from '" << filePath << "'\n";
            return false;
        }

        fonts_.emplace(name, std::move(font));
        return true;
    }

    sf::Font* FontManager::GetFont(const std::string& name) {
        auto it = fonts_.find(name);
        if (it != fonts_.end()) {
            return it->second.get();
        }

        std::cerr << "FontManager: Font '" << name << "' not found!\n";
        return nullptr;
    }

    void FontManager::SetDefaultFont(const std::string& name) { defaultFontName_ = name; }

    sf::Font* FontManager::GetDefaultFont() { return GetFont(defaultFontName_); }

}  // namespace gfx
