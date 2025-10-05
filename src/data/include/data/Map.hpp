#pragma once

#include <array>

#include "EntityCategory.hpp"
#include "EntityIterator.hpp"
#include "MapIteratorTask.hpp"
#include "Sector.hpp"
#include "core/core_aabb.h"
#include "core/core_pool.h"

namespace data {
    class Map {
       public:
        static constexpr int MapSectorSizeX = 10;
        static constexpr int MapSectorSizeY = 10;
        static constexpr int TotalSectors = MapSectorSizeX * MapSectorSizeY;
        static constexpr size_t PoolPageSize = 1024 * 8;

       public:
        static Map& Instance() {
            static Map instance;
            return instance;
        }

        Map(const Map&) = delete;
        Map& operator=(const Map&) = delete;

       public:
        std::array<Sector*, MapSectorSizeX * MapSectorSizeY>& GetSectors();
        [[nodiscard]] Sector* GetSector(int index) const;

       public:
        void Add(Entity* entity) const;
        void Remove(Entity* entity) const;
        void Move(const Entity* entity) const;

       public:
        MapIteratorTask* CreateTask();
        MapIteratorTask* CreateTask(EntityCategory category);
        MapIteratorTask* CreateTask(const core::AABB2Float& aabb);
        MapIteratorTask* CreateTask(const core::AABB2Float& aabb, EntityCategory category);
        void FreeTask(MapIteratorTask* task);

       public:
        EntityIterator& BeginEntity(MapIteratorTask* task);
        EntityIterator& NextEntity(EntityIterator& current, MapIteratorTask* task);
        EntityIterator& EndEntity();

       private:
        EntityIterator& GetBeginEntityByAllEntities(MapIteratorTask* task);
        EntityIterator& GetBeginEntityByCategory(MapIteratorTask* task);
        EntityIterator& GetBeginEntityByAABB(MapIteratorTask* task);
        EntityIterator& GetBeginEntityByCategoryAABB(MapIteratorTask* task);

       private:
        EntityIterator& GetNextEntityByAllEntities(EntityIterator& current, MapIteratorTask* task);
        EntityIterator& GetNextEntityByCategory(EntityIterator& current, MapIteratorTask* task);
        EntityIterator& GetNextEntityByAABB(EntityIterator& current, MapIteratorTask* task);
        EntityIterator& GetNextEntityByCategoryAABB(EntityIterator& current, MapIteratorTask* task);

       private:
        EntityIterator& FindNextEntityByAllEntities(MapIteratorTask* task);
        EntityIterator& FindNextEntityByCategory(MapIteratorTask* task);
        EntityIterator& FindNextEntityByAABB(MapIteratorTask* task);
        EntityIterator& FindNextEntityByCategoryAABB(MapIteratorTask* task);

       private:
        Map();

       private:
        std::array<Sector*, MapSectorSizeX * MapSectorSizeY> sectors_{};
        core::CPool<MapIteratorTask, PoolPageSize> mapIteratorTaskPool_;
    };
}  // namespace data
