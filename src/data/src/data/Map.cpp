#include "data/Map.hpp"

#include <iostream>
#include <stdexcept>

#include "core/core_log.h"
#include "data/Entity.hpp"

namespace data {
    Map::Map() {
        int sectorIndex = 0;
        for (int y = 0; y < MapSectorSizeY; y++) {
            for (int x = 0; x < MapSectorSizeX; x++) {
                sectors_[sectorIndex] = new Sector(sectorIndex, x, y);
                sectorIndex++;
            }
        }
    }

    std::array<Sector*, Map::MapSectorSizeX * Map::MapSectorSizeY>& Map::GetSectors() { return sectors_; }

    Sector* Map::GetSector(const int index) const { return sectors_[index]; }

    void Map::Add(Entity* entity) const {
        const int sectorX = static_cast<int>(entity->GetPosition()[0] / Sector::SectorSize);
        const int sectorY = static_cast<int>(entity->GetPosition()[1] / Sector::SectorSize);

        const int sectorIndex = sectorY * MapSectorSizeX + sectorX;
        sectors_[sectorIndex]->AddEntity(*entity);
    }

    void Map::Remove(Entity* entity) const {
        const int sectorX = static_cast<int>(entity->GetPosition()[0] / Sector::SectorSize);
        const int sectorY = static_cast<int>(entity->GetPosition()[1] / Sector::SectorSize);

        const int sectorIndex = sectorY * MapSectorSizeX + sectorX;
        sectors_[sectorIndex]->RemoveEntity(*entity);
    }

    void Map::Move(const Entity* entity) const { }

    MapIteratorTask* Map::CreateTask() {
        MapIteratorTask* task = &mapIteratorTaskPool_.AllocateItem();
        return new (task) MapIteratorTask();
    }

    MapIteratorTask* Map::CreateTask(const EntityCategory category) {
        MapIteratorTask* task = &mapIteratorTaskPool_.AllocateItem();
        return new (task) MapIteratorTask(category);
    }

    MapIteratorTask* Map::CreateTask(const core::AABB2Float& aabb) {
        MapIteratorTask* task = &mapIteratorTaskPool_.AllocateItem();
        return new (task) MapIteratorTask(aabb);
    }

    MapIteratorTask* Map::CreateTask(const core::AABB2Float& aabb, EntityCategory category) {
        MapIteratorTask* task = &mapIteratorTaskPool_.AllocateItem();
        return new (task) MapIteratorTask(category, aabb);
    }

    void Map::FreeTask(MapIteratorTask* task) { mapIteratorTaskPool_.FreeItem(*task); }

    EntityIterator& Map::BeginEntity(MapIteratorTask* task) {
        switch (task->GetTaskType()) {
            case TaskType::kAllEntities:
                return GetBeginEntityByAllEntities(task);
            case TaskType::kCategory:
                return GetBeginEntityByCategory(task);
            case TaskType::kAABB:
                return GetBeginEntityByAABB(task);
            case TaskType::kCategoryAABB:
                return GetBeginEntityByCategoryAABB(task);
            default:
                throw std::invalid_argument("Unknown TaskType");
        }
    }

    EntityIterator& Map::NextEntity(EntityIterator& current, MapIteratorTask* task) {
        switch (task->GetTaskType()) {
            case TaskType::kAllEntities:
                return GetNextEntityByAllEntities(current, task);
            case TaskType::kCategory:
                return GetNextEntityByCategory(current, task);
            case TaskType::kAABB:
                return GetNextEntityByAABB(current, task);
            case TaskType::kCategoryAABB:
                return GetNextEntityByCategoryAABB(current, task);
            default:
                throw std::invalid_argument("Unknown TaskType");
        }
    }

    EntityIterator& Map::EndEntity() { return *new EntityIterator(nullptr); }

    EntityIterator& Map::GetBeginEntityByAllEntities(MapIteratorTask* task) {
        task->SetCurrentSector(0);
        task->SetCurrentFolder(0);

        return FindNextEntityByAllEntities(task);
    }

    EntityIterator& Map::GetBeginEntityByCategory(MapIteratorTask* task) {
        task->SetCurrentSector(0);
        task->SetCurrentFolder(0);

        return FindNextEntityByCategory(task);
    }

    EntityIterator& Map::GetBeginEntityByAABB(MapIteratorTask* task) {
        task->SetCurrentSectorAABB(0);
        task->SetCurrentFolderAABB(0);

        std::vector<Sector*> sectors;
        // todo: fix this by the normal method.
        for (int i = 0; i < TotalSectors; i++) {
            Sector* sector = sectors_[i];
            if (task->GetAABB().Intersects(sector->GetOuterAABB())) {
                sectors.push_back(sector);
            }
        }

        if (sectors.empty()) {
            return EndEntity();
        }

        task->SetSectorsInAABB(sectors);

        return FindNextEntityByAABB(task);
    }

