cmake_minimum_required(VERSION 3.10)
project(pythagoras_tree)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/Graph_lib)

add_executable(pythagoras_tree
    main.cpp
    Graph_lib/Graph.cpp
    Graph_lib/GUI.cpp
    Graph_lib/Window.cpp
)

find_package(FLTK REQUIRED)
target_link_libraries(pythagoras_tree ${FLTK_LIBRARIES})


