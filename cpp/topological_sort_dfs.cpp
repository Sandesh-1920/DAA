#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <stack>
#include <vector>

using namespace std;

// State tracking for DFS cycle detection: 0 = Unvisited, 1 = Visiting (in stack), 2 = Visited
bool dfsUtil(int u, const vector<vector<int>>& adj, vector<int>& state, stack<int>& st) {
    state[u] = 1; // Mark current node as visiting
    for (int v : adj[u]) {
        if (state[v] == 1) {
            return false; // Back-edge detected -> cycle exists!
        }
        if (state[v] == 0) {
            if (!dfsUtil(v, adj, state, st)) return false;
        }
    }
    state[u] = 2; // Finished exploring all descendants
    st.push(u);   // Push to stack in post-order
    return true;
}

// Primary Algorithm: DFS-based Topological Sort
vector<int> topologicalSortDFS(int V, const vector<vector<int>>& adj, bool& hasCycle) {
    vector<int> state(V, 0);
    stack<int> st;
    hasCycle = false;

    for (int i = 0; i < V; ++i) {
        if (state[i] == 0) {
            if (!dfsUtil(i, adj, state, st)) {
                hasCycle = true;
                return {};
            }
        }
    }

    vector<int> order;
    order.reserve(V);
    while (!st.empty()) {
        order.push_back(st.top());
        st.pop();
    }
    return order;
}

// Alternative Approach: Kahn's Algorithm (BFS using in-degree)
vector<int> topologicalSortKahn(int V, const vector<vector<int>>& adj, bool& hasCycle) {
    vector<int> indegree(V, 0);
    for (int u = 0; u < V; ++u) {
        for (int v : adj[u]) indegree[v]++;
    }

    queue<int> q;
    for (int i = 0; i < V; ++i) {
        if (indegree[i] == 0) q.push(i);
    }

    vector<int> order;
    order.reserve(V);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            if (--indegree[v] == 0) q.push(v);
        }
    }

    hasCycle = (static_cast<int>(order.size()) != V);
    if (hasCycle) return {};
    return order;
}

// Verify that every edge u -> v satisfies pos[u] < pos[v]
bool verifyTopoOrder(int V, const vector<vector<int>>& adj, const vector<int>& order) {
    if (static_cast<int>(order.size()) != V) return false;
    vector<int> pos(V);
    for (int i = 0; i < V; ++i) pos[order[i]] = i;
    for (int u = 0; u < V; ++u) {
        for (int v : adj[u]) {
            if (pos[u] >= pos[v]) return false;
        }
    }
    return true;
}

void printOrder(const vector<int>& order) {
    for (size_t i = 0; i < order.size(); ++i) {
        cout << order[i] << (i + 1 < order.size() ? " -> " : "");
    }
    cout << "\n";
}

int main() {
    cout << "=== Topological Sorting (DFS vs Kahn's BFS) ===\n\n";

    // Test Case 1: Normal 6-vertex DAG (standard textbook example)
    int V1 = 6;
    vector<vector<int>> adj1(V1);
    adj1[5] = {2, 0};
    adj1[4] = {0, 1};
    adj1[2] = {3};
    adj1[3] = {1};
    bool cyc1 = false;
    auto ord1_dfs = topologicalSortDFS(V1, adj1, cyc1);
    auto ord1_kahn = topologicalSortKahn(V1, adj1, cyc1);
    cout << "[Test Case 1: Normal 6-Vertex DAG]\n";
    cout << "DFS Order : "; printOrder(ord1_dfs);
    cout << "Kahn Order: "; printOrder(ord1_kahn);
    cout << "Valid DAG Order: " << (verifyTopoOrder(V1, adj1, ord1_dfs) ? "PASS" : "FAIL") << "\n\n";

    // Test Case 2: Boundary case - Disconnected vertices (no edges) & Single vertex
    int V2 = 4;
    vector<vector<int>> adj2(V2);
    bool cyc2 = false;
    auto ord2_dfs = topologicalSortDFS(V2, adj2, cyc2);
    cout << "[Test Case 2: Boundary - 4 Disconnected Vertices (0 edges)]\n";
    cout << "DFS Order : "; printOrder(ord2_dfs);
    cout << "Valid DAG Order: " << (verifyTopoOrder(V2, adj2, ord2_dfs) ? "PASS" : "FAIL") << "\n\n";

    // Test Case 3: Special case - Cyclic Directed Graph (Not a DAG)
    int V3 = 4;
    vector<vector<int>> adj3(V3);
    adj3[0] = {1};
    adj3[1] = {2};
    adj3[2] = {3};
    adj3[3] = {1}; // Back-edge 3 -> 1 creates cycle 1->2->3->1
    bool cyc3_dfs = false, cyc3_kahn = false;
    topologicalSortDFS(V3, adj3, cyc3_dfs);
    topologicalSortKahn(V3, adj3, cyc3_kahn);
    cout << "[Test Case 3: Special Case - Graph with Cycle 1->2->3->1]\n";
    cout << "DFS Cycle Detected : " << (cyc3_dfs ? "YES (PASS)" : "NO (FAIL)") << "\n";
    cout << "Kahn Cycle Detected: " << (cyc3_kahn ? "YES (PASS)" : "NO (FAIL)") << "\n\n";

    // Benchmark on random sparse/dense DAGs
    cout << "=== Performance Benchmark (ms) ===\n";
    cout << left << setw(10) << "Vertices" << setw(12) << "Edges"
         << setw(16) << "DFS(ms)" << setw(16) << "Kahn(ms)" << "Valid\n";
    mt19937 rng(42);
    for (int V : {1000, 5000, 10000, 25000, 50000, 100000}) {
        vector<vector<int>> adj(V);
        long long E = 0;
        // Generate guaranteed DAG by only adding edges u -> v with u < v
        uniform_int_distribution<int> degDist(2, 6);
        for (int u = 0; u < V - 1; ++u) {
            int d = degDist(rng);
            uniform_int_distribution<int> targetDist(u + 1, min(V - 1, u + 50));
            for (int k = 0; k < d; ++k) {
                adj[u].push_back(targetDist(rng));
                E++;
            }
        }
        bool c1 = false, c2 = false;
        auto t1 = chrono::high_resolution_clock::now();
        auto r1 = topologicalSortDFS(V, adj, c1);
        auto t2 = chrono::high_resolution_clock::now();

        auto t3 = chrono::high_resolution_clock::now();
        auto r2 = topologicalSortKahn(V, adj, c2);
        auto t4 = chrono::high_resolution_clock::now();

        cout << left << setw(10) << V << setw(12) << E
             << setw(16) << fixed << setprecision(3) << chrono::duration<double, milli>(t2 - t1).count()
             << setw(16) << fixed << setprecision(3) << chrono::duration<double, milli>(t4 - t3).count()
             << (!c1 && !c2 && verifyTopoOrder(V, adj, r1) && verifyTopoOrder(V, adj, r2) ? "PASS" : "FAIL") << "\n";
    }
    return 0;
}
