//
// Created by neo on 1/5/25.
//

#include "data/Sector.hpp"

#include <iostream>
#include <ostream>

#include "data/Entity.hpp"

namespace data {
    Sector::Sector() : sectorIndex_(-1), positionX_(0), positionY_(0) {
        for (int i = 0; i < static_cast<int>(EntityCategory::kNumberOfMembers); ++i) {
            folders_[i] = new EntityFolder(this);
        }
    }

    Sector::Sector(const int sectorIndex, const int positionX, const int positionY) :
        sectorIndex_(sectorIndex), positionX_(positionX), positionY_(positionY) {
        innerSectorAABB_ = core::AABB2Float(static_cast<float>(positionX_ * SectorSize),
                                            static_cast<float>(positionY_ * SectorSize),
                                            static_cast<float>(positionX_ * SectorSize + SectorSize),
                                            static_cast<float>(positionY_ * SectorSize + SectorSize));

        outerSectorAABB_ = core::AABB2Float(static_cast<float>(positionX_ * SectorSize - 1),
                                            static_cast<float>(positionY_ * SectorSize - 1),
                                            static_cast<float>(positionX_ * SectorSize + SectorSize + 1),
                                            static_cast<float>(positionY_ * SectorSize + SectorSize + 1));

        for (int i = 0; i < static_cast<int>(EntityCategory::kNumberOfMembers); ++i) {
            folders_[i] = new EntityFolder(this);
        }
    }

    EntityFolder* Sector::GetFolder(const EntityCategory category) const {
        const int index = static_cast<int>(category);
        return folders_[index];
    }

    EntityFolder* Sector::GetFolder(const int index) const { return folders_[index]; }

    void Sector::AddEntity(Entity& entity) const {
        EntityCategory category = entity.GetCategory();
        const int index = static_cast<int>(category);
        folders_[index]->AddEntity(entity);
    }

    void Sector::RemoveEntity(Entity& entity) const {
        EntityCategory category = entity.GetCategory();
        const int index = static_cast<int>(category);
        folders_[index]->RemoveEntity(entity);
    }

    int Sector::GetPositionX() const { return positionX_; }

    int Sector::GetPositionY() const { return positionY_; }

    core::AABB2Float& Sector::GetInnerAABB() { return innerSectorAABB_; }

    core::AABB2Float& Sector::GetOuterAABB() { return outerSectorAABB_; }

    int Sector::GetSectorIndex() const { return sectorIndex_; }

}  // namespace data
