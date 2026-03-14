cmake_minimum_required(VERSION 3.16)
project(AlgorithmVisualizer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/algorithms/sorting/sorting.cpp
    src/algorithms/graph/graph.cpp
    src/algorithms/pathfinding/pathfinding.cpp
    src/state/visualizer_state.cpp
    src/renderer/renderer.cpp
)

if(EMSCRIPTEN)
    # Fetch and build raylib for web
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        5.5
        GIT_SHALLOW    TRUE
    )
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(PLATFORM "Web" CACHE STRING "" FORCE)
    FetchContent_MakeAvailable(raylib)

    add_executable(visualizer ${SOURCES})
    target_include_directories(visualizer PRIVATE src)
    target_link_libraries(visualizer PRIVATE raylib)

    target_link_options(visualizer PRIVATE
        -sUSE_GLFW=3
        -sALLOW_MEMORY_GROWTH=1
        -sINITIAL_MEMORY=67108864
        -sTOTAL_MEMORY=134217728
        -sASSERTIONS=0
        --shell-file ${CMAKE_SOURCE_DIR}/web/shell.html
    )
    set_target_properties(visualizer PROPERTIES SUFFIX ".html")

else()
    find_package(raylib REQUIRED)

    add_executable(visualizer ${SOURCES})
    target_include_directories(visualizer PRIVATE src)
    target_link_libraries(visualizer PRIVATE raylib)

    if(APPLE)
        target_link_libraries(visualizer PRIVATE
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
            "-framework OpenGL"
        )
    endif()
endif()
