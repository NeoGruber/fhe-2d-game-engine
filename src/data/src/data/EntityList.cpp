#include "data/EntityList.hpp"

#include <assert.h>
#include <iostream>

#include "data/Entity.hpp"
#include "data/EntityIterator.hpp"

namespace data {
    EntityList::EntityList() : anchor_(EntityLink()) {}

    EntityList::~EntityList() { Clear(); }

    void EntityList::Clear() {
        while (!IsEmpty()) {
            PopBack();
        }
    }

    bool EntityList::IsEmpty() { return !anchor_.IsLinked(); }

    void EntityList::PushBack(Entity& entity) { entity.link_.Link(&anchor_); }

    Entity& EntityList::PopBack() {
        EntityLink* link = anchor_.GetPrevious();

        assert(link != nullptr);

        link->Unlink();

        return link->GetEntity();
    }

    void EntityList::Erase(Entity& entity) { entity.link_.Unlink(); }

    EntityIterator& EntityList::Begin() { return *new EntityIterator(anchor_.GetNext()); }

    EntityIterator& EntityList::End() { return *new EntityIterator(&anchor_); }

    void EntityList::DebugPrint() {
        EntityLink* current = anchor_.GetNext();
        const EntityLink* anchor = &anchor_;

        while (current != anchor) {
            if (current == nullptr || current->GetNext() == nullptr || current->GetPrevious() == nullptr) {
                std::cerr << "Corrupted pointer detected in DebugPrint!" << std::endl;
                break;
            }

            current = current->GetNext();
        }
    }

}  // namespace data
