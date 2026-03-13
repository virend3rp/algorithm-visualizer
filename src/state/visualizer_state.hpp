#pragma once
#include <vector>
#include <string>
#include "../algorithms/sorting/sorting.hpp"
#include "../algorithms/graph/graph.hpp"
#include "../algorithms/pathfinding/pathfinding.hpp"

enum class Mode { SORTING, GRAPH, PATHFINDING };
enum class SortAlgo { BUBBLE, MERGE, QUICK };
enum class GraphAlgo { BFS, DFS };
enum class PathAlgo { DIJKSTRA, ASTAR };

struct VisualizerState {
    Mode mode = Mode::SORTING;

    // --- Sorting ---
    SortAlgo sort_algo = SortAlgo::BUBBLE;
    std::vector<SortStep> sort_steps;
    int sort_step_idx = 0;

    // --- Graph ---
    GraphAlgo graph_algo = GraphAlgo::BFS;
    std::vector<GraphStep> graph_steps;
    int graph_step_idx = 0;
    Graph graph{0};

    // --- Pathfinding ---
    PathAlgo path_algo = PathAlgo::DIJKSTRA;
    std::vector<PathStep> path_steps;
    int path_step_idx = 0;

    // --- Playback ---
    bool playing = false;
    float speed = 10.0f;   // steps per second
    float timer = 0.0f;

    std::string status_label;

    void reset_sorting(SortAlgo algo, std::vector<int> arr);
    void reset_graph(GraphAlgo algo);
    void reset_pathfinding(PathAlgo algo, int rows, int cols,
                           Cell start, Cell end,
                           const std::vector<std::vector<bool>>& walls);

    void step_forward();
    void toggle_play() { playing = !playing; }
    bool is_done() const;
    void update(float dt);
};
