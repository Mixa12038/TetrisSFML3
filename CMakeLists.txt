cmake_minimum_required(VERSION 3.28)
project(TetrisSFML3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

add_executable(TetrisSFML3
    main.cpp
    TetrisGame.cpp
    TetrisGameData.cpp
    TetrisGameBackground.cpp
    TetrisGameInput.cpp
    TetrisGameRender.cpp
)

file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

target_link_libraries(TetrisSFML3 PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)