include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

foreach(object IN ITEMS vector setwrap avl_tree btree parser erase)
    add_executable(${object}_tests ${object}_tests.cpp)
    if(object STREQUAL "erase")
        target_sources(erase_tests PRIVATE ../src/avl_tree.cpp ../src/vector.cpp ../src/setwrap.cpp)
    elseif(NOT object STREQUAL "btree")
        target_sources(${object}_tests PRIVATE "${PROJECT_SOURCE_DIR}/src/${object}.cpp")
    endif()
    set_target_properties(${object}_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

    target_link_libraries(${object}_tests PRIVATE tree GTest::gtest_main)

    target_compile_options(${object}_tests PRIVATE -Wall -Wextra -Wpedantic)
    gtest_discover_tests(${object}_tests PROPERTIES TIMEOUT 10 LABELS "${object}")
endforeach()
