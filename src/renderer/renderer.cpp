#include "renderer.hpp"
#include <string>
#include <cmath>

static const Color BG        = {18, 18, 28, 255};
static const Color TOOLBAR   = {28, 28, 42, 255};
static const Color BAR_DEF   = {70, 130, 200, 255};
static const Color BAR_CMP   = {255, 200, 50, 255};
static const Color BAR_SWAP  = {255, 80, 80, 255};
static const Color NODE_DEF  = {70, 130, 200, 255};
static const Color NODE_VIS  = {80, 200, 120, 255};
static const Color NODE_CUR  = {255, 80, 80, 255};
static const Color BTN_DEF   = {50, 50, 75, 255};
static const Color BTN_HOV   = {80, 80, 120, 255};
static const Color BTN_ACT   = {100, 180, 100, 255};

UIEvent Renderer::check_button(Rectangle rect, const char* label, Color color) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleRec(rect, hovered ? BTN_HOV : color);
    DrawRectangleLinesEx(rect, 1, {120, 120, 160, 255});
    DrawText(label, rect.x + 6, rect.y + 8, 14, WHITE);
    if (hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        UIEvent e; e.type = UIEvent::NONE; return e; // caller sets type
    }
    return {};
}

void Renderer::draw_toolbar(const VisualizerState& state) {
    DrawRectangle(0, 0, W, 50, TOOLBAR);

    // Mode buttons
    auto mc = [&](const char* lbl, Mode m) {
        static float x = 10;
        Rectangle r = {x, 8, 110, 34};
        Color c = (state.mode == m) ? BTN_ACT : BTN_DEF;
        DrawRectangleRec(r, c);
        DrawRectangleLinesEx(r, 1, {120,120,160,255});
        DrawText(lbl, r.x+8, r.y+9, 14, WHITE);
        x += 118;
    };
    float savedX = 10;
    DrawText("Sorting", 18, 17, 14, state.mode == Mode::SORTING ? YELLOW : LIGHTGRAY);
    DrawText("Graph", 136, 17, 14, state.mode == Mode::GRAPH ? YELLOW : LIGHTGRAY);
    DrawText("Pathfinding", 248, 17, 14, state.mode == Mode::PATHFINDING ? YELLOW : LIGHTGRAY);

    // Algo sub-options (context sensitive)
    if (state.mode == Mode::SORTING) {
        DrawText("1:Bubble", 390, 10, 12, state.sort_algo == SortAlgo::BUBBLE ? YELLOW : LIGHTGRAY);
        DrawText("2:Merge",  470, 10, 12, state.sort_algo == SortAlgo::MERGE  ? YELLOW : LIGHTGRAY);
        DrawText("3:Quick",  540, 10, 12, state.sort_algo == SortAlgo::QUICK  ? YELLOW : LIGHTGRAY);
    } else if (state.mode == Mode::GRAPH) {
        DrawText("1:BFS", 390, 10, 12, state.graph_algo == GraphAlgo::BFS ? YELLOW : LIGHTGRAY);
        DrawText("2:DFS", 440, 10, 12, state.graph_algo == GraphAlgo::DFS ? YELLOW : LIGHTGRAY);
    } else if (state.mode == Mode::PATHFINDING) {
        DrawText("1:Dijkstra", 390, 10, 12, state.path_algo == PathAlgo::DIJKSTRA ? YELLOW : LIGHTGRAY);
        DrawText("2:A*",       470, 10, 12, state.path_algo == PathAlgo::ASTAR    ? YELLOW : LIGHTGRAY);
    }

    // Controls
    DrawText(state.playing ? "[ PAUSE ]" : "[ PLAY  ]", W-380, 17, 14, state.playing ? ORANGE : GREEN);
    DrawText("[ STEP ]", W-270, 17, 14, LIGHTGRAY);
    DrawText("[ RESET ]", W-170, 17, 14, {200,100,100,255});
    DrawText(("Spd:" + std::to_string((int)state.speed) + "x").c_str(), W-60, 17, 14, LIGHTGRAY);

    // Status bar
    DrawText(state.status_label.c_str(), 390, 32, 12, {200, 200, 255, 255});
}

