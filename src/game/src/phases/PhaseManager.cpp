//
// Created by neo on 1/4/25.
//

#include <stack>

#include "phases/Phase.hpp"
#include "phases/UnloadPhase.hpp"

namespace game::phases {
    class Phase;
}
namespace {
    class PhaseManager {
       public:
        static PhaseManager& GetInstance() {
            static PhaseManager instance;
            return instance;
        }

        [[nodiscard]] int Run() const;
        void ChangePhase(game::phases::Phase& newPhase);
        void PushPhase(game::phases::Phase& newPhase);
        void PopPhase();

       private:
        PhaseManager() : currentPhase_(nullptr) {}
        ~PhaseManager() = default;

        PhaseManager(const PhaseManager&) = delete;
        PhaseManager& operator=(const PhaseManager&) = delete;
        PhaseManager(PhaseManager&&) = delete;
        PhaseManager& operator=(PhaseManager&&) = delete;

        game::phases::Phase* currentPhase_;
        std::stack<game::phases::Phase*> phaseStack_;
    };

    int PhaseManager::Run() const {
        if (currentPhase_ != nullptr) {
            return currentPhase_->OnRun();
        }

        return -1;
    }

    void PhaseManager::ChangePhase(game::phases::Phase& newPhase) {
        if (currentPhase_ != nullptr) {
            currentPhase_->OnExit();
        }
        currentPhase_ = &newPhase;
        currentPhase_->OnEnter();
    }

    void PhaseManager::PushPhase(game::phases::Phase& newPhase) {
        if (currentPhase_ != nullptr) {
            phaseStack_.push(currentPhase_);
            currentPhase_->OnExit();
        }
        currentPhase_ = &newPhase;
        currentPhase_->OnEnter();
    }

    void PhaseManager::PopPhase() {
        if (!phaseStack_.empty()) {
            currentPhase_->OnExit();
            currentPhase_ = phaseStack_.top();
            phaseStack_.pop();
            currentPhase_->OnEnter();
        } else {
            currentPhase_ = nullptr;  // No more phases to pop
        }
    }
}  // namespace


namespace game::phases {
    int Run() { return PhaseManager::GetInstance().Run(); }
    void ChangePhase(Phase& newPhase) { PhaseManager::GetInstance().ChangePhase(newPhase); }

    // Ich hatte einen Linker error der mir mehr schmerzen bereitet hat als diese notlösung.
    void ChangeToUnloadPhase() { PhaseManager::GetInstance().ChangePhase(UnloadPhase::GetInstance()); }
    void PushPhase(Phase& newPhase) { PhaseManager::GetInstance().PushPhase(newPhase); }
    void PopPhase() { PhaseManager::GetInstance().PopPhase(); }
}  // namespace game::phases
