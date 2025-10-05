//
// Created by neo on 1/29/25.
//

#include "concrete_gui_phases/MenuPhase.hpp"

#include "graphics/WindowSystem.hpp"
#include "input_events/InputEventSystem.hpp"

namespace gui {
    MenuPhase::MenuPhase() : menuGuiSystem_(MenuGuiSystem()) {}

    void MenuPhase::EnableInputListening() { data::InputEventSystem::Instance().RegisterListener(this); }

    void MenuPhase::DisableInputListening() { data::InputEventSystem::Instance().UnregisterListener(this); }

    void MenuPhase::ProcessInputs() { data::InputEventSystem::Instance().ProcessEvents(); }

    void MenuPhase::RenderGui() {
        gfx::WindowSystem::Instance().ClearScreen();
        menuGuiSystem_.RenderGui();
        gfx::WindowSystem::Instance().Display();
    }

    void MenuPhase::OnInputEventInternal(data::InputEventData* eventData) {
        if (!eventData || !eventData->GetEvent().has_value()) return;

        const sf::Event& event = eventData->GetEvent().value();

        if (event.is<sf::Event::KeyPressed>()) {
            const auto* keyEvent = event.getIf<sf::Event::KeyPressed>();
            if (!keyEvent) return;

            switch (keyEvent->code) {
                case sf::Keyboard::Key::W:
                    menuGuiSystem_.OnMenuUp();
                    break;
                case sf::Keyboard::Key::S:
                    menuGuiSystem_.OnMenuDown();
                    break;
                case sf::Keyboard::Key::Up:
                    menuGuiSystem_.OnMenuUp();
                    break;
                case sf::Keyboard::Key::Down:
                    menuGuiSystem_.OnMenuDown();
                    break;
                case sf::Keyboard::Key::Enter:
                    menuGuiSystem_.OnSelect();
                default:
                    break;
            }
        }
    }

}  // namespace gui
