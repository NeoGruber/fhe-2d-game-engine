//
// Created by neo on 4/1/25.
//


#pragma once

#include <list>

#include "data/Stack.hpp"
#include "input_events/InputEventData.hpp"

namespace logic {
    class CommandListener;
    class CommandSystem {
       public:
        CommandSystem(const CommandSystem&) = delete;
        CommandSystem& operator=(const CommandSystem&) = delete;

        static CommandSystem& Instance();

        void AddCommand(data::InputEventData* commandData);
        void ProcessCommands();

        void RegisterListener(CommandListener* listener);
        void UnregisterListener(const CommandListener* listener);

       private:
        CommandSystem() = default;
        ~CommandSystem() = default;

        std::list<CommandListener*> listeners_;
        data::Stack<data::InputEventData*, 2024> commandStack_;
    };

}  // namespace logic
