# Version minimale de CMake requise
cmake_minimum_required(VERSION 3.12)
project(roborally)

#Default to debug

if (NOT EXISTS ${CMAKE_BINARY_DIR}/CMakeCache.txt)
  if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "" FORCE)
  endif()
endif()

# Compiler options

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_FLAGS_DEBUG "-ggdb -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O2")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")

# Sources
set(test_sources
  src/board.hpp
  src/board.cpp
)

set(app_sources
  src/board.hpp
  src/board.cpp
  src/httplib.hpp
)

# Applications
add_executable(test_board ${test_sources} src/test_board.cpp)
add_executable(app ${app_sources} src/app.cpp)
