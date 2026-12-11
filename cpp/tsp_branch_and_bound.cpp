#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <vector>

using namespace std;

const int INF = 1e9;

// ==================== 1. Branch-and-Bound TSP (Reduced Cost Matrix) ====================
struct BBNode {
    vector<vector<int>> reducedMatrix;
    vector<int> path;
    int cost;   // Lower bound cost
    int vertex; // Current city
    int level;  // Number of edges visited (0 at root)

    bool operator>(const BBNode& other) const {
        return cost > other.cost;
    }
};

// Reduces each row and column so every row/col with finite entries has a 0, returning total reduction cost
int reduceMatrix(vector<vector<int>>& mat) {
    int n = static_cast<int>(mat.size());
    int reduction = 0;

    // Row reduction
    for (int i = 0; i < n; ++i) {
        int rowMin = INF;
        for (int j = 0; j < n; ++j) rowMin = min(rowMin, mat[i][j]);
        if (rowMin != INF && rowMin > 0) {
            reduction += rowMin;
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] != INF) mat[i][j] -= rowMin;
            }
        }
    }

    // Column reduction
    for (int j = 0; j < n; ++j) {
        int colMin = INF;
        for (int i = 0; i < n; ++i) colMin = min(colMin, mat[i][j]);
        if (colMin != INF && colMin > 0) {
            reduction += colMin;
            for (int i = 0; i < n; ++i) {
                if (mat[i][j] != INF) mat[i][j] -= colMin;
            }
        }
    }
    return reduction;
}

struct TSPResult {
    int minCost;
    vector<int> bestPath;
    long long nodesExplored;
};

TSPResult tspBranchAndBound(const vector<vector<int>>& costMatrix) {
    int n = static_cast<int>(costMatrix.size());
    if (n <= 1) return {0, {0, 0}, 1};

    priority_queue<BBNode, vector<BBNode>, greater<BBNode>> pq;

    BBNode root;
    root.reducedMatrix = costMatrix;
    for (int i = 0; i < n; ++i) root.reducedMatrix[i][i] = INF;
    root.cost = reduceMatrix(root.reducedMatrix);
    root.path = {0};
    root.vertex = 0;
    root.level = 0;
    pq.push(root);

    int bestCost = INF;
    vector<int> bestPath;
    long long nodesExplored = 0;

    while (!pq.empty()) {
        BBNode curr = pq.top();
        pq.pop();
        nodesExplored++;

        // Prune if lower bound already exceeds or equals best complete tour found
        if (curr.cost >= bestCost) continue;

        if (curr.level == n - 1) {
            int returnEdge = costMatrix[curr.vertex][0];
            if (returnEdge < INF) {
                int totalCost = curr.cost;
                if (totalCost < bestCost) {
                    bestCost = totalCost;
                    bestPath = curr.path;
                    bestPath.push_back(0);
                }
            }
            continue;
        }

        for (int nextCity = 0; nextCity < n; ++nextCity) {
            if (curr.reducedMatrix[curr.vertex][nextCity] == INF) continue;

            BBNode child;
            child.reducedMatrix = curr.reducedMatrix;
            int edgeReducedCost = curr.reducedMatrix[curr.vertex][nextCity];

            // Mark outgoing row and incoming column as INF
            for (int k = 0; k < n; ++k) {
                child.reducedMatrix[curr.vertex][k] = INF;
                child.reducedMatrix[k][nextCity] = INF;
            }
            // Prevent premature return to start city before visiting all cities
            child.reducedMatrix[nextCity][0] = INF;

            int childReduction = reduceMatrix(child.reducedMatrix);
            child.cost = curr.cost + edgeReducedCost + childReduction;

            if (child.cost < bestCost) {
                child.path = curr.path;
                child.path.push_back(nextCity);
                child.vertex = nextCity;
                child.level = curr.level + 1;
                pq.push(move(child));
            }
        }
    }
    return {bestCost, bestPath, nodesExplored};
}

// ==================== 2. Straightforward Brute-Force TSP ====================
TSPResult tspBruteForce(const vector<vector<int>>& costMatrix) {
    int n = static_cast<int>(costMatrix.size());
    if (n <= 1) return {0, {0, 0}, 1};

    vector<int> cities;
    for (int i = 1; i < n; ++i) cities.push_back(i);

    int bestCost = INF;
    vector<int> bestPath;
    long long toursChecked = 0;

    do {
        toursChecked++;
        int currCost = 0;
        int prev = 0;
        bool valid = true;
        for (int c : cities) {
            if (costMatrix[prev][c] >= INF) { valid = false; break; }
            currCost += costMatrix[prev][c];
            prev = c;
        }
        if (valid && costMatrix[prev][0] < INF) {
            currCost += costMatrix[prev][0];
            if (currCost < bestCost) {
                bestCost = currCost;
                bestPath = {0};
                bestPath.insert(bestPath.end(), cities.begin(), cities.end());
                bestPath.push_back(0);
            }
        }
    } while (next_permutation(cities.begin(), cities.end()));

    return {bestCost, bestPath, toursChecked};
}

