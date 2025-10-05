//
// Created by neo on 1/4/25.
//

#pragma once
#include "Phase.hpp"
#include "concrete_data_phases/PlayPhase.hpp"
#include "concrete_graphics_phases/PlayPhase.hpp"
#include "concrete_gui_phases/PlayPhase.hpp"
#include "concrete_logic_phases/PlayPhase.hpp"
#include "phases/UnloadPhase.hpp"

namespace game::phases {
    class PlayPhase final : public Phase {
       public:
        [[nodiscard]] Type GetPhaseType() const override { return Play; }

        static PlayPhase& GetInstance() {
            static PlayPhase instance;
            return instance;
        }

       protected:
        void OnInternEnter() override;
        int OnInternRun() override;
        void OnInternExit() override;

       private:
        PlayPhase();
        ~PlayPhase() override = default;

        PlayPhase(const PlayPhase&) = delete;
        PlayPhase& operator=(const PlayPhase&) = delete;
        PlayPhase(PlayPhase&&) = delete;
        PlayPhase& operator=(PlayPhase&&) = delete;

       private:
        data::PlayPhase dataPlayPhase_;
        gfx::PlayPhase graphicsPlayPhase_;
        gui::PlayPhase guiPlayPhase_;
        logic::PlayPhase logicPlayPhase_;
    };
}  // namespace game::phases
