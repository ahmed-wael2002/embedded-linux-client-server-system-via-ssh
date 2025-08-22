cmake_minimum_required(VERSION 3.10)
project(server VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt5 components
find_package(Qt5 COMPONENTS Widgets Network REQUIRED)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc)

# Define source files
set(SOURCES
    src/main.cpp
    src/serverwindow.cpp
)

set(HEADERS
    inc/serverwindow.h
)

# Add executable
add_executable(server ${SOURCES} ${HEADERS})

# Link Qt5 libraries
target_link_libraries(server PRIVATE
    Qt5::Widgets
    Qt5::Network
)

# Install binary to bin directory
install(TARGETS server DESTINATION bin)