void Renderer::draw_sorting(const VisualizerState& state) {
    if (state.sort_steps.empty()) return;
    const auto& step = state.sort_steps[state.sort_step_idx];
    const auto& arr  = step.array;
    int n = arr.size();

    int max_val = *std::max_element(arr.begin(), arr.end());
    float panel_h = H - 100;
    float bar_w = (W - 60.0f) / n;
    float origin_y = H - 30;

    for (int i = 0; i < n; i++) {
        float bar_h = (arr[i] / (float)max_val) * panel_h;
        float x = 30 + i * bar_w;
        float y = origin_y - bar_h;

        Color c = BAR_DEF;
        if (i == step.compare_a || i == step.compare_b)
            c = step.is_swap ? BAR_SWAP : BAR_CMP;

        DrawRectangleRec({x, y, bar_w - 2, bar_h}, c);
    }

    // Algo label
    const char* algo_name = "Bubble Sort";
    if (state.sort_algo == SortAlgo::MERGE) algo_name = "Merge Sort";
    if (state.sort_algo == SortAlgo::QUICK) algo_name = "Quick Sort";
    DrawText(algo_name, 30, 60, 20, WHITE);
    DrawText(("Step " + std::to_string(state.sort_step_idx+1) + " / " +
              std::to_string(state.sort_steps.size())).c_str(), 30, 85, 16, LIGHTGRAY);
}

void Renderer::draw_graph(const VisualizerState& state) {
    if (state.graph_steps.empty()) return;
    const auto& step = state.graph_steps[state.graph_step_idx];
    const auto& g    = state.graph;

    // Fixed positions for 7 nodes (binary tree layout)
    const float cx = W / 2.0f, cy = 120;
    const float positions[][2] = {
        {cx,       cy},        // 0 root
        {cx-240,   cy+150},    // 1
        {cx+240,   cy+150},    // 2
        {cx-340,   cy+300},    // 3
        {cx-140,   cy+300},    // 4
        {cx+140,   cy+300},    // 5
        {cx+340,   cy+300},    // 6
    };

    // Draw edges
    for (int u = 0; u < g.num_nodes; u++)
        for (int v : g.adj[u])
            if (v > u)
                DrawLineEx({positions[u][0], positions[u][1]},
                           {positions[v][0], positions[v][1]}, 2, {100,100,140,255});

    // Draw nodes
    for (int i = 0; i < g.num_nodes; i++) {
        Color c = NODE_DEF;
        if (step.visited[i]) c = NODE_VIS;
        if (i == step.node)  c = NODE_CUR;
        DrawCircle(positions[i][0], positions[i][1], 28, c);
        DrawCircleLines(positions[i][0], positions[i][1], 28, WHITE);
        DrawText(std::to_string(i).c_str(),
                 positions[i][0] - 7, positions[i][1] - 10, 20, WHITE);
    }

    const char* algo_name = (state.graph_algo == GraphAlgo::BFS) ? "BFS" : "DFS";
    DrawText(algo_name, 30, 60, 20, WHITE);
    DrawText(("Step " + std::to_string(state.graph_step_idx+1) + " / " +
              std::to_string(state.graph_steps.size())).c_str(), 30, 85, 16, LIGHTGRAY);
}

void Renderer::draw_pathfinding(const VisualizerState& state) {
    if (state.path_steps.empty()) return;
    const auto& step = state.path_steps[state.path_step_idx];
    const auto& grid = step.grid;
    int rows = grid.size(), cols = grid[0].size();

    float cell_size = std::min((W - 60.0f) / cols, (H - 120.0f) / rows);
    float ox = (W - cell_size * cols) / 2.0f;
    float oy = 70;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            float x = ox + c * cell_size;
            float y = oy + r * cell_size;
            Color col;
            switch (grid[r][c]) {
                case CellState::EMPTY:  col = {30, 30, 45, 255}; break;
                case CellState::WALL:   col = {60, 60, 80, 255};  break;
                case CellState::START:  col = {80, 200, 80, 255}; break;
                case CellState::END:    col = {200, 80, 80, 255}; break;
                case CellState::OPEN:   col = {60, 120, 200, 255}; break;
                case CellState::CLOSED: col = {40, 60, 120, 255};  break;
                case CellState::PATH:   col = {255, 200, 50, 255}; break;
            }
            DrawRectangleRec({x+1, y+1, cell_size-2, cell_size-2}, col);
        }
    }

    const char* algo_name = (state.path_algo == PathAlgo::DIJKSTRA) ? "Dijkstra" : "A*";
    DrawText(algo_name, 30, 60, 20, WHITE);
    DrawText(("Step " + std::to_string(state.path_step_idx+1) + " / " +
              std::to_string(state.path_steps.size())).c_str(), 30, 85, 16, LIGHTGRAY);
}

