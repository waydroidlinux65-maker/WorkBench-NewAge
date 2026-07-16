cmake_minimum_required(VERSION 3.16)

project(
    WorkBenchNewAge
    VERSION 0.0.4
    LANGUAGES CXX
)

# -------------------------------------------------
# C++ Settings
# -------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -------------------------------------------------
# Qt Settings
# -------------------------------------------------

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

# -------------------------------------------------
# Source Files
# -------------------------------------------------

set(WB_HEADERS

    shell/include/WBDesktop.hpp
    shell/include/WBTheme.hpp
    shell/include/WBTopBar.hpp
    shell/include/WBSystemInfo.hpp
    

    shell/include/WBIcon.hpp
    shell/include/WBIconManager.hpp

)

set(WB_SOURCES

    shell/src/main.cpp
    shell/src/WBTopBar.cpp
    shell/src/WBSystemInfo.cpp

    shell/src/WBDesktop.cpp
    shell/src/WBIcon.cpp
    shell/src/WBIconManager.cpp

)

# -------------------------------------------------
# Executable
# -------------------------------------------------

qt_add_executable(wb-shell
    ${WB_HEADERS}
    ${WB_SOURCES}
)

# -------------------------------------------------
# Include Directories
# -------------------------------------------------

target_include_directories(wb-shell PRIVATE

    shell/include

)

# -------------------------------------------------
# Libraries
# -------------------------------------------------

target_link_libraries(wb-shell PRIVATE

    Qt6::Widgets

)
