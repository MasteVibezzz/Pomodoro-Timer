cmake_minimum_required(VERSION 3.16)
project(PomodoroTimer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Enable Qt features
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_executable(PomodoroTimer
    main.cpp
    pomodoro.cpp
    pomodoro.h
)

target_link_libraries(PomodoroTimer PRIVATE Qt6::Widgets)

# If Apple, make it an app bundle
if(APPLE)
    set_target_properties(PomodoroTimer PROPERTIES MACOSX_BUNDLE TRUE)
endif()
