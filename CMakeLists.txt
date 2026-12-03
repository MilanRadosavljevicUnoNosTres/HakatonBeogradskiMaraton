cmake_minimum_required(VERSION 4.1)

project(untitled2)

set(CMAKE_CXX_STANDARD 20)

# Raylib include folder
include_directories("C:/Users/Korisnik/OneDrive/Desktop/raylib-4.5.0_win64_mingw-w64/raylib-4.5.0_win64_mingw-w64/include")

# Raylib lib folder
link_directories("C:/Users/Korisnik/OneDrive/Desktop/raylib-4.5.0_win64_mingw-w64/raylib-4.5.0_win64_mingw-w64/lib")

add_executable(untitled2 main.cpp
        blur.cpp
        blur.h
        snow.cpp
        snow.h
        NPC.cpp
        NPC.h
)

# Linkovanje raylib biblioteke
target_link_libraries(untitled2 raylib winmm gdi32 opengl32)