void Renderer::draw(const VisualizerState& state) {
    BeginDrawing();
    ClearBackground(BG);
    draw_toolbar(state);
    switch (state.mode) {
        case Mode::SORTING:     draw_sorting(state);     break;
        case Mode::GRAPH:       draw_graph(state);       break;
        case Mode::PATHFINDING: draw_pathfinding(state); break;
    }
    EndDrawing();
}

UIEvent Renderer::handle_input(const VisualizerState& state) {
    UIEvent e;
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mp = GetMousePosition();
        // Mode switch
        if (mp.y < 50) {
            if (mp.x < 120)  { e.type = UIEvent::SET_MODE; e.value = (int)Mode::SORTING;     return e; }
            if (mp.x < 240)  { e.type = UIEvent::SET_MODE; e.value = (int)Mode::GRAPH;        return e; }
            if (mp.x < 380)  { e.type = UIEvent::SET_MODE; e.value = (int)Mode::PATHFINDING;  return e; }
            if (mp.x > W-390 && mp.x < W-280) { e.type = UIEvent::PLAY_PAUSE; return e; }
            if (mp.x > W-280 && mp.x < W-180) { e.type = UIEvent::STEP;       return e; }
            if (mp.x > W-180 && mp.x < W-70)  { e.type = UIEvent::RESET;      return e; }
        }
    }
    if (IsKeyPressed(KEY_SPACE)) { e.type = UIEvent::PLAY_PAUSE; return e; }
    if (IsKeyPressed(KEY_RIGHT)) { e.type = UIEvent::STEP;       return e; }
    if (IsKeyPressed(KEY_R))     { e.type = UIEvent::RESET;      return e; }
    if (IsKeyPressed(KEY_UP))    { e.type = UIEvent::SPEED_UP;   return e; }
    if (IsKeyPressed(KEY_DOWN))  { e.type = UIEvent::SPEED_DOWN; return e; }
    if (state.mode == Mode::SORTING) {
        if (IsKeyPressed(KEY_ONE))   { e.type = UIEvent::SET_SORT_ALGO; e.value = (int)SortAlgo::BUBBLE; return e; }
        if (IsKeyPressed(KEY_TWO))   { e.type = UIEvent::SET_SORT_ALGO; e.value = (int)SortAlgo::MERGE;  return e; }
        if (IsKeyPressed(KEY_THREE)) { e.type = UIEvent::SET_SORT_ALGO; e.value = (int)SortAlgo::QUICK;  return e; }
    } else if (state.mode == Mode::GRAPH) {
        if (IsKeyPressed(KEY_ONE))   { e.type = UIEvent::SET_GRAPH_ALGO; e.value = (int)GraphAlgo::BFS; return e; }
        if (IsKeyPressed(KEY_TWO))   { e.type = UIEvent::SET_GRAPH_ALGO; e.value = (int)GraphAlgo::DFS; return e; }
    } else if (state.mode == Mode::PATHFINDING) {
        if (IsKeyPressed(KEY_ONE))   { e.type = UIEvent::SET_PATH_ALGO; e.value = (int)PathAlgo::DIJKSTRA; return e; }
        if (IsKeyPressed(KEY_TWO))   { e.type = UIEvent::SET_PATH_ALGO; e.value = (int)PathAlgo::ASTAR;    return e; }
    }
    return e;
}
