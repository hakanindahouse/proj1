cmake_minimum_required(VERSION 3.16)
project(FlappyBirdCPP VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)

add_executable(FlappyBirdCPP
    src/main.cpp
    src/Game.cpp
)

if(TARGET SDL2::SDL2)
    target_link_libraries(FlappyBirdCPP PRIVATE SDL2::SDL2)
else()
    target_include_directories(FlappyBirdCPP PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(FlappyBirdCPP PRIVATE ${SDL2_LIBRARIES})
endif()

if(APPLE)
    set_target_properties(FlappyBirdCPP PROPERTIES MACOSX_BUNDLE TRUE)
endif()
