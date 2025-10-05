cmake_minimum_required(VERSION 3.28)

project(CoreLibrary LANGUAGES CXX)

add_library(core STATIC
        # Source files
        src/core/core_id_manager.cpp
        src/core/core_log.cpp
        src/core/core_time.cpp

        # Header files
        include/core/core_aabb.h
        include/core/core_aabb2.h
        include/core/core_aabb3.h
        include/core/core_allocator.h
        include/core/core_constants.h
        include/core/core_id_manager.h
        include/core/core_item_manager.h
        include/core/core_iterator.h
        include/core/core_link.h
        include/core/core_log.h
        include/core/core_matrix2x2.h
        include/core/core_matrix3x3.h
        include/core/core_matrix4x4.h
        include/core/core_matrix.h
        include/core/core_operations.h
        include/core/core_pointer.h
        include/core/core_pool.h
        include/core/core_smart_pointee.h
        include/core/core_smart_ptr.h
        include/core/core_swap.h
        include/core/core_time.h
        include/core/core_uncopyable.h
        include/core/core_unused.h
        include/core/core_user_event.h
        include/core/core_vector2.h
        include/core/core_vector3.h
        include/core/core_vector4.h
        include/core/core_vector.h
        include/core/rect.hpp
        include/core/ColorRGB.hpp
)

target_include_directories(core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
