#include "SudokuClient.h"

#include <httplib.h>
#include <spdlog/spdlog.h>

#include <nlohmann/json.hpp>

#include "../Constants.h"

namespace sudoku::api {

std::string_view ErrorToString(const ApiError error) {
  switch (error) {
    case ApiError::ConnectionFailed:
      return "Failed to connect to Sudoku API";
    case ApiError::InvalidResponse:
      return "Invalid response from API";
    case ApiError::ParseError:
      return "Failed to parse API response";
  }
  return "Unknown error";
}

std::expected<SudokuPuzzle, ApiError> SudokuClient::FetchPuzzle() {
  httplib::Client client(kSudokuApiUrl);
  client.set_connection_timeout(10);
  client.set_read_timeout(10);

  spdlog::debug("Fetching puzzle from {}", kSudokuApiUrl);
  auto response = client.Get(kSudokuPuzzleUri);

  if (!response) {
    spdlog::error(
      "HTTP request failed: {}",
      httplib::to_string(response.error())
    );
    return std::unexpected(ApiError::ConnectionFailed);
  }

  if (response->status != 200) {
    spdlog::error("API returned status {}", response->status);
    return std::unexpected(ApiError::InvalidResponse);
  }

  try {
    auto json = nlohmann::json::parse(response->body);

    // Limit set to 1 by default so we can select 0th grid
    const auto& gridData = json["newboard"]["grids"][0];

    SudokuPuzzle puzzle;

    // Set difficulty
    puzzle.difficulty = gridData["difficulty"].get<std::string>();

    // Set grid
    const auto& valueArray = gridData["value"];
    for (int row = 0; row < kGridSize; row++) {
      for (int col = 0; col < kGridSize; col++) {
        puzzle.puzzle[row][col] = valueArray[row][col].get<int>();
      }
    }

    // Set solution grid
    const auto& solutionArray = gridData["solution"];
    for (int row = 0; row < kGridSize; row++) {
      for (int col = 0; col < kGridSize; col++) {
        puzzle.solution[row][col] = solutionArray[row][col].get<int>();
      }
    }

    spdlog::debug(
      "Fetched {} puzzle with {} empty cells",
      puzzle.difficulty,
      CountEmptyCells(puzzle.puzzle)
    );

    return puzzle;
  } catch (const nlohmann::json::exception& e) {
    spdlog::error("JSON parse error: {}", e.what());
    return std::unexpected(ApiError::ParseError);
  }
}

}  // namespace sudoku::api
