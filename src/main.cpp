#include <raylib.h>
#include <vector>
#include <random>
#include "state/visualizer_state.hpp"
#include "renderer/renderer.hpp"

static std::vector<int> random_array(int n, int max_val = 100) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(5, max_val);
    std::vector<int> arr(n);
    for (auto& v : arr) v = dist(rng);
    return arr;
}

static std::vector<std::vector<bool>> make_walls(int rows, int cols) {
    // Simple maze-like walls
    std::vector<std::vector<bool>> walls(rows, std::vector<bool>(cols, false));
    for (int r = 2; r < rows - 2; r++) walls[r][cols/3] = true;
    for (int r = 2; r < rows - 2; r++) walls[r][2*cols/3] = true;
    // gaps
    walls[rows/2][cols/3]   = false;
    walls[rows/2][2*cols/3] = false;
    return walls;
}

int main() {
    InitWindow(Renderer::W, Renderer::H, "Algorithm Visualizer — C++");
    SetTargetFPS(60);

    VisualizerState state;
    Renderer renderer;

    // Initial state: bubble sort on 40 elements
    state.mode = Mode::SORTING;
    state.reset_sorting(SortAlgo::BUBBLE, random_array(40));

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        state.update(dt);

        UIEvent ev = renderer.handle_input(state);

        switch (ev.type) {
            case UIEvent::PLAY_PAUSE:
                state.toggle_play();
                break;

            case UIEvent::STEP:
                state.playing = false;
                state.step_forward();
                break;

            case UIEvent::RESET:
                switch (state.mode) {
                    case Mode::SORTING:
                        state.reset_sorting(state.sort_algo, random_array(40));
                        break;
                    case Mode::GRAPH:
                        state.reset_graph(state.graph_algo);
                        break;
                    case Mode::PATHFINDING:
                        state.reset_pathfinding(state.path_algo, 20, 30,
                            {0, 0}, {19, 29}, make_walls(20, 30));
                        break;
                }
                break;

            case UIEvent::SET_MODE: {
                state.mode = (Mode)ev.value;
                state.playing = false;
                switch (state.mode) {
                    case Mode::SORTING:
                        state.reset_sorting(SortAlgo::BUBBLE, random_array(40));
                        break;
                    case Mode::GRAPH:
                        state.reset_graph(GraphAlgo::BFS);
                        break;
                    case Mode::PATHFINDING:
                        state.reset_pathfinding(PathAlgo::DIJKSTRA, 20, 30,
                            {0, 0}, {19, 29}, make_walls(20, 30));
                        break;
                }
                break;
            }

            case UIEvent::SET_SORT_ALGO:
                state.reset_sorting((SortAlgo)ev.value, random_array(40));
                break;

            case UIEvent::SET_GRAPH_ALGO:
                state.reset_graph((GraphAlgo)ev.value);
                break;

            case UIEvent::SET_PATH_ALGO:
                state.reset_pathfinding((PathAlgo)ev.value, 20, 30,
                    {0, 0}, {19, 29}, make_walls(20, 30));
                break;

            case UIEvent::SPEED_UP:
                state.speed = std::min(state.speed + 5.0f, 60.0f);
                break;

            case UIEvent::SPEED_DOWN:
                state.speed = std::max(state.speed - 5.0f, 1.0f);
                break;

            default: break;
        }

        renderer.draw(state);
    }

    CloseWindow();
    return 0;
}
