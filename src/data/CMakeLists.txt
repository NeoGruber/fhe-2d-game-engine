cmake_minimum_required(VERSION 3.28)

project(DataLibrary LANGUAGES CXX)

add_library(data STATIC
        include/data/Entity.hpp
        include/data/Map.hpp
        src/data/Map.cpp
        include/data/EntityLink.hpp
        include/data/Sector.hpp
        include/data/EntityCategory.hpp
        include/data/EntityList.hpp
        include/data/EntityFolder.hpp
        include/data/EntityIterator.hpp
        src/data/EntityList.cpp
        src/data/Entity.cpp
        src/data/EntityFolder.cpp
        src/data/Sector.cpp
        include/data/MapIteratorTask.hpp
        src/data/MapIteratorTask.cpp
        include/events/EventListener.hpp
        include/events/EventSystem.hpp
        src/events/EventListener.cpp
        src/events/EventSystem.cpp
        src/events/EventSystem.cpp
        include/data/Stack.hpp
        include/events/BaseEventData.hpp
        src/events/BaseEventData.cpp
        include/concrete_entities/EnvironmentEntity.hpp
        src/concrete_entities/EnvironmentEntity.cpp
        include/events/EntityCreatedEventData.hpp
        src/events/EntityCreatedEventData.cpp
        include/data/EntitySystem.hpp
        src/data/EntitySystem.cpp
        include/events/EventType.hpp
        src/data/EntityLink.cpp
        src/data/EntityIterator.cpp
        include/concrete_data_phases/PlayPhase.hpp
        include/input_events/InputEventSystem.hpp
        include/concrete_entities/PlayerEntity.hpp
        src/concrete_entities/PlayerEntity.cpp
        src/input_events/InputEventSystem.cpp
        include/data/MetaEntitySystem.hpp
        src/data/MetaEntitySystem.cpp
        include/concrete_data_phases/InititalizePhase.hpp
        src/concrete_data_phases/InitializePhase.cpp
        include/data/MapLoader.hpp
        src/data/MapLoader.cpp
        include/concrete_data_phases/LoadPhase.hpp
        src/concrete_data_phases/LoadPhase.cpp
        include/concrete_data_phases/FinalizePhase.hpp
        include/concrete_data_phases/MenuPhase.hpp
        include/concrete_data_phases/UnloadPhase.hpp
        src/concrete_data_phases/FinialzePhase.cpp
        src/concrete_data_phases/MenuPhase.cpp
        src/concrete_data_phases/PlayPhase.cpp
        src/concrete_data_phases/UnloadPhase.cpp
)

target_include_directories(data PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(data PUBLIC core tinyxml2 sfml-window)