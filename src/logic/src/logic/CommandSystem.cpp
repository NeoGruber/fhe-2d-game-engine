//
// Created by neo on 4/1/25.
//


#include "logic/CommandSystem.hpp"

#include <algorithm>
#include <vector>

#include "core/core_log.h"
#include "logic/CommandListener.hpp"

namespace logic {
    CommandSystem& CommandSystem::Instance() {
        static CommandSystem instance;
        return instance;
    }

    void CommandSystem::AddCommand(data::InputEventData* commandData) {
        if (!commandData) return;
        commandStack_.push(commandData);
    }

    void CommandSystem::ProcessCommands() {
        std::vector validListeners(listeners_.begin(), listeners_.end());

        while (!commandStack_.IsEmpty()) {
            data::InputEventData* commandData = commandStack_.pop();
            for (CommandListener* listener: validListeners) {
                if (std::ranges::find(listeners_, listener) != listeners_.end()) {
                    listener->OnCommand(commandData);
                }
            }
        }
    }

    void CommandSystem::RegisterListener(CommandListener* listener) {
        if (!listener) return;

        auto it = std::ranges::find(listeners_, listener);
        if (it == listeners_.end()) {
            listeners_.push_back(listener);
        } else {
            CORE_LOGM("Command listener already registered.");
        }
    }

    void CommandSystem::UnregisterListener(const CommandListener* listener) {
        if (!listener) return;

        auto it = std::ranges::find(listeners_, listener);
        if (it != listeners_.end()) {
            listeners_.erase(it);
            CORE_LOGM("Command listener unregistered.");
        } else {
            CORE_LOGM("Command listener not found.");
        }
    }

}  // namespace logic
