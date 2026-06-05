cmake_minimum_required(VERSION 3.13)
project(Pac-Man)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

IF(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build" FORCE)
endif()

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_library(pacman_lib STATIC src/pacman.cpp)
target_include_directories(pacman_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_options(pacman_lib PRIVATE -Wall -Wextra -fsanitize=address)
target_compile_options(pacman_lib PRIVATE -fsanitize=address)

enable_testing()
add_subdirectory(tests)