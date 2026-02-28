cmake_minimum_required(VERSION 3.14)
project(chess)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск системных зависимостей
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Threads REQUIRED)
find_package(SDL2 REQUIRED)
find_package(PNG REQUIRED)
find_package(JPEG REQUIRED)
find_package(ZLIB REQUIRED)

message(STATUS "SDL2_INCLUDE_DIR  = ${SDL2_INCLUDE_DIR}")
message(STATUS "SDL2_INCLUDE_DIRS = ${SDL2_INCLUDE_DIRS}")
message(STATUS "SDL2_LIBRARIES    = ${SDL2_LIBRARIES}")

include(FetchContent)

FetchContent_Declare(
    oxygine-framework
    GIT_REPOSITORY https://github.com/oxygine/oxygine-framework.git
    GIT_TAG master
)

FetchContent_MakeAvailable(oxygine-framework)

target_include_directories(oxygine-framework PRIVATE ${SDL2_INCLUDE_DIRS})

set(SOURCES
    src/main.cpp
    src/game.cpp
    src/chess_logic.cpp
)

set(HEADERS
    src/game.h
    src/chess_logic.h
)

add_executable(chess ${SOURCES} ${HEADERS})

target_include_directories(chess PRIVATE
    ${oxygine-framework_SOURCE_DIR}/oxygine/include
    ${oxygine-framework_SOURCE_DIR}/oxygine/src
    ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(chess PRIVATE
    oxygine-framework
    OpenGL::GL
    GLEW::GLEW
    glfw
    Threads::Threads
    ${SDL2_LIBRARIES}
    PNG::PNG
    JPEG::JPEG
    ZLIB::ZLIB
)
