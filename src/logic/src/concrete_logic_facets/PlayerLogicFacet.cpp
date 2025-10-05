//
// Created by neo on 3/22/25.
//

#include "concrete_logic_facets/PlayerLogicFacet.hpp"

#include <SFML/Window/Keyboard.hpp>

#include "data/Map.hpp"

namespace logic {
    PlayerLogicFacet::PlayerLogicFacet(data::PlayerEntity& playerEntity) :
        playerEntity_(playerEntity), isADown_(false), isDDown_(false), isSDown_(false) {}

    PlayerLogicFacet::~PlayerLogicFacet() = default;

    void PlayerLogicFacet::ProcessTurnInternal() {
        core::Vector2f& position = playerEntity_.GetPosition();
        core::Vector2f& velocity = playerEntity_.GetVelocity();

        velocity[0] = static_cast<float>(isDDown_ - isADown_) * playerEntity_.Speed;

        if (wantsToJump_ && playerEntity_.IsOnGround()) {
            velocity[1] = playerEntity_.JumpStrength;
            playerEntity_.SetIsOnGround(false);
            wantsToJump_ = false;
        }

        // 2. Gravity
        if (!playerEntity_.IsOnGround()) {
            velocity[1] += playerEntity_.Gravity * 0.005f;

            if (velocity[1] < playerEntity_.MaxFallSpeed) {
                velocity[1] = playerEntity_.MaxFallSpeed;
            }
        } else {
            velocity[1] = 0;
        }

        ResolveCollisions(position, velocity);

        position += velocity;

        data::Map::Instance().Move(&playerEntity_);
    }


    void PlayerLogicFacet::ResolveCollisions(core::Vector2f& position, core::Vector2f& velocity) {
        using AABB2f = core::CAABB2<float>;

        const float halfWidth = playerEntity_.GetSize()[0] / 2.0f;
        const float height = playerEntity_.GetSize()[1];

        bool touchedGround = false;

        // === VERTICAL COLLISION ===
        core::Vector2f predictedY = position;
        predictedY[1] += velocity[1];

        AABB2f aabbY({predictedY[0] - halfWidth, predictedY[1] - height / 2.0f},
                     {predictedY[0] + halfWidth, predictedY[1] + height / 2.0f});

        auto taskY = data::Map::Instance().CreateTask(aabbY, data::EntityCategory::kEnvironment);

        for (auto it = data::Map::Instance().BeginEntity(taskY); it != data::Map::Instance().EndEntity();
             it = data::Map::Instance().NextEntity(it, taskY)) {
            const auto& collider = it->GetAABB();

            if (!aabbY.Intersects(collider)) continue;

            if (velocity[1] > 0.0f) {
                // Moving up (head hits tile)
                position[1] = collider.GetMin()[1] - height / 2.0f;
                velocity[1] = 0.0f;
            } else if (velocity[1] < 0.0f) {
                // Moving down (feet hit tile)
                position[1] = collider.GetMax()[1] + height / 2.0f;
                velocity[1] = 0.0f;
                playerEntity_.SetIsOnGround(true);
                touchedGround = true;
            }

            break;
        }

        data::Map::Instance().FreeTask(taskY);

        // If no ground collision happened and falling, unset grounded state
        if (!touchedGround && velocity[1] <= 0.0f) {
            playerEntity_.SetIsOnGround(false);
        }

        // === HORIZONTAL COLLISION ===
        core::Vector2f predictedX = position;
        predictedX[0] += velocity[0];

        AABB2f aabbX({predictedX[0] - halfWidth, predictedX[1] - height / 2.0f},
                     {predictedX[0] + halfWidth, predictedX[1] + height / 2.0f});

        auto taskX = data::Map::Instance().CreateTask(aabbX, data::EntityCategory::kEnvironment);

        for (auto it = data::Map::Instance().BeginEntity(taskX); it != data::Map::Instance().EndEntity();
             it = data::Map::Instance().NextEntity(it, taskX)) {
            const auto& collider = it->GetAABB();

            if (!aabbX.Intersects(collider)) continue;

            // ✅ Only handle horizontal collision if there's meaningful vertical overlap
            const float epsilon = 0.01f;

            float topA = aabbX.GetMax()[1];
            float bottomA = aabbX.GetMin()[1];
            float topB = collider.GetMax()[1];
            float bottomB = collider.GetMin()[1];

            float verticalOverlap = std::min(topA, topB) - std::max(bottomA, bottomB);
            if (verticalOverlap < epsilon) continue;  // No meaningful vertical overlap

            if (velocity[0] > 0.0f) {
                // Moving right
                position[0] = collider.GetMin()[0] - halfWidth;
                velocity[0] = 0.0f;
            } else if (velocity[0] < 0.0f) {
                // Moving left
                position[0] = collider.GetMax()[0] + halfWidth;
                velocity[0] = 0.0f;
            }

            break;
        }

        data::Map::Instance().FreeTask(taskX);
    }

    void PlayerLogicFacet::OnCommandInternal(data::InputEventData* commandData) {
        if (!commandData || !commandData->GetEvent().has_value()) return;

        const sf::Event& event = commandData->GetEvent().value();

        if (event.is<sf::Event::KeyPressed>()) {
            const auto* keyEvent = event.getIf<sf::Event::KeyPressed>();
            if (!keyEvent) return;

            switch (keyEvent->code) {
                case sf::Keyboard::Key::A: {
                    isADown_ = true;
                    break;
                }
                case sf::Keyboard::Key::D: {
                    isDDown_ = true;
                    break;
                }
                case sf::Keyboard::Key::S:
                    isSDown_ = true;
                    break;
                case sf::Keyboard::Key::Space:
                    wantsToJump_ = true;
                    break;
                default:;
            }
        }

        if (event.is<sf::Event::KeyReleased>()) {
            const auto* keyEvent = event.getIf<sf::Event::KeyReleased>();
            if (!keyEvent) return;

            switch (keyEvent->code) {
                case sf::Keyboard::Key::A: {
                    isADown_ = false;
                    break;
                }
                case sf::Keyboard::Key::D: {
                    isDDown_ = false;
                    break;
                }
                case sf::Keyboard::Key::S:
                    isSDown_ = false;
                    break;
                case sf::Keyboard::Key::Space:
                    break;
                default:;
            }
        }
    }
}  // namespace logic
