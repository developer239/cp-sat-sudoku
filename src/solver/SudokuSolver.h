#pragma once

#include <ortools/sat/cp_model.h>

#include <expected>
#include <optional>

#include "../Constants.h"
#include "../SudokuGrid.h"

namespace sudoku::solver {

enum class SolverError { NoSolutionFound };

std::string_view ErrorToString(SolverError error);

struct SolverResult {
  Grid solution;
  double solveTimeMs = 0;
  bool isOptimal = false;
};

struct SolverConfig {
  int timeLimitMs = kDefaultSolverTimeLimitMs;
  int numWorkers = kDefaultSolverWorkers;
  bool logProgress = kDefaultLogSolverProgress;
  std::optional<int> seed = std::nullopt;
};

class SudokuSolver {
 public:
  static std::expected<SolverResult, SolverError> Solve(
    const Grid& puzzle, const SolverConfig& config = {}
  );

 private:
  class ConstraintBuilder {
   public:
    ConstraintBuilder(
      operations_research::sat::CpModelBuilder& model, const Grid& puzzle
    );

    void Build();

    // Get the value assigned to cell [row][col] from the solution
    int GetCellValue(
      const operations_research::sat::CpSolverResponse& response, int row,
      int col
    ) const;

   private:
    operations_research::sat::CpModelBuilder& model_;
    const Grid& puzzle_;

    // Decision variables: cells_[row][col] ∈ {1..9}
    std::array<
      std::array<operations_research::sat::IntVar, kGridSize>, kGridSize>
      cells_;

    void BuildVariables();
    void BuildRowConstraints() const;
    void BuildColumnConstraints() const;
    void BuildBoxConstraints() const;
    void BuildFixedCellConstraints() const;
  };
};

}  // namespace sudoku::solver
