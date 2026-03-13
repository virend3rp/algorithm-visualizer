#include "graph.hpp"
#include <queue>
#include <stack>

void bfs(const Graph& g, int start, GraphCallback cb) {
    std::vector<bool> visited(g.num_nodes, false);
    std::queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int node = q.front(); q.pop();

        GraphStep step;
        step.node = node;
        step.visited = visited;
        step.label = "BFS: visiting node " + std::to_string(node);
        // snapshot queue
        std::queue<int> tmp = q;
        while (!tmp.empty()) { step.queue_or_stack.push_back(tmp.front()); tmp.pop(); }
        cb(step);

        for (int neighbor : g.adj[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}

void dfs(const Graph& g, int start, GraphCallback cb) {
    std::vector<bool> visited(g.num_nodes, false);
    std::stack<int> s;
    s.push(start);

    while (!s.empty()) {
        int node = s.top(); s.pop();
        if (visited[node]) continue;
        visited[node] = true;

        GraphStep step;
        step.node = node;
        step.visited = visited;
        step.label = "DFS: visiting node " + std::to_string(node);
        std::stack<int> tmp = s;
        while (!tmp.empty()) { step.queue_or_stack.push_back(tmp.top()); tmp.pop(); }
        cb(step);

        for (int neighbor : g.adj[node]) {
            if (!visited[neighbor]) s.push(neighbor);
        }
    }
}
