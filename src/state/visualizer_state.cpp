#include "visualizer_state.hpp"
#include <random>

void VisualizerState::reset_sorting(SortAlgo algo, std::vector<int> arr) {
    sort_algo = algo;
    sort_steps.clear();
    sort_step_idx = 0;
    playing = false;

    auto cb = [this](SortStep s){ sort_steps.push_back(s); };
    switch (algo) {
        case SortAlgo::BUBBLE: bubble_sort(arr, cb); break;
        case SortAlgo::MERGE:  merge_sort(arr, cb);  break;
        case SortAlgo::QUICK:  quick_sort(arr, cb);  break;
    }
    if (!sort_steps.empty()) status_label = sort_steps[0].label;
}

void VisualizerState::reset_graph(GraphAlgo algo) {
    graph_algo = algo;
    graph_steps.clear();
    graph_step_idx = 0;
    playing = false;

    // Build a sample 7-node graph
    graph = Graph(7);
    graph.add_edge(0, 1); graph.add_edge(0, 2);
    graph.add_edge(1, 3); graph.add_edge(1, 4);
    graph.add_edge(2, 5); graph.add_edge(2, 6);

    auto cb = [this](GraphStep s){ graph_steps.push_back(s); };
    switch (algo) {
        case GraphAlgo::BFS: bfs(graph, 0, cb); break;
        case GraphAlgo::DFS: dfs(graph, 0, cb); break;
    }
    if (!graph_steps.empty()) status_label = graph_steps[0].label;
}

void VisualizerState::reset_pathfinding(PathAlgo algo, int rows, int cols,
                                         Cell start, Cell end,
                                         const std::vector<std::vector<bool>>& walls)
{
    path_algo = algo;
    path_steps.clear();
    path_step_idx = 0;
    playing = false;

    auto cb = [this](PathStep s){ path_steps.push_back(s); };
    switch (algo) {
        case PathAlgo::DIJKSTRA: dijkstra(rows, cols, start, end, walls, cb); break;
        case PathAlgo::ASTAR:    astar(rows, cols, start, end, walls, cb);    break;
    }
    if (!path_steps.empty()) status_label = path_steps[0].label;
}

void VisualizerState::step_forward() {
    switch (mode) {
        case Mode::SORTING:
            if (sort_step_idx < (int)sort_steps.size() - 1) {
                sort_step_idx++;
                status_label = sort_steps[sort_step_idx].label;
            } else { playing = false; }
            break;
        case Mode::GRAPH:
            if (graph_step_idx < (int)graph_steps.size() - 1) {
                graph_step_idx++;
                status_label = graph_steps[graph_step_idx].label;
            } else { playing = false; }
            break;
        case Mode::PATHFINDING:
            if (path_step_idx < (int)path_steps.size() - 1) {
                path_step_idx++;
                status_label = path_steps[path_step_idx].label;
            } else { playing = false; }
            break;
    }
}

bool VisualizerState::is_done() const {
    switch (mode) {
        case Mode::SORTING:     return sort_step_idx >= (int)sort_steps.size() - 1;
        case Mode::GRAPH:       return graph_step_idx >= (int)graph_steps.size() - 1;
        case Mode::PATHFINDING: return path_step_idx >= (int)path_steps.size() - 1;
    }
    return false;
}

void VisualizerState::update(float dt) {
    if (!playing || is_done()) return;
    timer += dt;
    float interval = 1.0f / speed;
    while (timer >= interval && !is_done()) {
        step_forward();
        timer -= interval;
    }
}
