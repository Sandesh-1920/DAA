#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

using namespace std;

// ==================== 1. Skip List Implementation ====================
class SkipList {
    struct Node {
        int key;
        vector<Node*> forward;
        Node(int k, int level) : key(k), forward(level + 1, nullptr) {}
    };

    int maxLevel;
    float p;
    int currentLevel;
    Node* header;
    mt19937 rng;
    uniform_real_distribution<float> dist;

    int randomLevel() {
        int lvl = 0;
        while (dist(rng) < p && lvl < maxLevel) {
            lvl++;
        }
        return lvl;
    }

public:
    SkipList(int maxLvl = 16, float prob = 0.5f, unsigned int seed = 42)
        : maxLevel(maxLvl), p(prob), currentLevel(0), rng(seed), dist(0.0f, 1.0f) {
        header = new Node(numeric_limits<int>::min(), maxLevel);
    }

    ~SkipList() {
        Node* curr = header->forward[0];
        delete header;
        while (curr != nullptr) {
            Node* nxt = curr->forward[0];
            delete curr;
            curr = nxt;
        }
    }

    // Search for a key in expected O(log n)
    bool search(int key) const {
        Node* curr = header;
        for (int i = currentLevel; i >= 0; --i) {
            while (curr->forward[i] != nullptr && curr->forward[i]->key < key) {
                curr = curr->forward[i];
            }
        }
        curr = curr->forward[0];
        return (curr != nullptr && curr->key == key);
    }

    // Insert a key (ignores duplicate keys)
    void insert(int key) {
        vector<Node*> update(maxLevel + 1, nullptr);
        Node* curr = header;

        for (int i = currentLevel; i >= 0; --i) {
            while (curr->forward[i] != nullptr && curr->forward[i]->key < key) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }

        curr = curr->forward[0];
        if (curr != nullptr && curr->key == key) {
            return; // Key already exists
        }

        int newLvl = randomLevel();
        if (newLvl > currentLevel) {
            for (int i = currentLevel + 1; i <= newLvl; ++i) {
                update[i] = header;
            }
            currentLevel = newLvl;
        }

        Node* newNode = new Node(key, newLvl);
        for (int i = 0; i <= newLvl; ++i) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }

    // Delete a key if present
    bool remove(int key) {
        vector<Node*> update(maxLevel + 1, nullptr);
        Node* curr = header;

        for (int i = currentLevel; i >= 0; --i) {
            while (curr->forward[i] != nullptr && curr->forward[i]->key < key) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }

        curr = curr->forward[0];
        if (curr == nullptr || curr->key != key) {
            return false; // Key not found
        }

        for (int i = 0; i <= currentLevel; ++i) {
            if (update[i]->forward[i] != curr) break;
            update[i]->forward[i] = curr->forward[i];
        }
        delete curr;

        while (currentLevel > 0 && header->forward[currentLevel] == nullptr) {
            currentLevel--;
        }
        return true;
    }

    void displayLevels() const {
        cout << "SkipList (levels=" << currentLevel + 1 << "):\n";
        for (int i = currentLevel; i >= 0; --i) {
            Node* node = header->forward[i];
            cout << "  L" << i << ": ";
            while (node != nullptr) {
                cout << node->key << (node->forward[i] ? " -> " : "");
                node = node->forward[i];
            }
            cout << "\n";
        }
    }
};

