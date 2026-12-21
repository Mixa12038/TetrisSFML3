cmake_minimum_required(VERSION 3.28)
project(TetrisSFML3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === Отключаем всё ненужное в SFML до его загрузки ===
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

# === Страховка: если тестовая цель SFML всё же появилась — исключаем её из сборки ===
if(TARGET sfml-test-main)
    set_target_properties(sfml-test-main PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()
if(TARGET test-sfml)
    set_target_properties(test-sfml PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()

# === Исходники проекта ===
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/main.cpp"
)

add_executable(TetrisSFML3 ${SOURCES})

target_include_directories(TetrisSFML3 PRIVATE "${CMAKE_SOURCE_DIR}/src")

file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

target_link_libraries(TetrisSFML3 PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)