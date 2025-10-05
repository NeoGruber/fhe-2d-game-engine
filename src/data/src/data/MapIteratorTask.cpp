//
// Created by neo on 1/21/25.
//

#include "data/MapIteratorTask.hpp"

namespace data {
    MapIteratorTask::MapIteratorTask() :
        taskType_(TaskType::kAllEntities), entityCategory_(EntityCategory::kUndefined) {}

    MapIteratorTask::MapIteratorTask(const EntityCategory category) :
        taskType_(TaskType::kCategory), entityCategory_(category) {}

    MapIteratorTask::MapIteratorTask(const core::AABB2Float& aabb) :
        taskType_(TaskType::kAABB), entityCategory_(EntityCategory::kUndefined), aabb_(aabb) {}

    MapIteratorTask::MapIteratorTask(const EntityCategory category, const core::AABB2Float& aabb) :
        taskType_(TaskType::kCategoryAABB), entityCategory_(category), aabb_(aabb) {}

    TaskType MapIteratorTask::GetTaskType() const { return taskType_; }

    EntityCategory MapIteratorTask::GetEntityCategory() const { return entityCategory_; }

    core::AABB2Float& MapIteratorTask::GetAABB() { return aabb_; }

    void MapIteratorTask::SetCurrentSector(const int sector) { currentSector_ = sector; }

    int MapIteratorTask::GetCurrentSector() const { return currentSector_; }

    void MapIteratorTask::IncrementCurrentSector() { ++currentSector_; }

    void MapIteratorTask::SetCurrentFolder(const int folder) { currentFolder_ = folder; }

    int MapIteratorTask::GetCurrentFolder() const { return currentFolder_; }

    void MapIteratorTask::IncrementCurrentFolder() { ++currentFolder_; }

    void MapIteratorTask::SetSectorsInAABB(const std::vector<Sector*>& sectorsInAABB) {
        sectorsInAABB_ = sectorsInAABB;
    }

    std::vector<Sector*> MapIteratorTask::GetSectorsInAABB() const { return sectorsInAABB_; }

    void MapIteratorTask::SetCurrentSectorAABB(const int sector) { currentSectorAABB_ = sector; }

    void MapIteratorTask::IncrementCurrentSectorIndexAABB() { ++currentSectorAABB_; }

    int MapIteratorTask::GetCurrentSectorIndexAABB() const { return currentSectorAABB_; }

    int MapIteratorTask::GetCurrentSectorAABB() const { return sectorsInAABB_[currentSectorAABB_]->GetSectorIndex(); }

    int MapIteratorTask::GetTotalSectorsInAABB() const { return static_cast<int>(sectorsInAABB_.size()); }

    void MapIteratorTask::SetCurrentFolderAABB(const int folder) { currentFolderAABB_ = folder; }

    int MapIteratorTask::GetCurrentFolderAABB() const { return currentFolderAABB_; }

    void MapIteratorTask::IncrementCurrentFolderAABB() { ++currentFolderAABB_; }
}  // namespace data
