cmake_minimum_required(VERSION 3.31)
project(MyG2)
set(CMAKE_CXX_STANDARD 20)

# Raylib folder (directly inside the project)
set(RAYLIB_DIR "${CMAKE_SOURCE_DIR}/raylib")

# Build the executable named MyG2
add_executable(MyG2 main.cpp
        Projectile.cpp
        Projectile.h
        Chicken.cpp
        Chicken.h
        Player.cpp
        Player.h)

# Add raylib includes
target_include_directories(MyG2 PRIVATE ${RAYLIB_DIR}/include)

# Link raylib library + required Windows libs
target_link_libraries(MyG2
        PRIVATE
        ${RAYLIB_DIR}/lib/libraylib.a
        winmm
        gdi32
        opengl32
)
