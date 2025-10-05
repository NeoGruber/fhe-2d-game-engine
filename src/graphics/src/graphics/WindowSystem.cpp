#include "graphics/WindowSystem.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>

#include "core/core_aabb.h"
#include "core/core_log.h"

namespace gfx {

    void WindowSystem::Initialize(const WindowData& windowData, const DrawingContext& drawingContext) {
        window_ = sf::RenderWindow(sf::VideoMode({windowData.size[0], windowData.size[1]}), windowData.title);
        window_.setFramerateLimit(windowData.maxFrames);
        window_.clear(sf::Color(windowData.color.r, windowData.color.g, windowData.color.b));
        windowData_ = windowData;
        drawingContext_ = drawingContext;

        const sf::Vector2f center(0.f, 0.f);
        const sf::Vector2f size(windowData.size[0], windowData.size[1]);

        camera_ = sf::View(center, size);
        window_.setView(camera_);
    }

    void WindowSystem::Close() { window_.close(); }

    std::optional<sf::Event> WindowSystem::PollEvent() { return window_.pollEvent(); }

    void WindowSystem::ClearScreen() {
        window_.clear(sf::Color(windowData_.color.r, windowData_.color.g, windowData_.color.b));
    }

    void WindowSystem::SetCameraPosition(const core::Vector2f& position) {
        const auto meterToPixels = static_cast<float>(drawingContext_.meterToPixels);

        cameraPosition_ = position;

        camera_.setCenter(sf::Vector2f(
                drawingContext_.xAxisFlip == -1 ? -(position[0] * meterToPixels) : position[0] * meterToPixels,
                drawingContext_.yAxisFlip == -1 ? -(position[1] * meterToPixels) : position[1] * meterToPixels));

        const float halfCameraWidth =
                static_cast<float>(windowData_.size[0]) / 2.f / static_cast<float>(drawingContext_.meterToPixels);

        const float halfCameraHeight =
                static_cast<float>(windowData_.size[1]) / 2.f / static_cast<float>(drawingContext_.meterToPixels);

        cameraBoundingBox_[0][0] = position[0] - halfCameraWidth;
        cameraBoundingBox_[0][1] = position[1] - halfCameraHeight;

        cameraBoundingBox_[1][0] = position[0] + halfCameraWidth;
        cameraBoundingBox_[1][1] = position[1] + halfCameraHeight;

        window_.setView(camera_);
    }

    core::Vector2f& WindowSystem::GetCameraPosition() { return cameraPosition_; }

    core::AABB2Float& WindowSystem::GetCameraBoundingBox() { return cameraBoundingBox_; }

    void WindowSystem::Display() { window_.display(); }

    void WindowSystem::SetBackgroundColor(const core::ColorRGB& color) { backgroundColor_ = color; }

    core::ColorRGB& WindowSystem::GetBackgroundColor() { return backgroundColor_; }

    void WindowSystem::DrawRectangle(const core::Rectf& rect, const core::ColorRGB& color) {
        const sf::Color sfColor(color.r, color.g, color.b);
        const auto meterToPixels = static_cast<float>(drawingContext_.meterToPixels);

        sf::RectangleShape rectangle(sf::Vector2f(rect.w * meterToPixels, rect.h * meterToPixels));

        const float adjustedX = drawingContext_.xAxisFlip == -1 ? -(rect.x * meterToPixels) - rectangle.getSize().x
                                                                : rect.x * meterToPixels;

        const float adjustedY = drawingContext_.yAxisFlip == -1 ? -(rect.y * meterToPixels) - rectangle.getSize().y
                                                                : rect.y * meterToPixels;

        rectangle.setPosition(sf::Vector2f(adjustedX, adjustedY));
        rectangle.setFillColor(sfColor);
        window_.draw(rectangle);
    }

    void WindowSystem::DrawText(const std::string& text, const sf::Font& font, const unsigned int size,
                                const core::Vector2f& position, const core::ColorRGB color) {
        sf::Text sfText(font);
        sfText.setString(text);
        sfText.setCharacterSize(size);
        sfText.setFillColor(sf::Color(color.r, color.g, color.b));

        // Draw in screen space at top-left corner
        sfText.setPosition(sf::Vector2f(position[0], position[1]));

        // Use default view to bypass camera transform
        const auto currentView = window_.getView();
        window_.setView(window_.getDefaultView());

        window_.draw(sfText);

        // Restore camera view
        window_.setView(currentView);
    }


    void WindowSystem::DrawAABBOutline(const core::AABB2Float& aabb, const core::ColorRGB& color) {
        const sf::Color sfColor(color.r, color.g, color.b);
        const auto meterToPixels = static_cast<float>(drawingContext_.meterToPixels);

        // Calculate the rectangle's position and size
        const float xMin = aabb.GetMin()[0] * meterToPixels;
        const float yMin = aabb.GetMin()[1] * meterToPixels;
        const float xMax = aabb.GetMax()[0] * meterToPixels;
        const float yMax = aabb.GetMax()[1] * meterToPixels;

        const float adjustedXMin = drawingContext_.xAxisFlip == -1 ? -xMax : xMin;
        const float adjustedYMin = drawingContext_.yAxisFlip == -1 ? -yMax : yMin;
        const float adjustedXMax = drawingContext_.xAxisFlip == -1 ? -xMin : xMax;
        const float adjustedYMax = drawingContext_.yAxisFlip == -1 ? -yMin : yMax;

        // Create four lines to form the outline
        const sf::Vertex lines[] = {sf::Vertex(sf::Vector2f(adjustedXMin, adjustedYMin), sfColor),
                                    sf::Vertex(sf::Vector2f(adjustedXMax, adjustedYMin), sfColor),

                                    sf::Vertex(sf::Vector2f(adjustedXMax, adjustedYMin), sfColor),
                                    sf::Vertex(sf::Vector2f(adjustedXMax, adjustedYMax), sfColor),

                                    sf::Vertex(sf::Vector2f(adjustedXMax, adjustedYMax), sfColor),
                                    sf::Vertex(sf::Vector2f(adjustedXMin, adjustedYMax), sfColor),

                                    sf::Vertex(sf::Vector2f(adjustedXMin, adjustedYMax), sfColor),
                                    sf::Vertex(sf::Vector2f(adjustedXMin, adjustedYMin), sfColor)};

        // Draw the lines
        window_.draw(lines, 8, sf::PrimitiveType::Lines);
    }
}  // namespace gfx
