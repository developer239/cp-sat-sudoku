#include <spdlog/spdlog.h>

#include <CLI/CLI.hpp>
#include <cstdlib>

#include "Constants.h"
#include "SudokuGrid.h"
#include "api/SudokuClient.h"
#include "solver/SudokuSolver.h"

int main(const int argc, char** argv) {
  CLI::App app{"CP-SAT Sudoku Solver - Constraint Programming Demo"};

  CLI11_PARSE(app, argc, argv);

  //
  // Configure logging

  spdlog::set_level(spdlog::level::info);

  //
  // Fetch puzzle from API

  spdlog::info("Fetching puzzle from Sudoku API...");

  auto puzzleResult = sudoku::api::SudokuClient::FetchPuzzle();
  if (!puzzleResult) {
    spdlog::error(
      "Failed to fetch puzzle: {}",
      sudoku::api::ErrorToString(puzzleResult.error())
    );

    return EXIT_FAILURE;
  }

  const auto& [difficulty, puzzle, solution] = *puzzleResult;

  spdlog::info(
    "Received {} puzzle ({} empty cells)",
    difficulty,
    sudoku::CountEmptyCells(puzzle)
  );

  //
  // Display puzzle

  fmt::print("\nPUZZLE \n{}\n", sudoku::FormatGrid(puzzle));

  // Configure and run solver
  constexpr sudoku::solver::SolverConfig config{
    .timeLimitMs = sudoku::kDefaultSolverTimeLimitMs,
    .numWorkers = sudoku::kDefaultSolverWorkers,
    .logProgress = false,
  };

  spdlog::info("Solving with CP-SAT...");

  auto solveResult = sudoku::solver::SudokuSolver::Solve(puzzle, config);
  if (!solveResult) {
    spdlog::error(
      "Solver failed: {}",
      sudoku::solver::ErrorToString(solveResult.error())
    );

    return EXIT_FAILURE;
  }

  const auto& [solverSolution, solveTimeMs, isOptimal] = *solveResult;

  fmt::print("\n SOLUTION \n{}\n", sudoku::FormatGrid(solverSolution));

  // Verify against expected solution
  if (sudoku::VerifySolution(solverSolution, solution)) {
    spdlog::info("Solution verified correct!");
  } else {
    spdlog::warn("Solution does not match expected answer");
  }

  spdlog::info(
    "Solved in {:.2f}ms (status: {})",
    solveTimeMs,
    isOptimal ? "OPTIMAL" : "FEASIBLE"
  );

  return EXIT_SUCCESS;
}
