#pragma once

namespace data {
    class Entity;
    class EntityLink;
    class EntityList;
}  // namespace data

namespace data {
    class EntityIterator {
       public:
        EntityIterator();
        EntityIterator(const EntityIterator& other);

       public:
        Entity& operator*() const;
        Entity* operator->() const;
        bool operator==(const EntityIterator& other) const;

       private:
        EntityLink* link_;

       private:
        explicit EntityIterator(EntityLink* link);

       private:
        friend class EntityList;
        friend class Map;
    };
}  // namespace data
