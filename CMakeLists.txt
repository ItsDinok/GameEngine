cmake_minimum_required(VERSION 3.15)
project(RPG)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -------------------------
# Collect all source files
# -------------------------
file(GLOB_RECURSE SOURCES
    Engine/Core/*.cpp
    Engine/Graphics/*.cpp
    Engine/Input/*.cpp
    Engine/Audio/*.cpp
    Engine/Physics/*.cpp
    Engine/Utils/*.cpp
    main.cpp
)

# -------------------------
# Create executable
# -------------------------
add_executable(game ${SOURCES})

# -------------------------
# Engine include path
# -------------------------
target_include_directories(game PRIVATE ${CMAKE_SOURCE_DIR}/Engine)

# -------------------------
# SDL2 include & library paths (MSYS2 MinGW64)
# -------------------------
set(SDL2_PATH "/c/msys64/mingw64")  # MSYS2 MinGW64 root

target_include_directories(game PRIVATE ${SDL2_PATH}/include/SDL2)
target_link_directories(game PRIVATE ${SDL2_PATH}/lib)
target_link_libraries(game PRIVATE SDL2 SDL2_ttf SDL2_mixer)

# -------------------------
# Ensure console subsystem (main() works)
# -------------------------
if(MINGW)
    target_link_options(game PRIVATE -mconsole)
endif()