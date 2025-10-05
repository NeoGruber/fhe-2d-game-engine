cmake_minimum_required(VERSION 3.28)

project(LogicLibrary LANGUAGES CXX)

add_library(logic STATIC
        include/logic/LogicFacetSystem.hpp
        src/logic/LogicFacetSystem.cpp
        include/logic/BaseLogicFacet.hpp
        src/logic/BaseLogicFacet.cpp
        include/concrete_logic_facets/EnvironmentLogicFacet.hpp
        include/concrete_logic_facets/PlayerLogicFacet.hpp
        src/concrete_logic_facets/EnvironmentLogicFacet.cpp
        src/concrete_logic_facets/PlayerLogicFacet.cpp
        include/concrete_logic_phases/UnloadPhase.hpp
        include/concrete_logic_phases/PlayPhase.hpp
        include/concrete_logic_phases/MenuPhase.hpp
        include/concrete_logic_phases/LoadPhase.hpp
        include/concrete_logic_phases/InitializePhase.hpp
        src/concrete_logic_phases/InitializePhase.cpp
        include/logic/TurnSystem.hpp
        src/logic/TurnSystem.cpp
        include/concrete_logic_phases/BaseLogicPhase.hpp
        src/concrete_logic_phases/BaseLogicPhase.cpp
        src/concrete_logic_phases/PlayPhase.cpp
        src/concrete_logic_phases/PlayPhase.cpp
        include/concrete_logic_phases/FinalizePhase.hpp
        src/concrete_logic_phases/FinalizePhase.cpp
        src/concrete_logic_phases/MenuPhase.cpp
        include/logic/CommandSystem.hpp
        src/logic/CommandSystem.cpp
        include/logic/CommandListener.hpp
)

target_include_directories(logic PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(logic PUBLIC data core sfml-window)
