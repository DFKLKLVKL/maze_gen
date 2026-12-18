cmake_minimum_required(VERSION 3.20)
project(maze_gen LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_library(maze_core STATIC
    src/model/maze.cpp
    src/generation/dfs.cpp
    src/generation/kruskal.cpp
    src/search/bfs.cpp
    src/search/astar.cpp
    src/search/path.cpp
)
target_include_directories(maze_core PUBLIC src)
enable_warnings(maze_core)

add_executable(maze
    src/main.cpp
    src/console/console.cpp
)
target_link_libraries(maze PRIVATE maze_core)
enable_warnings(maze)

include(CTest)
if(BUILD_TESTING)
    add_executable(maze_tests tests/maze_tests.cpp)
    target_link_libraries(maze_tests PRIVATE maze_core)
    enable_warnings(maze_tests)
    add_test(NAME maze_generation COMMAND maze_tests generation)
    add_test(NAME maze_search COMMAND maze_tests search)
    add_test(NAME maze_determinism COMMAND maze_tests determinism)
endif()
