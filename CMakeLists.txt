cmake_minimum_required(VERSION 3.16)

project(NoteX VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(NoteX
    main.cpp
    mainwindow.h
    mainwindow.cpp
)

target_link_libraries(NoteX PRIVATE Qt6::Widgets)

set_target_properties(NoteX PROPERTIES
    WIN32_EXECUTABLE ON
)
