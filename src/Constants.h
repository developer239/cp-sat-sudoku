#pragma once

#include <string_view>

namespace sudoku {

// Grid dimensions

constexpr int kGridSize = 9;
constexpr int kBoxSize = 3;
constexpr int kMinValue = 1;
constexpr int kMaxValue = 9;
constexpr int kEmptyCell = 0;

// Solver configuration

constexpr int kDefaultSolverTimeLimitMs = 5000;
constexpr int kDefaultSolverWorkers = 1;  // 1 = deterministic
constexpr bool kDefaultLogSolverProgress = false;

// API configuration

const std::string kSudokuApiUrl = "https://sudoku-api.vercel.app";

constexpr std::string kSudokuPuzzleUri = "/api/dosuku";

}  // namespace sudoku
