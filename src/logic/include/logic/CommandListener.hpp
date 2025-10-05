//
// Created by neo on 4/1/25.
//

#pragma once

#include "CommandSystem.hpp"
#include "input_events/InputEventData.hpp"

namespace logic {

    class CommandListener {
       public:
        virtual ~CommandListener() { CommandSystem::Instance().UnregisterListener(this); }

        void OnCommand(data::InputEventData* commandData) { OnCommandInternal(commandData); }

       protected:
        CommandListener() { CommandSystem::Instance().RegisterListener(this); }

       protected:
        virtual void OnCommandInternal(data::InputEventData* commandData) = 0;
    };

}  // namespace logic
