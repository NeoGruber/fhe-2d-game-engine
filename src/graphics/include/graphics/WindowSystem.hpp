#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <optional>

#include "SFML/Graphics/Font.hpp"
#include "core/ColorRGB.hpp"
#include "core/core_aabb.h"
#include "core/core_vector.h"
#include "core/rect.hpp"

namespace gfx {
    struct WindowData {
        core::Vector2u size;
        const char* title{};
        int maxFrames{};
        core::ColorRGB color;
    };

    struct DrawingContext {
        int meterToPixels;
        int xAxisFlip;
        int yAxisFlip;
    };

    class WindowSystem {
       public:
        WindowSystem(const WindowSystem&) = delete;
        WindowSystem& operator=(const WindowSystem&) = delete;

        static WindowSystem& Instance() {
            static WindowSystem instance;
            return instance;
        }

       public:
        void Initialize(const WindowData& windowData, const DrawingContext& drawingContext);
        std::optional<sf::Event> PollEvent();
        void Close();

       public:
        void DrawRectangle(const core::Rectf& rect, const core::ColorRGB& color);
        void DrawText(const std::string& text, const sf::Font& font, unsigned int size, const core::Vector2f& position,
                      core::ColorRGB color);
        void DrawAABBOutline(const core::AABB2Float& aabb, const core::ColorRGB& color);

       public:
        void ClearScreen();
        void Display();

       public:
        void SetCameraPosition(const core::Vector2f& position);
        core::Vector2f& GetCameraPosition();
        core::AABB2Float& GetCameraBoundingBox();

        void SetBackgroundColor(const core::ColorRGB& color);
        core::ColorRGB& GetBackgroundColor();

       private:
        sf::RenderWindow window_;
        WindowData windowData_;
        DrawingContext drawingContext_;
        core::ColorRGB backgroundColor_;

       private:
        sf::View camera_;
        core::Vector2f cameraPosition_;
        core::AABB2Float cameraBoundingBox_;

       private:
        WindowSystem() = default;
        ~WindowSystem() = default;
    };

}  // namespace gfx
