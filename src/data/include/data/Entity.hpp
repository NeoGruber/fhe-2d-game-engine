#pragma once

#include <array>
#include <data/EntityLink.hpp>

#include "EntityCategory.hpp"
#include "core/core_aabb.h"
#include "core/core_vector.h"

namespace data {
    class EntityList;
}

namespace data {
    class Entity {
       public:
        enum Facet { kGraphicsFacet, kLogicFacet, kNumberOfFacets };

       public:
        explicit Entity(EntityCategory category, const core::Vector2f& position, const core::AABB2Float& aabb);
        virtual ~Entity();

       public:
        EntityCategory GetCategory() const;
        void SetFacet(Facet type, void* facet);
        void* GetFacet(Facet type) const;

        virtual void SetPosition(const core::Vector2f& position);
        virtual core::Vector2f& GetPosition();

        virtual void SetAABB(const core::AABB2Float& aabb);
        virtual core::AABB2Float& GetAABB();

       private:
        using FacetArray = std::array<void*, kNumberOfFacets>;

       private:
        EntityLink link_;
        FacetArray facets_;
        EntityCategory category_;
        core::Vector2f position_;
        core::AABB2Float aabb_;

       private:
        friend class EntityLink;
        friend class EntityList;
    };
}  // namespace data
