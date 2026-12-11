#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

// Brute-Force Pattern Matching: O(n * m) worst case
vector<int> bruteForceSearch(const string& text, const string& pattern) {
    vector<int> matches;
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());
    if (m == 0 || m > n) return matches;

    for (int i = 0; i <= n - m; ++i) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j]) {
            j++;
        }
        if (j == m) matches.push_back(i);
    }
    return matches;
}

// Preprocess Bad Character Table (last occurrence of every ASCII char in pattern)
vector<int> buildBadCharTable(const string& pattern) {
    vector<int> badChar(256, -1);
    for (int i = 0; i < static_cast<int>(pattern.size()); ++i) {
        badChar[static_cast<unsigned char>(pattern[i])] = i;
    }
    return badChar;
}

// Preprocess Good Suffix Shift Table using strong good-suffix preprocessing
vector<int> buildGoodSuffixTable(const string& pattern) {
    int m = static_cast<int>(pattern.size());
    vector<int> shift(m + 1, 0);
    vector<int> bpos(m + 1, 0);

    int i = m, j = m + 1;
    bpos[i] = j;

    // Case 1: Suffix matches another occurrence inside the pattern
    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0) shift[j] = j - i;
            j = bpos[j];
        }
        i--;
        j--;
        bpos[i] = j;
    }

    // Case 2: A prefix of pattern matches a suffix of the matched suffix
    j = bpos[0];
    for (i = 0; i <= m; ++i) {
        if (shift[i] == 0) shift[i] = j;
        if (i == j) j = bpos[j];
    }
    return shift;
}

// Boyer-Moore Pattern Matching combining Bad-Character and Good-Suffix heuristics
vector<int> boyerMooreSearch(const string& text, const string& pattern) {
    vector<int> matches;
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());
    if (m == 0 || m > n) return matches;

    vector<int> badChar = buildBadCharTable(pattern);
    vector<int> goodSuffix = buildGoodSuffixTable(pattern);

    int s = 0; // s is shift of the pattern relative to text
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[s + j]) {
            j--;
        }
        if (j < 0) {
            matches.push_back(s);
            s += goodSuffix[0];
        } else {
            int bcShift = j - badChar[static_cast<unsigned char>(text[s + j])];
            int gsShift = goodSuffix[j + 1];
            s += max({1, bcShift, gsShift});
        }
    }
    return matches;
}

void printMatches(const vector<int>& matches) {
    if (matches.empty()) {
        cout << "None";
    } else {
        for (size_t i = 0; i < matches.size(); ++i) {
            cout << matches[i] << (i + 1 < matches.size() ? ", " : "");
        }
    }
    cout << "\n";
}

int main() {
    cout << "=== Boyer-Moore Pattern Matching vs Brute Force ===\n\n";

    // Test Case 1: Normal natural-language text with multiple occurrences
    string t1 = "THIS IS A TEST TEXT FOR BOYER MOORE TEST";
    string p1 = "TEST";
    auto bm1 = boyerMooreSearch(t1, p1);
    auto bf1 = bruteForceSearch(t1, p1);
    cout << "[Test Case 1: Normal Multiple Occurrences]\n";
    cout << "Text   : " << t1 << "\nPattern: " << p1 << "\nMatches at indices: ";
    printMatches(bm1);
    cout << "Matches Brute Force: " << (bm1 == bf1 ? "PASS" : "FAIL") << "\n\n";

    // Test Case 2: Boundary - Pattern longer than text / No match / Empty pattern
    string t2 = "ALGO";
    string p2 = "ALGORITHM";
    auto bm2 = boyerMooreSearch(t2, p2);
    auto bf2 = bruteForceSearch(t2, p2);
    cout << "[Test Case 2: Boundary - Pattern Longer Than Text]\n";
    cout << "Text: " << t2 << " | Pattern: " << p2 << "\nMatches: ";
    printMatches(bm2);
    cout << "Matches Brute Force: " << (bm2 == bf2 ? "PASS" : "FAIL") << "\n\n";

    // Test Case 3: Special - Overlapping matches in repetitive DNA-like string
    string t3 = "AABAACAADAABAABA";
    string p3 = "AABA";
    auto bm3 = boyerMooreSearch(t3, p3);
    auto bf3 = bruteForceSearch(t3, p3);
    cout << "[Test Case 3: Special - Overlapping Occurrences]\n";
    cout << "Text   : " << t3 << "\nPattern: " << p3 << "\nMatches at indices: ";
    printMatches(bm3);
    cout << "Matches Brute Force: " << (bm3 == bf3 ? "PASS" : "FAIL") << "\n\n";

    // Benchmark on random text over large alphabet (e.g., ASCII uppercase A-Z)
    cout << "=== Performance Benchmark (ms, Pattern length m = 20) ===\n";
    cout << left << setw(12) << "TextLen(n)" << setw(18) << "BruteForce(ms)"
         << setw(18) << "BoyerMoore(ms)" << "Matches\n";
    mt19937 rng(42);
    uniform_int_distribution<int> charDist('A', 'Z');
    string pat(20, 'A');
    for (char& c : pat) c = static_cast<char>(charDist(rng));

    for (int n : {10000, 50000, 100000, 250000, 500000, 1000000}) {
        string text(n, 'A');
        for (int i = 0; i < n; ++i) text[i] = static_cast<char>(charDist(rng));
        // Plant pattern periodically so matches exist
        for (int pos = 500; pos + 20 < n; pos += 50000) {
            copy(pat.begin(), pat.end(), text.begin() + pos);
        }

        auto t_start1 = chrono::high_resolution_clock::now();
        auto r1 = bruteForceSearch(text, pat);
        auto t_end1 = chrono::high_resolution_clock::now();

        auto t_start2 = chrono::high_resolution_clock::now();
        auto r2 = boyerMooreSearch(text, pat);
        auto t_end2 = chrono::high_resolution_clock::now();

        cout << left << setw(12) << n
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t_end1 - t_start1).count()
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t_end2 - t_start2).count()
             << (r1 == r2 ? to_string(r2.size()) + " (PASS)" : "FAIL") << "\n";
    }
    return 0;
}
