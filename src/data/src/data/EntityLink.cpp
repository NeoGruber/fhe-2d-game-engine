#include "data/EntityLink.hpp"

#include <iostream>

#include "data/Entity.hpp"

namespace data {
    Entity& EntityLink::GetEntity(EntityLink& link, const EntityLink Entity::* member) {
        return *(reinterpret_cast<Entity*>(reinterpret_cast<char*>(&link) -
                                           reinterpret_cast<std::ptrdiff_t>(&(reinterpret_cast<Entity*>(0)->*member))));
    }

    const Entity& EntityLink::GetEntity(const EntityLink& link, const EntityLink Entity::* member) {
        return *(reinterpret_cast<const Entity*>(
                reinterpret_cast<const char*>(&link) -
                reinterpret_cast<std::ptrdiff_t>(&(reinterpret_cast<Entity*>(0)->*member))));
    }
}  // namespace data

namespace data {
    EntityLink::EntityLink() : next_(this), previous_(this) {}

    void EntityLink::Link(EntityLink* next_link) {
        next_ = next_link;
        previous_ = next_link->previous_;

        next_link->previous_->next_ = this;
        next_link->previous_ = this;
    }


    void EntityLink::Unlink() {
        previous_->next_ = next_;
        next_->previous_ = previous_;

        next_ = this;
        previous_ = this;
    }

    bool EntityLink::IsLinked() const { return next_ != next_->next_; }

    Entity& EntityLink::GetEntity() { return GetEntity(*this, &Entity::link_); }

    const Entity& EntityLink::GetEntity() const { return GetEntity(*this, &Entity::link_); }

    void EntityLink::SetNext(EntityLink* link) { next_ = link; }

    EntityLink* EntityLink::GetNext() { return next_; }

    void EntityLink::SetPrevious(EntityLink* link) { previous_ = link; }

    EntityLink* EntityLink::GetPrevious() { return previous_; }
}  // namespace data
