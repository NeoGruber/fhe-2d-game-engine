//
// Created by neo on 1/29/25.
//

#pragma once
#include <input_events/InputEventListener.hpp>

#include "gui/MenuGuiSystem.hpp"

namespace gui {
    class MenuPhase : data::InputEventListener {
       public:
        MenuPhase();

       public:
        void EnableInputListening();
        void DisableInputListening();
        void ProcessInputs();
        void RenderGui();

       protected:
        void OnInputEventInternal(data::InputEventData* eventData) override;

       private:
        MenuGuiSystem menuGuiSystem_;
    };
}  // namespace gui
