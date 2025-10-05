cmake_minimum_required(VERSION 3.28)

project(GameLibrary LANGUAGES CXX)

add_library(game STATIC
        include/application/Application.hpp
        include/phases/Phase.hpp
        include/phases/PlayPhase.hpp

        src/application/Application.cpp
        src/phases/Phase.cpp
        include/phases/MenuPhase.hpp
        include/phases/UnloadPhase.hpp
        include/phases/LoadPhase.hpp
        include/phases/InitializePhase.hpp
        include/phases/FinalizePhase.hpp
        src/phases/FinalizePhase.cpp
        src/phases/InitializePhase.cpp
        src/phases/LoadPhase.cpp
        src/phases/MenuPhase.cpp
        src/phases/PlayPhase.cpp
        src/phases/UnloadPhase.cpp
        include/phases/PhaseManager.hpp
        src/phases/PhaseManager.cpp
)

target_include_directories(game PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(game PUBLIC core graphics logic gui)