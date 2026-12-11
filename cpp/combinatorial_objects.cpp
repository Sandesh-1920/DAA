#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// 1. Generate all permutations using backtracking (swap method)
void generatePermutationsBT(vector<int>& arr, int idx, vector<vector<int>>& out) {
    if (idx == static_cast<int>(arr.size())) {
        out.push_back(arr);
        return;
    }
    for (int i = idx; i < static_cast<int>(arr.size()); ++i) {
        swap(arr[idx], arr[i]);
        generatePermutationsBT(arr, idx + 1, out);
        swap(arr[idx], arr[i]);
    }
}

// Iterative lexicographic permutation generator (alternative approach)
void generatePermutationsIter(vector<int> arr, vector<vector<int>>& out) {
    sort(arr.begin(), arr.end());
    do {
        out.push_back(arr);
    } while (next_permutation(arr.begin(), arr.end()));
}

// 2. Generate all combinations C(n, k) using backtracking
void generateCombinationsBT(const vector<int>& arr, int k, int start,
                            vector<int>& current, vector<vector<int>>& out) {
    if (static_cast<int>(current.size()) == k) {
        out.push_back(current);
        return;
    }
    // Prune when remaining elements are fewer than needed
    for (int i = start; i <= static_cast<int>(arr.size()) - (k - static_cast<int>(current.size())); ++i) {
        current.push_back(arr[i]);
        generateCombinationsBT(arr, k, i + 1, current, out);
        current.pop_back();
    }
}

// 3a. Generate all subsets (power set) using recursive include/exclude backtracking
void generateSubsetsBT(const vector<int>& arr, int idx,
                       vector<int>& current, vector<vector<int>>& out) {
    if (idx == static_cast<int>(arr.size())) {
        out.push_back(current);
        return;
    }
    // Exclude arr[idx]
    generateSubsetsBT(arr, idx + 1, current, out);
    // Include arr[idx]
    current.push_back(arr[idx]);
    generateSubsetsBT(arr, idx + 1, current, out);
    current.pop_back();
}

// 3b. Generate all subsets using iterative bitmasking (alternative approach)
void generateSubsetsBitmask(const vector<int>& arr, vector<vector<int>>& out) {
    int n = static_cast<int>(arr.size());
    int total = 1 << n;
    for (int mask = 0; mask < total; ++mask) {
        vector<int> subset;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) subset.push_back(arr[i]);
        }
        out.push_back(move(subset));
    }
}

void printCollection(const vector<vector<int>>& col, const string& title) {
    cout << title << " (count = " << col.size() << "): ";
    for (size_t i = 0; i < col.size(); ++i) {
        cout << "{";
        for (size_t j = 0; j < col[i].size(); ++j) {
            cout << col[i][j] << (j + 1 < col[i].size() ? "," : "");
        }
        cout << "}" << (i + 1 < col.size() ? " " : "");
    }
    cout << "\n";
}

int main() {
    cout << "=== Generating Combinatorial Objects ===\n\n";

    // Test Case 1: Normal case {1, 2, 3}, k = 2
    vector<int> tc1 = {1, 2, 3};
    vector<vector<int>> perms1, combs1, subs1;
    vector<int> cur;
    generatePermutationsBT(tc1, 0, perms1);
    generateCombinationsBT(tc1, 2, 0, cur, combs1);
    generateSubsetsBT(tc1, 0, cur, subs1);
    cout << "[Test Case 1: Normal Input {1, 2, 3}, k = 2]\n";
    printCollection(perms1, "Permutations");
    printCollection(combs1, "Combinations C(3,2)");
    printCollection(subs1, "Subsets (Power Set)");
    cout << "\n";

    // Test Case 2: Boundary case - empty set {} and k = 0
    vector<int> tc2 = {};
    vector<vector<int>> perms2, combs2, subs2;
    generatePermutationsBT(tc2, 0, perms2);
    generateCombinationsBT(tc2, 0, 0, cur, combs2);
    generateSubsetsBT(tc2, 0, cur, subs2);
    cout << "[Test Case 2: Boundary Empty Input {}, k = 0]\n";
    printCollection(perms2, "Permutations");
    printCollection(combs2, "Combinations C(0,0)");
    printCollection(subs2, "Subsets");
    cout << "\n";

    // Test Case 3: Special case - single element {42} and k > n
    vector<int> tc3 = {42};
    vector<vector<int>> perms3, combs3_valid, combs3_invalid, subs3;
    generatePermutationsBT(tc3, 0, perms3);
    generateCombinationsBT(tc3, 1, 0, cur, combs3_valid);
    generateCombinationsBT(tc3, 2, 0, cur, combs3_invalid);
    generateSubsetsBT(tc3, 0, cur, subs3);
    cout << "[Test Case 3: Special Single Element {42} & k > n]\n";
    printCollection(perms3, "Permutations");
    printCollection(combs3_valid, "Combinations C(1,1)");
    printCollection(combs3_invalid, "Combinations C(1,2) [k > n]");
    printCollection(subs3, "Subsets");
    cout << "\n";

    // Benchmark: Backtracking vs Iterative Bitmask (Subsets) & Backtracking vs Lexicographic (Permutations)
    cout << "=== Performance Benchmark: Subsets (ms) ===\n";
    cout << left << setw(8) << "n" << setw(14) << "2^n"
         << setw(18) << "RecursiveBT(ms)" << setw(18) << "BitmaskIter(ms)" << "\n";
    for (int n : {10, 12, 14, 16, 18, 20}) {
        vector<int> arr(n);
        for (int i = 0; i < n; ++i) arr[i] = i + 1;

        vector<vector<int>> out1, out2;
        out1.reserve(1 << n);
        out2.reserve(1 << n);
        vector<int> tmp;

        auto t1 = chrono::high_resolution_clock::now();
        generateSubsetsBT(arr, 0, tmp, out1);
        auto t2 = chrono::high_resolution_clock::now();

        auto t3 = chrono::high_resolution_clock::now();
        generateSubsetsBitmask(arr, out2);
        auto t4 = chrono::high_resolution_clock::now();

        cout << left << setw(8) << n << setw(14) << (1 << n)
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t2 - t1).count()
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t4 - t3).count() << "\n";
    }

    cout << "\n=== Performance Benchmark: Permutations (ms) ===\n";
    cout << left << setw(8) << "n" << setw(14) << "n!"
         << setw(18) << "SwapBT(ms)" << setw(18) << "LexIter(ms)" << "\n";
    for (int n : {5, 6, 7, 8, 9, 10}) {
        vector<int> arr(n);
        long long fact = 1;
        for (int i = 0; i < n; ++i) {
            arr[i] = i + 1;
            fact *= (i + 1);
        }
        vector<vector<int>> out1, out2;
        out1.reserve(fact);
        out2.reserve(fact);

        auto t1 = chrono::high_resolution_clock::now();
        generatePermutationsBT(arr, 0, out1);
        auto t2 = chrono::high_resolution_clock::now();

        auto t3 = chrono::high_resolution_clock::now();
        generatePermutationsIter(arr, out2);
        auto t4 = chrono::high_resolution_clock::now();

        cout << left << setw(8) << n << setw(14) << fact
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t2 - t1).count()
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t4 - t3).count() << "\n";
    }
    return 0;
}
