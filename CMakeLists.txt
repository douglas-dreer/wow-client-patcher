cmake_minimum_required(VERSION 3.16)
project(wow_client_patcher VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

configure_file(cmake/version.hpp.in ${CMAKE_BINARY_DIR}/generated/patcher/version.hpp @ONLY)

add_library(patcher_core
  src/sha256.cpp
  src/manifest.cpp
  src/patcher.cpp
)
target_include_directories(patcher_core PUBLIC include ${CMAKE_BINARY_DIR}/generated)

if(MSVC)
  target_compile_options(patcher_core PRIVATE /W4)
else()
  target_compile_options(patcher_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(patcher src/main.cpp)
target_link_libraries(patcher PRIVATE patcher_core)

include(CTest)
if(BUILD_TESTING)
  add_executable(patcher_tests_sha256 tests/test_sha256.cpp)
  target_link_libraries(patcher_tests_sha256 PRIVATE patcher_core)
  add_test(NAME sha256 COMMAND patcher_tests_sha256)

  add_executable(patcher_tests_manifest tests/test_manifest.cpp)
  target_link_libraries(patcher_tests_manifest PRIVATE patcher_core)
  add_test(NAME manifest COMMAND patcher_tests_manifest)

  add_executable(patcher_tests_apply tests/test_apply.cpp)
  target_link_libraries(patcher_tests_apply PRIVATE patcher_core)
  add_test(NAME apply COMMAND patcher_tests_apply)
endif()
