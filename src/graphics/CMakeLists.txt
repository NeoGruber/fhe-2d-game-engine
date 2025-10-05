cmake_minimum_required(VERSION 3.28)

project(GraphicsLibrary LANGUAGES CXX)

add_library(graphics STATIC
        include/graphics/WindowSystem.hpp
        src/graphics/WindowSystem.cpp
        include/graphics/GraphicsFacetSystem.hpp
        src/graphics/GraphicsFacetSystem.cpp
        include/graphics/BaseGraphicsFacet.hpp
        src/graphics/BaseGraphicsFacet.cpp
        include/concrete_graphics_facets/EnvironmentGraphicsFacet.hpp
        src/concrete_graphics_facets/EnvironmentGraphicsFacet.cpp
        include/graphics/RenderingSystem.hpp
        src/graphics/RenderingSystem.cpp
        include/concrete_graphics_phases/FinalizePhase.hpp
        include/concrete_graphics_phases/InitializePhase.hpp
        include/concrete_graphics_phases/LoadPhase.hpp
        include/concrete_graphics_phases/MenuPhase.hpp
        include/concrete_graphics_phases/PlayPhase.hpp
        include/concrete_graphics_phases/UnloadPhase.hpp
        src/concrete_graphics_phases/InitializePhase.cpp
        src/concrete_graphics_phases/PlayPhase.cpp
        include/concrete_graphics_facets/PlayerGraphicsFacet.hpp
        src/concrete_graphics_facets/PlayerGraphicsFacet.cpp
        include/graphics/FontManager.hpp
        src/graphics/FontManager.cpp
        src/concrete_graphics_phases/FinialzePhase.cpp
        src/concrete_graphics_phases/LoadPhase.cpp
        src/concrete_graphics_phases/MenuPhase.cpp
        src/concrete_graphics_phases/UnloadPhase.cpp
)

target_include_directories(graphics PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(graphics PUBLIC data core sfml-graphics sfml-window sfml-system)
