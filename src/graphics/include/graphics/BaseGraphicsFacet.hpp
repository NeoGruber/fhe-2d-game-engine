//
// Created by neo on 1/24/25.
//

#pragma once

namespace gfx {
    class BaseGraphicsFacet {
       public:
        BaseGraphicsFacet() = default;
        virtual ~BaseGraphicsFacet() = default;

       public:
        void Draw();

       protected:
        virtual void DrawInternal() = 0;
    };
}  // namespace gfx
