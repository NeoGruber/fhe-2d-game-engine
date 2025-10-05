//
// Created by neo on 1/23/25.
//

#include "events//EventListener.hpp"

namespace gfx {
    class GraphicsFacetSystem final : public data::EventListener {
       public:
        GraphicsFacetSystem();

       private:
        void OnEventFiredInternal(data::BaseEventData* eventData) override;
    };
}  // namespace gfx
