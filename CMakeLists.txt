cmake_minimum_required(VERSION 3.28)
project(flappybird LANGUAGES CXX)

find_package(raylib CONFIG REQUIRED)

add_executable(flappy_bird
    src/main.cpp
    src/Game.cpp
    src/Bird.cpp
    src/Pipe.cpp
    src/Difficulty.cpp
    src/Background.cpp
    src/Character.cpp
    src/SoundEffects.cpp
    src/HighScore.cpp
)

target_compile_features(flappy_bird PRIVATE cxx_std_20)
target_link_libraries(flappy_bird PRIVATE raylib)