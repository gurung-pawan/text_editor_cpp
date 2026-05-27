cmake_minimum_required(VERSION 3.31)
project(Text_Editor)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(TE
        main.cpp
        src/text_editor.h
        src/tui.cpp
        src/tui.h
        src/text_editor.cpp
)