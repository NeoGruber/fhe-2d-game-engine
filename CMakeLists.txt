cmake_minimum_required(VERSION 3.28)
project(game_temp LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../bin)

# Force static runtime linking (avoid DLLs)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

if(MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++ -static")
endif()

# Set warning level
if (MSVC)
    add_compile_options(/W4)
else ()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif ()

include(FetchContent)

# SFML (static)
set(SFML_USE_STATIC_STD_LIBS ON CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)
set(SFML_BUILD_GRAPHICS ON CACHE BOOL "" FORCE)
set(SFML_BUILD_WINDOW ON CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)
FetchContent_MakeAvailable(SFML)

# TinyXML2
FetchContent_Declare(
        tinyxml2
        GIT_REPOSITORY https://github.com/leethomason/tinyxml2.git
        GIT_TAG v10.0.0
)
FetchContent_MakeAvailable(tinyxml2)

# Add your modules
add_subdirectory(src/core)
add_subdirectory(src/game)
add_subdirectory(src/data)
add_subdirectory(src/graphics)
add_subdirectory(src/logic)
add_subdirectory(src/gui)

add_executable(main
        src/main.cpp
)

target_link_libraries(main PRIVATE
        tinyxml2
        core
        game
        data
        graphics
        gui
        logic
        sfml-graphics
        sfml-window
        sfml-system
)

add_dependencies(main core game data graphics gui logic)

# Copy assets
add_custom_command(TARGET main POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:main>/assets
)

add_definitions(-DPROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}/")
