cmake_minimum_required(VERSION 3.20)
project(sudoku_solver VERSION 1.0.0 LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Platform-specific package management:
# - macOS: Homebrew (local dev)
# - Linux: vcpkg (deployment)
if(APPLE)
    execute_process(
        COMMAND brew --prefix
        OUTPUT_VARIABLE HOMEBREW_PREFIX
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    if(HOMEBREW_PREFIX)
        list(APPEND CMAKE_PREFIX_PATH "${HOMEBREW_PREFIX}")
        message(STATUS "Homebrew prefix: ${HOMEBREW_PREFIX}")
    endif()
endif()

# vcpkg toolchain (Linux deployment)
if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "Vcpkg toolchain file")
endif()

# Find packages
find_package(ortools CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(httplib CONFIG REQUIRED)
find_package(CLI11 CONFIG REQUIRED)

# Core library
add_library(sudoku_lib STATIC
    src/SudokuGrid.cpp
    src/api/SudokuClient.cpp
    src/solver/SudokuSolver.cpp
)

target_include_directories(sudoku_lib PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(sudoku_lib PUBLIC
    ortools::ortools
    nlohmann_json::nlohmann_json
    spdlog::spdlog
    httplib::httplib
)

# Main executable (CLI)
add_executable(sudoku_solver src/main.cpp)
target_link_libraries(sudoku_solver PRIVATE
    sudoku_lib
    CLI11::CLI11
)
