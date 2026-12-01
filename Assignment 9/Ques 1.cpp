#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

void addEdge(vector<vector<int>>& adjMatrix, int u, int v, int weight = 1) {
    adjMatrix[u][v] = weight;
    adjMatrix[v][u] = weight;
}

void printMatrix(const vector<vector<int>>& adjMatrix) {
    int V = adjMatrix.size();
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cout << adjMatrix[i][j] << " ";
        }
        cout << "\n";
    }
}

// 1. Breadth First Search (BFS)
void bfs(int startVertex, const vector<vector<int>>& adjMatrix) {
    int V = adjMatrix.size();
    vector<bool> visited(V, false);
    queue<int> q;

    visited[startVertex] = true;
    q.push(startVertex);

    cout << "BFS traversal: ";

    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        cout << curr << " ";

        for (int neighbor = 0; neighbor < V; ++neighbor) {
            if (adjMatrix[curr][neighbor] != 0 && !visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    cout << "\n";
}

// 2. Depth First Search (DFS)
void dfsHelper(int curr, const vector<vector<int>>& adjMatrix, vector<bool>& visited) {
    visited[curr] = true;
    cout << curr << " ";

    int V = adjMatrix.size();
    for (int neighbor = 0; neighbor < V; ++neighbor) {
        if (adjMatrix[curr][neighbor] != 0 && !visited[neighbor]) {
            dfsHelper(neighbor, adjMatrix, visited);
        }
    }
}

void dfs(int startVertex, const vector<vector<int>>& adjMatrix) {
    int V = adjMatrix.size();
    vector<bool> visited(V, false);
    cout << "DFS traversal: ";
    dfsHelper(startVertex, adjMatrix, visited);
    cout << "\n";
}

// 3a. Minimum Spanning Tree - Kruskal's Algorithm
struct Edge {
    int u, v, weight;
};

int findParent(int v, vector<int>& parent) {
    if (parent[v] != v)
        parent[v] = findParent(parent[v], parent);
    return parent[v];
}

void unionSets(int u, int v, vector<int>& parent, vector<int>& rank) {
    int rootU = findParent(u, parent);
    int rootV = findParent(v, parent);
    if (rank[rootU] < rank[rootV]) {
        parent[rootU] = rootV;
    } else if (rank[rootU] > rank[rootV]) {
        parent[rootV] = rootU;
    } else {
        parent[rootV] = rootU;
        rank[rootU]++;
    }
}

void kruskalMST(const vector<vector<int>>& adjMatrix) {
    int V = adjMatrix.size();
    vector<Edge> edges;

    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (adjMatrix[i][j] != 0) {
                edges.push_back({i, j, adjMatrix[i][j]});
            }
        }
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });

    vector<int> parent(V), rank(V, 0);
    for (int i = 0; i < V; i++) parent[i] = i;

    cout << "Kruskal MST:\n";
    int totalWeight = 0;
    for (const auto& edge : edges) {
        if (findParent(edge.u, parent) != findParent(edge.v, parent)) {
            unionSets(edge.u, edge.v, parent, rank);
            cout << edge.u << " - " << edge.v << " (weight: " << edge.weight << ")\n";
            totalWeight += edge.weight;
        }
    }
    cout << "Total MST Weight: " << totalWeight << "\n";
}

// 3b. Minimum Spanning Tree - Prim's Algorithm (No Heap)
void primMST(int startVertex, const vector<vector<int>>& adjMatrix) {
    int V = adjMatrix.size();
    vector<int> key(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<bool> visited(V, false);

    key[startVertex] = 0;

    for (int count = 0; count < V; count++) {
        int u = -1;
        int minKey = INT_MAX;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (adjMatrix[u][v] != 0 && !visited[v] && adjMatrix[u][v] < key[v]) {
                key[v] = adjMatrix[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "Prim MST:\n";
    int totalWeight = 0;
    for (int i = 0; i < V; i++) {
        if (parent[i] != -1) {
            cout << parent[i] << " - " << i << " (weight: " << adjMatrix[i][parent[i]] << ")\n";
            totalWeight += adjMatrix[i][parent[i]];
        }
    }
    cout << "Total MST Weight: " << totalWeight << "\n";
}

// 4. Dijkstra's Shortest Path Algorithm (No Heap)
void dijkstra(int startVertex, const vector<vector<int>>& adjMatrix) {
    int V = adjMatrix.size();
    vector<int> dist(V, INT_MAX);
    vector<bool> visited(V, false);

    dist[startVertex] = 0;

    for (int count = 0; count < V; count++) {
        int u = -1;
        int minDist = INT_MAX;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (adjMatrix[u][v] != 0 && !visited[v] && dist[u] != INT_MAX &&
                dist[u] + adjMatrix[u][v] < dist[v]) {
                dist[v] = dist[u] + adjMatrix[u][v];
            }
        }
    }

    cout << "Dijkstra shortest paths from vertex " << startVertex << ":\n";
    for (int i = 0; i < V; i++) {
        cout << "To " << i << " : " << (dist[i] == INT_MAX ? -1 : dist[i]) << "\n";
    }
}

int main() {
    int V = 5;

    vector<vector<int>> adjMatrix(V, vector<int>(V, 0));

    addEdge(adjMatrix, 3, 4, 2);
    addEdge(adjMatrix, 0, 1, 4);
    addEdge(adjMatrix, 0, 4, 1);
    addEdge(adjMatrix, 1, 2, 3);
    addEdge(adjMatrix, 1, 3, 5);
    addEdge(adjMatrix, 1, 4, 2);
    addEdge(adjMatrix, 2, 3, 6);

    printMatrix(adjMatrix);
    cout << "\n";

    bfs(1, adjMatrix);
    dfs(1, adjMatrix);
    cout << "\n";

    kruskalMST(adjMatrix);
    cout << "\n";

    primMST(0, adjMatrix);
    cout << "\n";

    dijkstra(0, adjMatrix);

    return 0;
}