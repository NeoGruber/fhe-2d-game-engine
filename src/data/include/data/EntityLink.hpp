#pragma once

namespace data {
    class Entity;
}

namespace data {
    class EntityLink {
       public:
        static Entity& GetEntity(EntityLink& link, const EntityLink Entity::* member);
        static const Entity& GetEntity(const EntityLink& link, const EntityLink Entity::* member);

       public:
        EntityLink();
        EntityLink& operator=(const EntityLink&) = delete;

       public:
        void Link(EntityLink* next_link);
        void Unlink();

        [[nodiscard]] bool IsLinked() const;

       public:
        Entity& GetEntity();
        [[nodiscard]] const Entity& GetEntity() const;

       public:
        void SetNext(EntityLink* link);
        [[nodiscard]] EntityLink* GetNext();

        void SetPrevious(EntityLink* link);
        [[nodiscard]] EntityLink* GetPrevious();

       private:
        EntityLink* next_;
        EntityLink* previous_;
        friend class EntityList;
    };
}  // namespace data
