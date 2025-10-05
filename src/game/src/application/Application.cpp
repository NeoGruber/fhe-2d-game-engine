//
// Created by neo on 1/4/25.
//

#include <input_events/InputEventData.hpp>
#include <iostream>

#include "graphics/WindowSystem.hpp"
#include "input_events/InputEventSystem.hpp"
#include "phases/InitializePhase.hpp"
#include "phases/PhaseManager.hpp"

namespace {
    class Application {
       public:
        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
        Application(Application&&) = delete;
        Application& operator=(Application&&) = delete;

        static Application& getInstance() {
            static Application instance;
            return instance;
        }

        static void Startup();
        void Run();
        void Shutdown();

       private:
        Application();

        bool RunPhases();
    };

    Application::Application() = default;

    void Application::Startup() { ChangePhase(game::phases::InitializePhase::GetInstance()); }

    void Application::Run() {
        for (;;) {
            if (const std::optional event = gfx::WindowSystem::Instance().PollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    break;  // close game clean
                };

                auto* eventData = new data::InputEventData(event);
                data::InputEventSystem::Instance().AddEvent(eventData);
            } else {
                if (RunPhases()) {
                    break;
                }
            }
        }
    }

    void Application::Shutdown() { gfx::WindowSystem::Instance().Close(); }

    bool Application::RunPhases() { return game::phases::Run() == -1; }
}  // namespace

namespace game::application {
    void Startup() { Application::getInstance().Startup(); }

    void Run() { Application::getInstance().Run(); }

    void Shutdown() { Application::getInstance().Shutdown(); }
}  // namespace game::application