void printTour(const vector<int>& path) {
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i] << (i + 1 < path.size() ? " -> " : "");
    }
    cout << "\n";
}

int main() {
    cout << "=== Traveling Salesperson Problem: Branch-and-Bound vs Brute Force ===\n\n";

    // Test Case 1: Normal 4-city asymmetric cost matrix
    vector<vector<int>> g1 = {
        {INF, 10, 15, 20},
        {5, INF, 9, 10},
        {6, 13, INF, 12},
        {8, 8, 9, INF}
    };
    auto bb1 = tspBranchAndBound(g1);
    auto bf1 = tspBruteForce(g1);
    cout << "[Test Case 1: Normal 4-City Asymmetric Matrix]\n";
    cout << "Branch-and-Bound Cost: " << bb1.minCost << " | Tour: "; printTour(bb1.bestPath);
    cout << "Brute Force Cost     : " << bf1.minCost << " | Tour: "; printTour(bf1.bestPath);
    cout << "Nodes Explored (BB vs BF): " << bb1.nodesExplored << " vs " << bf1.nodesExplored
         << " | Match: " << (bb1.minCost == bf1.minCost ? "PASS" : "FAIL") << "\n\n";

    // Test Case 2: Boundary 2-city trivial tour
    vector<vector<int>> g2 = {
        {INF, 25},
        {15, INF}
    };
    auto bb2 = tspBranchAndBound(g2);
    auto bf2 = tspBruteForce(g2);
    cout << "[Test Case 2: Boundary 2-City Matrix]\n";
    cout << "Branch-and-Bound Cost: " << bb2.minCost << " | Tour: "; printTour(bb2.bestPath);
    cout << "Match: " << (bb2.minCost == bf2.minCost ? "PASS" : "FAIL") << "\n\n";

    // Test Case 3: Special 5-city symmetric matrix with disconnected edge (INF)
    vector<vector<int>> g3 = {
        {INF, 20, 30, 10, 11},
        {15, INF, 16, 4, 2},
        {3, 5, INF, 2, 4},
        {19, 6, 18, INF, 3},
        {16, 4, 7, 16, INF}
    };
    auto bb3 = tspBranchAndBound(g3);
    auto bf3 = tspBruteForce(g3);
    cout << "[Test Case 3: Special 5-City Matrix]\n";
    cout << "Branch-and-Bound Cost: " << bb3.minCost << " | Tour: "; printTour(bb3.bestPath);
    cout << "Brute Force Cost     : " << bf3.minCost << " | Tour: "; printTour(bf3.bestPath);
    cout << "Nodes Explored (BB vs BF): " << bb3.nodesExplored << " vs " << bf3.nodesExplored
         << " | Match: " << (bb3.minCost == bf3.minCost ? "PASS" : "FAIL") << "\n\n";

    // Performance Benchmark on small inputs n = 4..11
    cout << "=== Performance Benchmark (ms) ===\n";
    cout << left << setw(8) << "Cities" << setw(16) << "BruteForce(ms)"
         << setw(18) << "BranchBound(ms)" << setw(14) << "BB_Nodes" << "Match\n";
    mt19937 rng(99);
    uniform_int_distribution<int> weightDist(5, 80);

    for (int n = 4; n <= 11; ++n) {
        vector<vector<int>> mat(n, vector<int>(n, INF));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i != j) mat[i][j] = weightDist(rng);
            }
        }

        auto t1 = chrono::high_resolution_clock::now();
        auto r_bf = tspBruteForce(mat);
        auto t2 = chrono::high_resolution_clock::now();

        auto t3 = chrono::high_resolution_clock::now();
        auto r_bb = tspBranchAndBound(mat);
        auto t4 = chrono::high_resolution_clock::now();

        cout << left << setw(8) << n
             << setw(16) << fixed << setprecision(3) << chrono::duration<double, milli>(t2 - t1).count()
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t4 - t3).count()
             << setw(14) << r_bb.nodesExplored
             << (r_bf.minCost == r_bb.minCost ? "PASS" : "FAIL") << "\n";
    }
    return 0;
}
