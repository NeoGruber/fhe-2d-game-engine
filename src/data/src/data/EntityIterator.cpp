#include "data/EntityIterator.hpp"

#include <assert.h>

#include "data/EntityLink.hpp"

namespace data {
    EntityIterator::EntityIterator() : link_(nullptr) {}

    EntityIterator::EntityIterator(const EntityIterator& other) : link_(other.link_) {}

    EntityIterator::EntityIterator(EntityLink* link) : link_(link) {}

    Entity& EntityIterator::operator*() const {
        assert(link_ != nullptr);

        return link_->GetEntity();
    }

    Entity* EntityIterator::operator->() const {
        assert(link_ != nullptr);

        return &link_->GetEntity();
    }

    bool EntityIterator::operator==(const EntityIterator& other) const { return link_ == other.link_; }
}  // namespace data
