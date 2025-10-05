//
// Created by neo on 1/29/25.
//

#pragma once
#include <input_events/InputEventListener.hpp>

namespace gui {
    class PlayPhase : public data::InputEventListener {
       public:
        PlayPhase();

       public:
        void EnableInputListening();
        void DisableInputListening();
        void RenderGui();
        void ProcessInputEvents();

       protected:
        void OnInputEventInternal(data::InputEventData* eventData) override;
    };
}  // namespace gui
