//
// Created by neo on 1/29/25.
//

#include "concrete_gui_phases/PlayPhase.hpp"

#include "input_events/InputEventSystem.hpp"
#include "logic/CommandSystem.hpp"
#include "phases/PhaseManager.hpp"

namespace gui {
    PlayPhase::PlayPhase() {}

    void PlayPhase::EnableInputListening() { data::InputEventSystem::Instance().RegisterListener(this); }

    void PlayPhase::DisableInputListening() { data::InputEventSystem::Instance().UnregisterListener(this); }

    void PlayPhase::RenderGui() {}

    void PlayPhase::ProcessInputEvents() { data::InputEventSystem::Instance().ProcessEvents(); }

    void PlayPhase::OnInputEventInternal(data::InputEventData* eventData) {
        if (!eventData || !eventData->GetEvent().has_value()) return;

        const sf::Event& event = eventData->GetEvent().value();

        if (event.is<sf::Event::KeyPressed>()) {
            const auto* keyEvent = event.getIf<sf::Event::KeyPressed>();
            if (!keyEvent) return;

            if (keyEvent->code == sf::Keyboard::Key::Escape) {
                game::phases::ChangeToUnloadPhase();
            }
        }

        logic::CommandSystem::Instance().AddCommand(eventData);
    }
}  // namespace gui
