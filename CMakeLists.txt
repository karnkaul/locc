cmake_minimum_required(VERSION 4.5)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_DEBUG_POSTFIX "-d")

set(package_name locc)
project(${package_name} VERSION 0.6.1)

option(LOCC_BUILD_CLI "Build locc CLI" ${PROJECT_IS_TOP_LEVEL})
option(LOCC_BUILD_TESTS "Build locc unit tests" ${PROJECT_IS_TOP_LEVEL})

add_subdirectory(ext)
add_subdirectory(lib)

if (LOCC_BUILD_CLI)
  add_subdirectory(cli)
endif()

if (LOCC_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