// ==================== 2. Balanced Search Tree (AVL Tree) ====================
class AVLTree {
    struct Node {
        int key, height;
        Node *left, *right;
        Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    int h(Node* n) const { return n ? n->height : 0; }
    int balance(Node* n) const { return n ? h(n->left) - h(n->right) : 0; }
    void updateHeight(Node* n) { n->height = 1 + max(h(n->left), h(n->right)); }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node* insertNode(Node* node, int key) {
        if (!node) return new Node(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        else return node;

        updateHeight(node);
        int bf = balance(node);
        if (bf > 1 && key < node->left->key) return rotateRight(node);
        if (bf < -1 && key > node->right->key) return rotateLeft(node);
        if (bf > 1 && key > node->left->key) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf < -1 && key < node->right->key) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    Node* minValueNode(Node* node) {
        Node* curr = node;
        while (curr->left) curr = curr->left;
        return curr;
    }

    Node* removeNode(Node* node, int key) {
        if (!node) return node;
        if (key < node->key) node->left = removeNode(node->left, key);
        else if (key > node->key) node->right = removeNode(node->right, key);
        else {
            if (!node->left || !node->right) {
                Node* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }
            Node* temp = minValueNode(node->right);
            node->key = temp->key;
            node->right = removeNode(node->right, temp->key);
        }

        updateHeight(node);
        int bf = balance(node);
        if (bf > 1 && balance(node->left) >= 0) return rotateRight(node);
        if (bf > 1 && balance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf < -1 && balance(node->right) <= 0) return rotateLeft(node);
        if (bf < -1 && balance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    ~AVLTree() { destroy(root); }
    void insert(int key) { root = insertNode(root, key); }
    void remove(int key) { root = removeNode(root, key); }
    bool search(int key) const {
        Node* curr = root;
        while (curr) {
            if (key == curr->key) return true;
            curr = (key < curr->key) ? curr->left : curr->right;
        }
        return false;
    }
};

int main() {
    cout << "=== Skip List vs Balanced Search Tree (AVL) ===\n\n";

    // Test Case 1: Normal insertions, search, deletion
    SkipList sl1(6, 0.5f, 42);
    for (int k : {3, 6, 7, 9, 12, 19, 17, 26, 21, 25}) sl1.insert(k);
    cout << "[Test Case 1: Normal Insert, Search, Delete]\n";
    sl1.displayLevels();
    cout << "Search 19: " << (sl1.search(19) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Search 15: " << (sl1.search(15) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Delete 19: " << (sl1.remove(19) ? "DELETED" : "NOT FOUND") << "\n";
    cout << "Search 19 after delete: " << (sl1.search(19) ? "FOUND" : "NOT FOUND") << "\n\n";

    // Test Case 2: Boundary case - empty list search/delete, single element
    SkipList sl2;
    cout << "[Test Case 2: Boundary - Empty Skip List & Single Element]\n";
    cout << "Search 10 in empty: " << (sl2.search(10) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Delete 10 in empty: " << (sl2.remove(10) ? "DELETED" : "NOT FOUND") << "\n";
    sl2.insert(42);
    cout << "Insert 42 -> Search 42: " << (sl2.search(42) ? "FOUND" : "NOT FOUND") << "\n";
    cout << "Delete 42: " << (sl2.remove(42) ? "DELETED" : "NOT FOUND") << "\n\n";

    // Test Case 3: Special case - duplicates and sorted/reverse-sorted insertions
    SkipList sl3;
    for (int k : {50, 40, 30, 20, 10, 30, 10}) sl3.insert(k);
    cout << "[Test Case 3: Special - Reverse Sorted + Duplicate Keys]\n";
    sl3.displayLevels();
    cout << "Delete 30 once: " << (sl3.remove(30) ? "DELETED" : "NOT FOUND") << "\n";
    cout << "Search 30 after single delete (no duplicates stored): "
         << (sl3.search(30) ? "FOUND" : "NOT FOUND") << "\n\n";

    // Performance Benchmark: Insert + Search + Delete
    cout << "=== Performance Benchmark: Skip List vs AVL Tree (ms) ===\n";
    cout << left << setw(10) << "n"
         << setw(18) << "SkipList(ms)" << setw(18) << "AVLTree(ms)" << "Verified\n";
    mt19937 rng(123);
    for (int n : {1000, 5000, 10000, 25000, 50000, 100000}) {
        vector<int> keys(n);
        for (int i = 0; i < n; ++i) keys[i] = i;
        shuffle(keys.begin(), keys.end(), rng);

        vector<int> queries(n);
        for (int i = 0; i < n; ++i) queries[i] = keys[(i * 7) % n];

        SkipList sl(18, 0.5f, 42);
        auto t1 = chrono::high_resolution_clock::now();
        for (int k : keys) sl.insert(k);
        int slHits = 0;
        for (int q : queries) if (sl.search(q)) slHits++;
        for (int i = 0; i < n / 2; ++i) sl.remove(keys[i]);
        auto t2 = chrono::high_resolution_clock::now();

        AVLTree avl;
        auto t3 = chrono::high_resolution_clock::now();
        for (int k : keys) avl.insert(k);
        int avlHits = 0;
        for (int q : queries) if (avl.search(q)) avlHits++;
        for (int i = 0; i < n / 2; ++i) avl.remove(keys[i]);
        auto t4 = chrono::high_resolution_clock::now();

        cout << left << setw(10) << n
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t2 - t1).count()
             << setw(18) << fixed << setprecision(3) << chrono::duration<double, milli>(t4 - t3).count()
             << (slHits == avlHits && slHits == n ? "PASS" : "FAIL") << "\n";
    }
    return 0;
}
