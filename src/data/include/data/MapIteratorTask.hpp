//
// Created by neo on 1/7/25.
//

#pragma once

#include <vector>

#include "EntityCategory.hpp"
#include "Sector.hpp"
#include "core/core_aabb.h"

namespace data {
    enum class TaskType { kAllEntities, kCategory, kAABB, kCategoryAABB };

    class MapIteratorTask {
       public:
        MapIteratorTask();
        explicit MapIteratorTask(EntityCategory category);
        explicit MapIteratorTask(const core::AABB2Float& aabb);
        MapIteratorTask(EntityCategory category, const core::AABB2Float& aabb);

       public:
        [[nodiscard]] TaskType GetTaskType() const;
        [[nodiscard]] EntityCategory GetEntityCategory() const;
        [[nodiscard]] core::AABB2Float& GetAABB();

       public:
        void SetCurrentSector(int sector);
        [[nodiscard]] int GetCurrentSector() const;
        void IncrementCurrentSector();

        void SetCurrentFolder(int folder);
        [[nodiscard]] int GetCurrentFolder() const;
        void IncrementCurrentFolder();

        void SetSectorsInAABB(const std::vector<Sector*>& sectorsInAABB);
        [[nodiscard]] std::vector<Sector*> GetSectorsInAABB() const;

        void SetCurrentSectorAABB(int sector);
        void IncrementCurrentSectorIndexAABB();
        int GetCurrentSectorAABB() const;
        [[nodiscard]] int GetCurrentSectorIndexAABB() const;
        [[nodiscard]] int GetTotalSectorsInAABB() const;
        void SetCurrentFolderAABB(int folder);
        [[nodiscard]] int GetCurrentFolderAABB() const;
        void IncrementCurrentFolderAABB();

       private:
        TaskType taskType_;
        EntityCategory entityCategory_;
        core::AABB2Float aabb_;

       private:
        int currentSector_ = 0;
        int currentFolder_ = 0;

       private:
        std::vector<Sector*> sectorsInAABB_;
        int currentSectorAABB_ = 0;
        int currentFolderAABB_ = 0;
    };
}  // namespace data

#pragma once
