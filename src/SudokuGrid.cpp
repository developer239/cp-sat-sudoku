#include "SudokuGrid.h"

#include <sstream>

namespace sudoku {

std::string FormatGrid(const Grid& grid) {
  std::ostringstream oss;

  for (int row = 0; row < kGridSize; row++) {
    if (row > 0 && row % kBoxSize == 0) {
      oss << "------+-------+------\n";
    }

    for (int col = 0; col < kGridSize; col++) {
      if (col > 0 && col % kBoxSize == 0) {
        oss << " |";
      }

      if (const int value = grid[row][col]; value == kEmptyCell) {
        oss << " .";
      } else {
        oss << " " << value;
      }
    }

    oss << "\n";
  }

  return oss.str();
}

bool VerifySolution(const Grid& solved, const Grid& expected) {
  for (int row = 0; row < kGridSize; row++) {
    for (int col = 0; col < kGridSize; col++) {
      if (solved[row][col] != expected[row][col]) {
        return false;
      }
    }
  }

  return true;
}

int CountEmptyCells(const Grid& grid) {
  int count = 0;
  for (int row = 0; row < kGridSize; row++) {
    for (int col = 0; col < kGridSize; col++) {
      if (grid[row][col] == kEmptyCell) {
        count++;
      }
    }
  }
  return count;
}

}  // namespace sudoku
