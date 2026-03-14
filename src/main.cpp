#include <raylib.h>
#include <vector>
#include <random>
#include "state/visualizer_state.hpp"
#include "renderer/renderer.hpp"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

static std::vector<int> random_array(int n, int max_val = 100) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(5, max_val);
    std::vector<int> arr(n);
    for (auto& v : arr) v = dist(rng);
    return arr;
}

static std::vector<std::vector<bool>> make_walls(int rows, int cols) {
    std::vector<std::vector<bool>> walls(rows, std::vector<bool>(cols, false));
    for (int r = 2; r < rows - 2; r++) walls[r][cols/3] = true;
    for (int r = 2; r < rows - 2; r++) walls[r][2*cols/3] = true;
    walls[rows/2][cols/3]   = false;
    walls[rows/2][2*cols/3] = false;
    return walls;
}

static VisualizerState* g_state   = nullptr;
static Renderer*        g_renderer = nullptr;

static void frame() {
    float dt = GetFrameTime();
    g_state->update(dt);

    UIEvent ev = g_renderer->handle_input(*g_state);

    switch (ev.type) {
        case UIEvent::PLAY_PAUSE:
            g_state->toggle_play();
            break;

        case UIEvent::STEP:
            g_state->playing = false;
            g_state->step_forward();
            break;

        case UIEvent::RESET:
            switch (g_state->mode) {
                case Mode::SORTING:
                    g_state->reset_sorting(g_state->sort_algo, random_array(40));
                    break;
                case Mode::GRAPH:
                    g_state->reset_graph(g_state->graph_algo);
                    break;
                case Mode::PATHFINDING:
                    g_state->reset_pathfinding(g_state->path_algo, 20, 30,
                        {0, 0}, {19, 29}, make_walls(20, 30));
                    break;
            }
            break;

        case UIEvent::SET_MODE: {
            g_state->mode = (Mode)ev.value;
            g_state->playing = false;
            switch (g_state->mode) {
                case Mode::SORTING:
                    g_state->reset_sorting(SortAlgo::BUBBLE, random_array(40));
                    break;
                case Mode::GRAPH:
                    g_state->reset_graph(GraphAlgo::BFS);
                    break;
                case Mode::PATHFINDING:
                    g_state->reset_pathfinding(PathAlgo::DIJKSTRA, 20, 30,
                        {0, 0}, {19, 29}, make_walls(20, 30));
                    break;
            }
            break;
        }

        case UIEvent::SET_SORT_ALGO:
            g_state->reset_sorting((SortAlgo)ev.value, random_array(40));
            break;

        case UIEvent::SET_GRAPH_ALGO:
            g_state->reset_graph((GraphAlgo)ev.value);
            break;

        case UIEvent::SET_PATH_ALGO:
            g_state->reset_pathfinding((PathAlgo)ev.value, 20, 30,
                {0, 0}, {19, 29}, make_walls(20, 30));
            break;

        case UIEvent::SPEED_UP:
            g_state->speed = std::min(g_state->speed + 5.0f, 60.0f);
            break;

        case UIEvent::SPEED_DOWN:
            g_state->speed = std::max(g_state->speed - 5.0f, 1.0f);
            break;

        default: break;
    }

    g_renderer->draw(*g_state);
}

int main() {
    InitWindow(Renderer::W, Renderer::H, "Algorithm Visualizer — C++");
    SetTargetFPS(60);

    static VisualizerState state;
    static Renderer        renderer;
    g_state    = &state;
    g_renderer = &renderer;

    state.mode = Mode::SORTING;
    state.reset_sorting(SortAlgo::BUBBLE, random_array(40));

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(frame, 0, 1);
#else
    while (!WindowShouldClose()) {
        frame();
    }
    CloseWindow();
#endif

    return 0;
}
