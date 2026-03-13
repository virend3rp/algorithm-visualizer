cmake_minimum_required(VERSION 3.16)
project(AlgorithmVisualizer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(visualizer
    src/main.cpp
    src/algorithms/sorting/sorting.cpp
    src/algorithms/graph/graph.cpp
    src/algorithms/pathfinding/pathfinding.cpp
    src/state/visualizer_state.cpp
    src/renderer/renderer.cpp
)

target_include_directories(visualizer PRIVATE src)
target_link_libraries(visualizer PRIVATE raylib)

# macOS needs these frameworks
if(APPLE)
    target_link_libraries(visualizer PRIVATE
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
        "-framework OpenGL"
    )
endif()
