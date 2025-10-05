// Created by neo on 1/24/25

#pragma once

namespace gfx {

    class RenderingSystem {
       public:
        RenderingSystem(const RenderingSystem&) = delete;
        RenderingSystem& operator=(const RenderingSystem&) = delete;

        static RenderingSystem& Instance() {
            static RenderingSystem instance;
            return instance;
        }

        void RenderVisibleEntities();

       private:
        RenderingSystem() = default;
        ~RenderingSystem() = default;
    };

}  // namespace gfx
