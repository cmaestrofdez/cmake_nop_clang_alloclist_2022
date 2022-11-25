# CMakeList.txt : CMake project for cmake_nop_clang_alloclist, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

project ("cmake_nop_clang_alloclist")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_BUILD_TYPE debug)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")

add_library(alloc_examples allocs_examples.h allocs_examples.cpp "static_allocator.h")



# Add source to this project's executable.

add_executable (cmake_nop_clang_alloclist "cmake_nop_clang_alloclist.cpp" "cmake_nop_clang_alloclist.h" "static_allocator.h")
target_link_libraries(cmake_nop_clang_alloclist  alloc_examples)

# TODO: Add tests and install targets if needed.
