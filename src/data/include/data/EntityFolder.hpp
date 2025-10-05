#pragma once

#include "data/EntityList.hpp"

namespace data {
    class Entity;
    class Sector;
}  // namespace data

namespace data {
    class EntityFolder {
       public:
        EntityFolder();
        explicit EntityFolder(Sector* owner);

       public:
        void AddEntity(Entity& entity);
        void RemoveEntity(Entity& entity);
        EntityList* GetEntities();

       private:
        Sector* owner_;
        EntityList* entities_;
    };
}  // namespace data
