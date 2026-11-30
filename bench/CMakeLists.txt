cmake_minimum_required(VERSION 3.20)

project(tree_benchmark LANGUAGES CXX)

set(tree_root "${CMAKE_CURRENT_SOURCE_DIR}/..")
if(NOT EXISTS "${tree_root}/include/structures/btree.hpp")
    message(FATAL_ERROR "Building tree_bench requires the files from both utils and structures.")
endif()

add_executable(tree_bench
    bench_main.cpp
    "${tree_root}/src/parser.cpp"
    "${tree_root}/src/vector.cpp"
    "${tree_root}/src/setwrap.cpp"
    "${tree_root}/src/avl_tree.cpp"
)
target_include_directories(tree_bench PRIVATE "${tree_root}/include")
target_compile_features(tree_bench PRIVATE cxx_std_23)
set_target_properties(tree_bench PROPERTIES CXX_EXTENSIONS OFF)
target_compile_options(tree_bench PRIVATE "$<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall;-Wextra>")
