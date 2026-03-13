#pragma once
#include <vector>
#include <functional>
#include <string>

struct Cell {
    int row, col;
    bool operator==(const Cell& o) const { return row == o.row && col == o.col; }
};

enum class CellState { EMPTY, WALL, START, END, OPEN, CLOSED, PATH };

struct PathStep {
    std::vector<std::vector<CellState>> grid;
    Cell current;
    std::string label;
};

using PathCallback = std::function<void(PathStep)>;

// Grid-based pathfinding (rows x cols)
// walls: set of cells that are impassable
void dijkstra(int rows, int cols, Cell start, Cell end,
              const std::vector<std::vector<bool>>& walls, PathCallback cb);

void astar(int rows, int cols, Cell start, Cell end,
           const std::vector<std::vector<bool>>& walls, PathCallback cb);
