cmake_minimum_required(VERSION 3.16)

project(tree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Common compiler warnings
add_library(tree INTERFACE)
target_compile_options(tree INTERFACE
    $<$<OR:$<CXX_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>>:-Wall -Wextra>
)
target_include_directories(tree INTERFACE include)

# Main application
option(BUILD_TREE_APP "Build the tree CLI" ON)

if(BUILD_TREE_APP)
    add_executable(tree_app
        src/parser.cpp
        src/main.cpp
        src/vector.cpp
        src/setwrap.cpp
        src/avl_tree.cpp
    )
    target_link_libraries(tree_app PRIVATE tree)
endif()

if(BUILD_TREE_APP)
    add_executable(tree_app
        src/application.cpp
        src/main.cpp
        src/vector.cpp
        src/setwrap.cpp
        src/avl_tree.cpp
    )
    target_link_libraries(tree_app PRIVATE tree)
endif()

include(CTest)
# Google Test
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
