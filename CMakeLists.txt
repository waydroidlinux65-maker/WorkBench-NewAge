cmake_minimum_required(VERSION 3.16)

project(WorkBenchNewAge VERSION 0.0.3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_executable(wb-shell
    shell/src/main.cpp
    shell/src/WBDesktop.cpp
    shell/include/WBDesktop.hpp
)

target_include_directories(wb-shell PRIVATE
    shell/include
)

target_link_libraries(wb-shell PRIVATE
    Qt6::Widgets
)
