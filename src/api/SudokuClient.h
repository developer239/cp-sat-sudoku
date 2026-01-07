#pragma once

#include <expected>
#include <string>

#include "../SudokuGrid.h"

namespace sudoku::api {

enum class ApiError {
  ConnectionFailed,
  InvalidResponse,
  ParseError,
};

std::string_view ErrorToString(ApiError error);

struct SudokuPuzzle {
  std::string difficulty;

  // Initial puzzle with 0s for empty cells
  // . 7 9 | . 3 6 | 8 . .
  // 3 . 6 | 1 . 9 | . . 5
  // . 1 . | . 2 7 | . 3 9
  // ------+-------+------
  // . . 1 | . 5 . | 2 4 .
  // . . . | . 7 . | . 6 .
  // . . 7 | 6 4 . | 5 9 .
  // ------+-------+------
  // 7 8 3 | . 9 . | 1 . 6
  // 1 . . | . . 8 | . . 2
  // . . 2 | 7 1 . | . . .
  Grid puzzle;

  // Expected solution for verification
  //  3 7 9 | 1 5 2 | 6 8 4
  //  6 4 2 | 7 8 3 | 9 5 1
  //  1 8 5 | 4 9 6 | 2 7 3
  // ------+-------+------
  //  5 9 6 | 8 4 7 | 1 3 2
  //  4 3 7 | 5 2 1 | 8 6 9
  //  2 1 8 | 6 3 9 | 7 4 5
  // ------+-------+------
  //  7 5 1 | 2 6 4 | 3 9 8
  //  8 2 3 | 9 7 5 | 4 1 6
  //  9 6 4 | 3 1 8 | 5 2 7
  Grid solution;
};

class SudokuClient {
 public:
  static std::expected<SudokuPuzzle, ApiError> FetchPuzzle();
};

}  // namespace sudoku::api
