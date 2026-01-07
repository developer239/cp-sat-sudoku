#pragma once

#include <array>
#include <string>

#include "Constants.h"

namespace sudoku {

// 9x9 grid represented as a fixed-size 2D array
using Grid = std::array<std::array<int, kGridSize>, kGridSize>;

// Format grid as a human-readable string with box separators
std::string FormatGrid(const Grid& grid);

// Verify that a solved grid matches the expected solution
bool VerifySolution(const Grid& solved, const Grid& expected);

// Count the number of empty cells (cells with value 0)
int CountEmptyCells(const Grid& grid);

}  // namespace sudoku
