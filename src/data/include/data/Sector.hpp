#pragma once

#include <array>

#include "core/core_aabb.h"
#include "data/EntityCategory.hpp"
#include "data/EntityFolder.hpp"

namespace data {
    class Sector {
       public:
        static constexpr int SectorSize = 8;

       public:
        Sector();
        Sector(int sectorIndex, int positionX, int positionY);

       public:
        EntityFolder* GetFolder(EntityCategory category) const;
        EntityFolder* GetFolder(int index) const;

        [[nodiscard]] int GetPositionX() const;
        [[nodiscard]] int GetPositionY() const;

        core::AABB2Float& GetInnerAABB();
        core::AABB2Float& GetOuterAABB();

        int GetSectorIndex() const;

       public:
        void AddEntity(Entity& entity) const;
        void RemoveEntity(Entity& entity) const;

       private:
        int sectorIndex_;
        int positionX_;
        int positionY_;

        core::AABB2Float innerSectorAABB_;
        core::AABB2Float outerSectorAABB_;

        std::array<EntityFolder*, static_cast<int>(EntityCategory::kNumberOfMembers)> folders_{};
    };
}  // namespace data
