#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>
#include <sstream>

using namespace std;

// ==================== SIMPLIFIED C++ CODE ====================

// Simple AVL Tree Node
struct AVLNode {
    int value;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(int val) : value(val), left(nullptr), right(nullptr), height(1) {}
};

// Global instances
AVLNode* avlRoot = nullptr;
vector<int> minHeap;

// AVL Functions
extern "C" {
    // AVL Operations
    void AVL_insert(int value) {
        cout << "AVL insert: " << value << endl;
        // Simple implementation - you'll need to add the full AVL logic
        avlRoot = new AVLNode(value);
    }

    void AVL_delete(int value) {
        cout << "AVL delete: " << value << endl;
        if (avlRoot && avlRoot->value == value) {
            delete avlRoot;
            avlRoot = nullptr;
        }
    }

    char* AVL_preorder() {
        stringstream ss;
        if (avlRoot) {
            ss << avlRoot->value;
        }
        else {
            ss << "Empty tree";
        }
        string result = ss.str();
        char* cstr = new char[result.length() + 1];
        strcpy(cstr, result.c_str());
        return cstr;
    }

    char* AVL_balance_factors() {
        string result = "Balance factors: Not implemented yet";
        char* cstr = new char[result.length() + 1];
        strcpy(cstr, result.c_str());
        return cstr;
    }

    // Heap Operations
    void Heap_insert(int value) {
        cout << "Heap insert: " << value << endl;
        minHeap.push_back(value);
        // Simple bubble up
        int i = minHeap.size() - 1;
        while (i > 0 && minHeap[i] < minHeap[(i - 1) / 2]) {
            swap(minHeap[i], minHeap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    int Heap_extractMin() {
        if (minHeap.empty()) return -1;

        int minVal = minHeap[0];
        minHeap[0] = minHeap.back();
        minHeap.pop_back();

        // Simple bubble down
        int i = 0;
        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < minHeap.size() && minHeap[left] < minHeap[smallest])
                smallest = left;
            if (right < minHeap.size() && minHeap[right] < minHeap[smallest])
                smallest = right;

            if (smallest == i) break;

            swap(minHeap[i], minHeap[smallest]);
            i = smallest;
        }

        return minVal;
    }

    char* Heap_getArray() {
        stringstream ss;
        ss << "[";
        for (size_t i = 0; i < minHeap.size(); i++) {
            ss << minHeap[i];
            if (i < minHeap.size() - 1) ss << ", ";
        }
        ss << "]";
        string result = ss.str();
        char* cstr = new char[result.length() + 1];
        strcpy(cstr, result.c_str());
        return cstr;
    }

    // Graph Operations
    void Graph_addEdge(int u, int v, int w) {
        cout << "Graph edge: " << u << "-" << v << " weight " << w << endl;
    }

    char* Graph_prim() {
        string result = "Prim's MST result: Basic implementation";
        char* cstr = new char[result.length() + 1];
        strcpy(cstr, result.c_str());
        return cstr;
    }

    char* Graph_dijkstra() {
        string result = "Dijkstra's result: Basic implementation";
        char* cstr = new char[result.length() + 1];
        strcpy(cstr, result.c_str());
        return cstr;
    }

    // Memory cleanup
    void freeString(char* str) {
        delete[] str;
    }
}