    EntityIterator& Map::GetBeginEntityByCategoryAABB(MapIteratorTask* task) {
        task->SetCurrentSectorAABB(0);
        const core::AABB2Float& aabb = task->GetAABB();

        std::vector<Sector*> sectors;

        for (int i = 0; i < TotalSectors; i++) {
            Sector* sector = sectors_[i];
            if (aabb.Intersects(sector->GetOuterAABB())) {
                sectors.push_back(sector);
            }
        }

        if (sectors.empty()) {
            return EndEntity();
        }

        task->SetSectorsInAABB(sectors);

        return FindNextEntityByCategoryAABB(task);
    }

    EntityIterator& Map::GetNextEntityByAllEntities(EntityIterator& current, MapIteratorTask* task) {
        current.link_ = current.link_->GetNext();
        if (current.link_ !=
            GetSector(task->GetCurrentSector())->GetFolder(task->GetCurrentFolder())->GetEntities()->End().link_) {
            return current;
        }

        task->IncrementCurrentFolder();
        return FindNextEntityByAllEntities(task);
    }

    EntityIterator& Map::GetNextEntityByCategory(EntityIterator& current, MapIteratorTask* task) {
        current.link_ = current.link_->GetNext();
        if (current.link_ !=
            GetSector(task->GetCurrentSector())->GetFolder(task->GetEntityCategory())->GetEntities()->End().link_) {
            return current;
        }

        task->IncrementCurrentSector();
        return FindNextEntityByCategory(task);
    }

    EntityIterator& Map::GetNextEntityByAABB(EntityIterator& current, MapIteratorTask* task) {
        current.link_ = current.link_->GetNext();
        if (current.link_ != GetSector(task->GetCurrentSectorAABB())
                                     ->GetFolder(task->GetCurrentFolderAABB())
                                     ->GetEntities()
                                     ->End()
                                     .link_) {
            return current;
        }

        task->IncrementCurrentFolderAABB();
        return FindNextEntityByAABB(task);
    }

    EntityIterator& Map::GetNextEntityByCategoryAABB(EntityIterator& current, MapIteratorTask* task) {
        current.link_ = current.link_->GetNext();
        if (current.link_ !=
            GetSector(task->GetCurrentSectorAABB())->GetFolder(task->GetEntityCategory())->GetEntities()->End().link_) {
            return current;
        }

        task->IncrementCurrentSectorIndexAABB();

        return FindNextEntityByCategoryAABB(task);
    }

    EntityIterator& Map::FindNextEntityByAllEntities(MapIteratorTask* task) {
        while (task->GetCurrentSector() < TotalSectors) {
            if (task->GetCurrentFolder() >= static_cast<int>(EntityCategory::kNumberOfMembers)) {
                task->SetCurrentFolder(0);
                task->IncrementCurrentSector();

                if (task->GetCurrentSector() >= TotalSectors) {
                    break;
                }

                continue;
            }

            EntityFolder* folder = GetSector(task->GetCurrentSector())->GetFolder(task->GetCurrentFolder());

            if (!folder->GetEntities()->IsEmpty()) {
                return folder->GetEntities()->Begin();
            }

            task->IncrementCurrentFolder();
        }

        return EndEntity();
    }

    EntityIterator& Map::FindNextEntityByCategory(MapIteratorTask* task) {
        while (task->GetCurrentSector() < TotalSectors) {
            EntityFolder* folder = GetSector(task->GetCurrentSector())->GetFolder(task->GetEntityCategory());

            if (!folder->GetEntities()->IsEmpty()) {
                return folder->GetEntities()->Begin();
            }

            task->IncrementCurrentSector();
        }

        return EndEntity();
    }

    EntityIterator& Map::FindNextEntityByAABB(MapIteratorTask* task) {
        while (task->GetCurrentSectorIndexAABB() < task->GetTotalSectorsInAABB()) {
            if (task->GetCurrentFolderAABB() >= static_cast<int>(EntityCategory::kNumberOfMembers)) {
                task->SetCurrentFolderAABB(0);
                task->IncrementCurrentSectorIndexAABB();

                if (task->GetCurrentSectorIndexAABB() >= task->GetTotalSectorsInAABB()) {
                    break;
                }

                continue;
            }

            EntityFolder* folder = GetSector(task->GetCurrentSectorAABB())->GetFolder(task->GetCurrentFolderAABB());

            if (!folder->GetEntities()->IsEmpty()) {
                return folder->GetEntities()->Begin();
            }

            task->IncrementCurrentFolderAABB();
        }

        return EndEntity();
    }

    EntityIterator& Map::FindNextEntityByCategoryAABB(MapIteratorTask* task) {
        while (task->GetCurrentSectorIndexAABB() < task->GetTotalSectorsInAABB()) {
            EntityFolder* folder = GetSector(task->GetCurrentSectorAABB())->GetFolder(task->GetEntityCategory());

            if (!folder->GetEntities()->IsEmpty()) {
                return folder->GetEntities()->Begin();
            }

            task->IncrementCurrentSectorIndexAABB();
        }

        return EndEntity();
    }

}  // namespace data
