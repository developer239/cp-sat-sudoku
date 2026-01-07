#include "SudokuSolver.h"

#include <ortools/sat/cp_model_solver.h>
#include <spdlog/spdlog.h>

#include <chrono>

namespace sudoku::solver {

std::string_view ErrorToString(const SolverError error) {
  switch (error) {
    case SolverError::NoSolutionFound:
      return "Solver failed to find a solution";
  }
  return "Unknown error";
}

SudokuSolver::ConstraintBuilder::ConstraintBuilder(
  operations_research::sat::CpModelBuilder& model, const Grid& puzzle
)
  : model_(model), puzzle_(puzzle) {}

void SudokuSolver::ConstraintBuilder::Build() {
  // Create variables for each cell
  BuildVariables();

  // Fix cells that already have values
  BuildFixedCellConstraints();

  // 3. Each row must contain all different values
  BuildRowConstraints();

  // 4. Each column must contain all different values
  BuildColumnConstraints();

  // 5. Each 3x3 box must contain all different values
  BuildBoxConstraints();
}

void SudokuSolver::ConstraintBuilder::BuildVariables() {
  // VARIABLES: cells_[row][col] ∈ {1..9}
  //
  // For each cell in the 9x9 grid, create an integer variable
  // that can take values from 1 to 9.

  for (int row = 0; row < kGridSize; row++) {
    for (int col = 0; col < kGridSize; col++) {
      cells_[row][col] = model_.NewIntVar({kMinValue, kMaxValue});
    }
  }

  spdlog::debug("Created {} cell variables", kGridSize * kGridSize);
}

void SudokuSolver::ConstraintBuilder::BuildFixedCellConstraints() const {
  // CONSTRAINT: Fixed cells
  //
  // For cells that already have a value (non-zero in puzzle),
  // constrain the variable to equal that value.
  //
  // Formula: cells_[row][col] == puzzle[row][col]

  int fixedCount = 0;

  for (int row = 0; row < kGridSize; row++) {
    for (int col = 0; col < kGridSize; col++) {
      if (const int value = puzzle_[row][col]; value != kEmptyCell) {
        model_.AddEquality(cells_[row][col], value);
        fixedCount++;
      }
    }
  }

  spdlog::debug("Added {} fixed cell constraints", fixedCount);
}

void SudokuSolver::ConstraintBuilder::BuildRowConstraints() const {
  // CONSTRAINT: Row uniqueness (AllDifferent)
  //
  // Each row must contain all different values.
  // For row r: AllDifferent(cells_[r][0], cells_[r][1], ..., cells_[r][8])

  for (int row = 0; row < kGridSize; row++) {
    std::vector<operations_research::sat::IntVar> rowVars;
    rowVars.reserve(kGridSize);

    for (int col = 0; col < kGridSize; col++) {
      rowVars.push_back(cells_[row][col]);
    }

    model_.AddAllDifferent(rowVars);
  }

  spdlog::debug("Added {} row uniqueness constraints", kGridSize);
}

void SudokuSolver::ConstraintBuilder::BuildColumnConstraints() const {
  // CONSTRAINT: Column uniqueness (AllDifferent)
  //
  // Each column must contain all different values.
  // For col c: AllDifferent(cells_[0][c], cells_[1][c], ..., cells_[8][c])

  for (int col = 0; col < kGridSize; col++) {
    std::vector<operations_research::sat::IntVar> colVars;
    colVars.reserve(kGridSize);

    for (int row = 0; row < kGridSize; row++) {
      colVars.push_back(cells_[row][col]);
    }

    model_.AddAllDifferent(colVars);
  }

  spdlog::debug("Added {} column uniqueness constraints", kGridSize);
}

void SudokuSolver::ConstraintBuilder::BuildBoxConstraints() const {
  // CONSTRAINT: 3x3 box uniqueness (AllDifferent)
  //
  // Each 3x3 sub-grid must contain all different values.
  // There are 9 boxes, each starting at positions (0,0), (0,3), (0,6),
  // (3,0), (3,3), (3,6), (6,0), (6,3), (6,6).

  for (int boxRow = 0; boxRow < kGridSize; boxRow += kBoxSize) {
    for (int boxCol = 0; boxCol < kGridSize; boxCol += kBoxSize) {
      std::vector<operations_research::sat::IntVar> boxVars;
      boxVars.reserve(kGridSize);

      for (int directionRow = 0; directionRow < kBoxSize; directionRow++) {
        for (int directionCol = 0; directionCol < kBoxSize; directionCol++) {
          boxVars.push_back(cells_[boxRow + directionRow][boxCol + directionCol]);
        }
      }

      model_.AddAllDifferent(boxVars);
    }
  }

  spdlog::debug("Added {} box uniqueness constraints", kGridSize);
}

int SudokuSolver::ConstraintBuilder::GetCellValue(
  const operations_research::sat::CpSolverResponse& response, int row, int col
) const {
  return static_cast<int>(SolutionIntegerValue(response, cells_[row][col]));
}

std::expected<SolverResult, SolverError> SudokuSolver::Solve(
  const Grid& puzzle, const SolverConfig& config
) {
  auto startTime = std::chrono::high_resolution_clock::now();

  // Build CP-SAT model
  operations_research::sat::CpModelBuilder model;
  ConstraintBuilder builder(model, puzzle);
  builder.Build();

  // Configure solver
  operations_research::sat::SatParameters params;
  params.set_max_time_in_seconds(config.timeLimitMs / 1000.0);
  params.set_num_search_workers(config.numWorkers);
  params.set_log_search_progress(config.logProgress);

  if (config.seed.has_value()) {
    params.set_random_seed(config.seed.value());
  }

  // Solve
  auto response = SolveWithParameters(model.Build(), params);

  auto endTime = std::chrono::high_resolution_clock::now();
  double solveTimeMs =
    std::chrono::duration<double, std::milli>(endTime - startTime).count();

  // Check result
  bool isOptimal =
    response.status() == operations_research::sat::CpSolverStatus::OPTIMAL;
  bool isFeasible =
    response.status() == operations_research::sat::CpSolverStatus::FEASIBLE;

  if (!isOptimal && !isFeasible) {
    return std::unexpected(SolverError::NoSolutionFound);
  }

  spdlog::info(
    "Solver status: {} (took {:.2f}ms)",
    isOptimal ? "OPTIMAL" : "FEASIBLE",
    solveTimeMs
  );

  // Extract solution
  Grid solution{};
  for (int row = 0; row < kGridSize; row++) {
    for (int col = 0; col < kGridSize; col++) {
      solution[row][col] = builder.GetCellValue(response, row, col);
    }
  }

  return SolverResult{
    .solution = solution,
    .solveTimeMs = solveTimeMs,
    .isOptimal = isOptimal,
  };
}

}  // namespace sudoku::solver
