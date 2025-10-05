#pragma once

#include "EntityLink.hpp"
#include "data/EntityIterator.hpp"

namespace data {
    class EntityList {
       public:
        EntityList();
        ~EntityList();

       public:
        void Clear();
        bool IsEmpty();

       public:
        void PushBack(Entity& entity);
        Entity& PopBack();
        void Erase(Entity& entity);

       public:
        EntityIterator& Begin();
        EntityIterator& End();
        void DebugPrint();

       private:
        EntityLink anchor_;
    };
}  // namespace data
