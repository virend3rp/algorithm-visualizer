#include "pathfinding.hpp"
#include <queue>
#include <map>
#include <cmath>
#include <limits>
#include <algorithm>

static const int DR[] = {-1, 1, 0, 0};
static const int DC[] = {0, 0, -1, 1};

static std::vector<std::vector<CellState>> make_grid(
    int rows, int cols, Cell start, Cell end,
    const std::vector<std::vector<bool>>& walls)
{
    std::vector<std::vector<CellState>> grid(rows, std::vector<CellState>(cols, CellState::EMPTY));
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (walls[r][c]) grid[r][c] = CellState::WALL;
    grid[start.row][start.col] = CellState::START;
    grid[end.row][end.col]     = CellState::END;
    return grid;
}

// ---------- Dijkstra ----------
void dijkstra(int rows, int cols, Cell start, Cell end,
              const std::vector<std::vector<bool>>& walls, PathCallback cb)
{
    auto grid = make_grid(rows, cols, start, end, walls);

    std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, std::numeric_limits<int>::max()));
    std::vector<std::vector<Cell>> prev(rows, std::vector<Cell>(cols, {-1, -1}));
    dist[start.row][start.col] = 0;

    using PQItem = std::pair<int,Cell>;
    auto cmp_dijkstra = [](const PQItem& a, const PQItem& b){ return a.first > b.first; };
    std::priority_queue<PQItem, std::vector<PQItem>, decltype(cmp_dijkstra)> pq(cmp_dijkstra);
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, cur] = pq.top(); pq.pop();
        if (d > dist[cur.row][cur.col]) continue;

        if (grid[cur.row][cur.col] != CellState::START &&
            grid[cur.row][cur.col] != CellState::END)
            grid[cur.row][cur.col] = CellState::CLOSED;

        PathStep step;
        step.grid = grid;
        step.current = cur;
        step.label = "Dijkstra: visiting (" + std::to_string(cur.row) + "," + std::to_string(cur.col) +
                     ") dist=" + std::to_string(d);
        cb(step);

        if (cur == end) break;

        for (int i = 0; i < 4; i++) {
            int nr = cur.row + DR[i], nc = cur.col + DC[i];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (walls[nr][nc]) continue;
            int nd = d + 1;
            if (nd < dist[nr][nc]) {
                dist[nr][nc] = nd;
                prev[nr][nc] = cur;
                pq.push({nd, {nr, nc}});
                if (grid[nr][nc] != CellState::END)
                    grid[nr][nc] = CellState::OPEN;
            }
        }
    }

    // Trace path
    Cell cur = end;
    while (!(cur == start)) {
        if (grid[cur.row][cur.col] != CellState::END)
            grid[cur.row][cur.col] = CellState::PATH;
        cur = prev[cur.row][cur.col];
        if (cur.row == -1) break;
    }
    PathStep done; done.grid = grid; done.current = end; done.label = "Path found!";
    cb(done);
}

// ---------- A* ----------
static int heuristic(Cell a, Cell b) {
    return std::abs(a.row - b.row) + std::abs(a.col - b.col); // Manhattan
}

void astar(int rows, int cols, Cell start, Cell end,
           const std::vector<std::vector<bool>>& walls, PathCallback cb)
{
    auto grid = make_grid(rows, cols, start, end, walls);

    std::vector<std::vector<int>> g(rows, std::vector<int>(cols, std::numeric_limits<int>::max()));
    std::vector<std::vector<Cell>> prev(rows, std::vector<Cell>(cols, {-1, -1}));
    g[start.row][start.col] = 0;

    auto cmp = [](std::pair<int,Cell>& a, std::pair<int,Cell>& b){ return a.first > b.first; };
    std::priority_queue<std::pair<int,Cell>,
        std::vector<std::pair<int,Cell>>,
        decltype(cmp)> open(cmp);
    open.push({heuristic(start, end), start});

    while (!open.empty()) {
        auto [f, cur] = open.top(); open.pop();

        if (grid[cur.row][cur.col] != CellState::START &&
            grid[cur.row][cur.col] != CellState::END)
            grid[cur.row][cur.col] = CellState::CLOSED;

        PathStep step;
        step.grid = grid;
        step.current = cur;
        step.label = "A*: visiting (" + std::to_string(cur.row) + "," + std::to_string(cur.col) +
                     ") f=" + std::to_string(f);
        cb(step);

        if (cur == end) break;

        for (int i = 0; i < 4; i++) {
            int nr = cur.row + DR[i], nc = cur.col + DC[i];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (walls[nr][nc]) continue;
            int ng = g[cur.row][cur.col] + 1;
            if (ng < g[nr][nc]) {
                g[nr][nc] = ng;
                prev[nr][nc] = cur;
                int nf = ng + heuristic({nr, nc}, end);
                open.push({nf, {nr, nc}});
                if (grid[nr][nc] != CellState::END)
                    grid[nr][nc] = CellState::OPEN;
            }
        }
    }

    Cell cur = end;
    while (!(cur == start)) {
        if (grid[cur.row][cur.col] != CellState::END)
            grid[cur.row][cur.col] = CellState::PATH;
        cur = prev[cur.row][cur.col];
        if (cur.row == -1) break;
    }
    PathStep done; done.grid = grid; done.current = end; done.label = "Path found!";
    cb(done);
}
