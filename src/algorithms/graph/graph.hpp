#pragma once
#include <vector>
#include <functional>
#include <string>

struct GraphStep {
    int node;                        // node being visited
    std::vector<bool> visited;       // visited state of all nodes
    std::vector<int> queue_or_stack; // current BFS queue or DFS stack contents
    std::string label;
};

using GraphCallback = std::function<void(GraphStep)>;

// Adjacency list graph
struct Graph {
    int num_nodes;
    std::vector<std::vector<int>> adj;

    explicit Graph(int n) : num_nodes(n), adj(n) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
};

void bfs(const Graph& g, int start, GraphCallback cb);
void dfs(const Graph& g, int start, GraphCallback cb);
