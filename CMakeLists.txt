cmake_minimum_required(VERSION 3.10)

project(optical_flow_background_blur LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV REQUIRED)

add_executable(blur_background
    blur_background.cpp
    common_code.cpp
    common_code.hpp
)

target_include_directories(blur_background PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(blur_background PRIVATE ${OpenCV_LIBS})