cmake_minimum_required(VERSION 3.28)

project(GuiLibrary LANGUAGES CXX)

add_library(gui STATIC
        include/gui/MenuGuiSystem.hpp
        include/concrete_gui_phases/PlayPhase.hpp
        src/concrete_gui_phases/PlayPhase.cpp
        include/concrete_gui_phases/MenuPhase.hpp
        include/concrete_gui_phases/InitializePhase.hpp
        src/concrete_gui_phases/InitializePhase.cpp
        src/gui/MenuGuiSystem.cpp
        src/gui/MenuGuiSystem.cpp
        src/concrete_gui_phases/MenuPhase.cpp
        include/concrete_gui_phases/FinalizePhase.hpp
        include/concrete_gui_phases/LoadPhase.hpp
        include/concrete_gui_phases/UnloadPhase.hpp
        src/concrete_gui_phases/FinialzePhase.cpp
        src/concrete_gui_phases/LoadPhase.cpp
        src/concrete_gui_phases/UnloadPhase.cpp
)

target_include_directories(gui PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(gui PUBLIC game data core graphics)
