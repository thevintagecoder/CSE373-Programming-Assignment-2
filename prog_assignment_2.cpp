#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;

// --- Task 1: LCS and Distance Computation --- 

/**
 * Computes the length of the Longest Common Subsequence between two strings.
 */
int lcs_length(const string& a, const string& b) {
    int n = a.size();
    int m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            // If characters match, we add 1 to the diagonal value
            if (a[i - 1] == b[j - 1])
                dp[i][j] = 1 + dp[i - 1][j - 1];
            else
                // Otherwise, we take the maximum from left or top cell
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[n][m];
}

/**
 * This calculates distance based on the formula: 
 * (len(u) + len(v)) - 2 * LCS_len(u, v) 
 */
int lcs_distance(const string& a, const string& b) {
    int lcs = lcs_length(a, b);
    return (a.length() + b.length()) - 2 * lcs;
}

// --- Task 3: Minimum Spanning Tree using Prim's --- 

/**
 * This computes MST total weight using a Priority Queue (Min-Heap). 
 * Returns -1 if the graph is disconnected. 
 */
long long prim_mst(int n, const vector<vector<pair<int, int>>>& graph) {
    if (n == 0) return 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<bool> visited(n + 1, false);
    long long total_weight = 0;
    int edges_included = 0;

    // Starting Prim's from the first node (usually node 1)
    pq.push({0, 1}); 

    while (!pq.empty()) {
        int w = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;

        visited[u] = true;
        total_weight += w;
        edges_included++;

        for (auto& edge : graph[u]) {
            if (!visited[edge.first]) {
                pq.push({edge.second, edge.first});
            }
        }
    }

    // Checking if we managed to visit all N cities 
    return (edges_included == n) ? total_weight : -1;
}

// --- Task 4: Dijkstra's Algorithm and Path Reconstruction --- 

/**
 * Finding shortest path from source to target. 
 * Returns vector of distances and fills parent array for path reconstruction. 
 */
vector<long long> dijkstra(int n, int source, const vector<vector<pair<int, int>>>& graph, vector<int>& parent) {
    const long long INF = 1e18; // Use a very large value for unreachable nodes
    vector<long long> dist(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (auto& edge : graph[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u; // 
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    
    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<string> cityNames(N + 1);
    for (int i = 0; i < N; i++) {
        int id;
        string name;
        cin >> id >> name;
        cityNames[id] = name;
    }

    // Adjacency List: graph[u] = { (neighbor, weight) } 
    vector<vector<pair<int, int>>> graph(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        int weight = lcs_distance(cityNames[u], cityNames[v]);
        graph[u].push_back({v, weight});
        graph[v].push_back({u, weight}); 
    }

    int source, target;
    cin >> source >> target;

    // --- Output Results --- 

    // Line 1: MST Cost 
    cout << prim_mst(N, graph) << endl;

    // Line 2 & 3: Dijkstra Distance and Path Reconstruction 
    vector<int> parent(N + 1, -1);
    vector<long long> dists = dijkstra(N, source, graph, parent);

    if (dists[target] >= 1e18) {
        // If target is unreachable 
        cout << -1 << endl << -1 << endl;
    } else {
        cout << dists[target] << endl;

        // Reconstruct path using the parent pointers 
        vector<int> path;
        for (int curr = target; curr != -1; curr = parent[curr]) {
            path.push_back(curr);
        }
        reverse(path.begin(), path.end());

        for (int i = 0; i < path.size(); i++) {
            cout << path[i] << (i == (int)path.size() - 1 ? "" : " ");
        }
        cout << endl;
    }

    return 0;
}