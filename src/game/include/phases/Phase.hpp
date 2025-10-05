//
// Created by neo on 1/4/25.
//

#pragma once

namespace game::phases {
    class Phase {
       public:
        virtual ~Phase() = default;

       public:
        enum Type {
            Finalize,
            Initialize,
            Load,
            MainMenu,
            Play,
            Unload,
            NumberOfTypes,
            Undefined = -1,
        };

        [[nodiscard]] virtual Type GetPhaseType() const = 0;

        void OnEnter();
        int OnRun();
        void OnExit();

       protected:
        virtual void OnInternEnter() = 0;
        virtual int OnInternRun() = 0;
        virtual void OnInternExit() = 0;
    };
}  // namespace game::phases
