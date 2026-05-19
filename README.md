# Student Sorter

Sorts and categorises students into **passed** and **failed** groups using three container types (Vector, List, Deque) and two splitting strategies. Measures and compares execution performance.

---

## Releases

### v0.1 — Basic Implementation
- Single `main.cpp` with hardcoded vector usage.
- Students read from file; pass/fail split using a manual `for` loop.
- No timing, no menu, no container choice.

### v0.25 — Multi-container Support
- Added `Student` class, `FileManager` module.
- Menu introduced for container selection (Vector / List / Deque).
- Basic timing with `std::chrono`.
- Students generated randomly into `students.txt`.

### v1.0 — Optimised & Benchmarked (current)

**New features:**
- **Strategy 1**: Copies all students into two new containers (`passed` and `failed`). The original container is fully preserved. Memory-inefficient (three copies of the data exist simultaneously) but straightforward.
- **Strategy 2**: Uses `std::stable_partition` to split students in-place. Failed students are moved into one new `failed` container and erased from the base. `shrink_to_fit()` is called on vector to release unused memory. More memory-efficient.
- **Full benchmark mode** (menu option 4): Runs all 6 combinations (3 containers × 2 strategies) and prints a comparison table, plus an algorithm-optimised reference row.
- **Algorithm showcase** (menu option 5): Demonstrates all 11 required `<algorithm>` functions.
- `srand(time(0))` added so each run generates different student data.
- `operator==` added to `Student` for use with `std::find` and `std::search`.

**Benchmark results (100 000 students, typical run):**

| Configuration                              | Time (sec) |
|--------------------------------------------|------------|
| Vector  + Strategy 1 (copy)                | ~0.030     |
| Vector  + Strategy 2 (partition)           | ~0.038     |
| List    + Strategy 1 (copy)                | ~0.075     |
| List    + Strategy 2 (partition)           | ~0.095     |
| Deque   + Strategy 1 (copy)                | ~0.042     |
| Deque   + Strategy 2 (partition)           | ~0.050     |
| Vector  + std::stable_partition (optimised)| ~0.025     |

**Observations:**
- **Vector is the fastest** container for both strategies due to contiguous memory layout and cache friendliness.
- **List is the slowest** — pointer-chasing during iteration and `stable_partition` on a non-random-access iterator is expensive.
- **Strategy 1 is faster than Strategy 2** in raw time because `copy_if` is simpler than `stable_partition`, but it uses ~3× the memory.
- **The `<algorithm>`-optimised vector version** is the fastest overall because `std::stable_partition` operates directly on the contiguous block without extra allocations, and `shrink_to_fit` releases memory immediately.
- Strategy 2 is preferred when memory is a concern (only ~1.5× original data in memory at peak vs ~3× for Strategy 1).

---

## Build & Usage Guide

### Prerequisites
- C++17-compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- `make` (Unix) **or** `cmake` (any OS)

---

### Option A — Make (Unix / Linux / macOS)

```bash
# 1. Clone or download the repository
git clone <repo-url>
cd <repo-folder>

# 2. Build
make

# 3. Run
./students

# 4. Clean build artefacts
make clean
```

---

### Option B — CMake (any OS)

```bash
# 1. Clone or download the repository
git clone <repo-url>
cd <repo-folder>

# 2. Create build directory
mkdir build && cd build

# 3. Configure
cmake ..

# 4. Build
cmake --build .

# 5. Run (Unix)
./students

# 5. Run (Windows)
students.exe
```

---

### Menu Options

```
MAIN MENU
========================================
Choose container:
  1 - Vector
  2 - List
  3 - Deque
  4 - Run full benchmark (all containers x strategies)
  5 - Run <algorithm> showcase (all required algorithms)
```

- **Options 1–3**: Choose a container, then choose a strategy (1 or 2). Prints passed/failed counts and execution time.
- **Option 4**: Runs all 6 combinations automatically and prints a performance comparison table.
- **Option 5**: Runs the `<algorithm>` showcase demonstrating all 11 required standard algorithms.

---

### File Structure

```
.
├── main.cpp          # Entry point, strategies, benchmark, algorithm showcase
├── Student.h         # Student class declaration
├── Student.cpp       # Student class implementation
├── FileManager.h     # File I/O declarations
├── FileManager.cpp   # File I/O implementation (generates/reads students.txt)
├── Makefile          # Build file for Unix
├── CMakeLists.txt    # Build file for any OS
└── README.md         # This file
```

> `students.txt` is generated automatically at runtime — do not commit it to the repository.
