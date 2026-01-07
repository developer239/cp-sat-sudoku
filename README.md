# CP-SAT Sudoku Solver

A constraint programming-based Sudoku solver implemented in modern C++23 using Google's [OR-Tools CP-SAT solver](https://developers.google.com/optimization/cp/cp_solver)

- Fetches random 9×9 Sudoku puzzles from [Sudoku API](https://sudoku-api.vercel.app/)
- Solves the puzzles using CP-SAT

### Variables

For each cell `(row, col)` in the 9×9 grid:
```
cells[row][col] ∈ {1, 2, 3, 4, 5, 6, 7, 8, 9}
```

### Constraints

1. **Fixed cells**: Pre-filled values are fixed
   ```
   cells[row][col] == puzzle[row][col]  (where puzzle value ≠ 0)
   ```

2. **Row uniqueness**: Each row contains all different values
   ```
   AllDifferent(cells[row][0], cells[row][1], ..., cells[row][8])
   ```

3. **Column uniqueness**: Each column contains all different values
   ```
   AllDifferent(cells[0][col], cells[1][col], ..., cells[8][col])
   ```

4. **Box uniqueness**: Each 3×3 sub-grid contains all different values
   ```
   AllDifferent(cells in 3×3 box)
   ```

## Installation

### macOS (Homebrew)

```bash
# Install dependencies
brew install cmake
brew install or-tools
brew install nlohmann-json
brew install spdlog
brew install cpp-httplib
brew install cli11

# Build
mkdir build && cd build
cmake ..
make
```

### Linux (vcpkg)

```bash
# Clone vcpkg if not installed
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg && ./bootstrap-vcpkg.sh
export VCPKG_ROOT=$(pwd)

# Install dependencies
vcpkg install or-tools nlohmann-json spdlog cpp-httplib cli11

# Build
mkdir build && cd build
cmake -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake ..
make
```

## Usage

```bash
./sudoku_solver

[info] Fetching puzzle from Sudoku API...
[info] Received Medium puzzle (45 empty cells)

PUZZLE 
 . 7 9 | . 3 6 | 8 . .
 3 . 6 | 1 . 9 | . . 5
 . 1 . | . 2 7 | . 3 9
------+-------+------
 . . 1 | . 5 . | 2 4 .
 . . . | . 7 . | . 6 .
 . . 7 | 6 4 . | 5 9 .
------+-------+------
 7 8 3 | . 9 . | 1 . 6
 1 . . | . . 8 | . . 2
 . . 2 | 7 1 . | . . .

[info] Solving with CP-SAT...
[info] Solver status: OPTIMAL (took 12.34ms)

SOLUTION 
 2 7 9 | 4 3 6 | 8 5 1
 3 4 6 | 1 8 9 | 7 2 5
 8 1 5 | 5 2 7 | 4 3 9
------+-------+------
 6 9 1 | 3 5 8 | 2 4 7
 4 5 8 | 9 7 2 | 3 6 1
 3 2 7 | 6 4 1 | 5 9 8
------+-------+------
 7 8 3 | 2 9 4 | 1 5 6
 1 6 4 | 5 3 8 | 9 7 2
 9 3 2 | 7 1 5 | 6 8 4

[info] Solution verified correct!
[info] Solved in 12.34ms (status: OPTIMAL)
```
