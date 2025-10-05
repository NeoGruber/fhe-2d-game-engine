//
// Created by neo on 3/17/25.
//

#pragma once

#include <SFML/Window/Event.hpp>
#include <optional>

namespace data {
    class InputEventData {
       public:
        explicit InputEventData(std::optional<sf::Event> event) : event_(event) {}

        [[nodiscard]] std::optional<sf::Event> GetEvent() const { return event_; }

       private:
        std::optional<sf::Event> event_;
    };
}  // namespace data
