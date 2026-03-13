# Algorithm Visualizer — C++

An interactive visualization tool built in C++ using [raylib](https://www.raylib.com/), demonstrating sorting, graph traversal, and pathfinding algorithms with step-by-step execution tracing.

## Algorithms

| Category | Algorithms |
|---|---|
| **Sorting** | Bubble Sort, Merge Sort, Quick Sort |
| **Graph Traversal** | BFS, DFS |
| **Pathfinding** | Dijkstra, A* |

## Architecture

Algorithm logic and rendering are cleanly separated into independent layers:

```
src/
├── algorithms/         # Pure algorithm logic — no rendering dependencies
│   ├── sorting/        # Bubble, Merge, Quick sort (step callback pattern)
│   ├── graph/          # BFS, DFS on adjacency list graph
│   └── pathfinding/    # Dijkstra, A* on 2D grid
├── state/              # Visualizer state machine (playback, step index)
├── renderer/           # raylib rendering — reads state, draws to screen
└── main.cpp            # Event loop, wires state + renderer + input
```

Each algorithm emits steps via a callback instead of running to completion — this decouples execution tracing from rendering and makes it trivial to add new algorithms.

## Build

**Requirements:** C++17, CMake, raylib

```bash
# macOS
brew install raylib cmake

# Build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel

# Run
./build/visualizer
```

## Controls

| Key | Action |
|---|---|
| `Space` | Play / Pause |
| `→` | Step forward one step |
| `R` | Reset with new random data |
| `↑` / `↓` | Speed up / slow down |
| `1` / `2` / `3` | Switch algorithm (context-sensitive per mode) |
| Click top bar | Switch mode (Sorting / Graph / Pathfinding) |

### Algorithm keys by mode
- **Sorting:** `1` Bubble · `2` Merge · `3` Quick
- **Graph:** `1` BFS · `2` DFS
- **Pathfinding:** `1` Dijkstra · `2` A*
