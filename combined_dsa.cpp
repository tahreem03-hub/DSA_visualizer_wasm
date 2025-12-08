#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <climits>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

// ==================== CONFIGURATION ====================
const int MAX_STEPS = 1000;
const int MAX_HEAP_SIZE = 100;
const int MAX_NODES = 100;
const int MAX_EDGES = 100;
const int HASH_SIZE = 10;
const int INF = INT_MAX;

// ==================== TRACING SYSTEM ====================
struct TraceStep {
    string type;
    string description;
    string data;
    
    TraceStep(string t, string d, string da) : type(t), description(d), data(da) {}
};

vector<TraceStep> traceLog;
string systemStatus = "System Ready";

void clearTrace() {
    traceLog.clear();
}

void addTrace(string type, string description, string data) {
    if (traceLog.size() < MAX_STEPS) {
        // Escape quotes in description
        size_t pos = 0;
        while ((pos = description.find('"', pos)) != string::npos) {
            description.replace(pos, 1, "\\\"");
            pos += 2;
        }
        traceLog.emplace_back(type, description, data);
    }
}

string getTraceJSON() {
    stringstream ss;
    ss << "[";
    for (size_t i = 0; i < traceLog.size(); i++) {
        ss << "{\"type\":\"" << traceLog[i].type 
           << "\",\"desc\":\"" << traceLog[i].description 
           << "\",\"data\":" << traceLog[i].data << "}";
        if (i < traceLog.size() - 1) ss << ",";
    }
    ss << "]";
    return ss.str();
}

// ==================== BINARY HEAP ====================
class BinaryHeap {
private:
    vector<int> heap;
    bool isMinHeap;
    
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            string compareData = "{\"heap\":[" + getHeapArrayJSON() + "],\"indices\":[" 
                               + to_string(index) + "," + to_string(parent) + "]}";
            
            if ((isMinHeap && heap[index] < heap[parent]) ||
                (!isMinHeap && heap[index] > heap[parent])) {
                
                addTrace("compare", "Comparing with parent " + to_string(heap[parent]), compareData);
                addTrace("swap", "Swapping " + to_string(heap[index]) + " with parent " 
                        + to_string(heap[parent]), getHeapStateJSON());
                
                swap(heap[index], heap[parent]);
                index = parent;
            } else {
                addTrace("ok", "Heap property maintained", "{\"heap\":[" + getHeapArrayJSON() + "],\"indices\":[]}");
                break;
            }
        }
    }
    
    void heapifyDown(int index) {
        int size = heap.size();
        while (true) {
            int extreme = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            
            vector<int> indices = {index};
            if (left < size) indices.push_back(left);
            if (right < size) indices.push_back(right);
            
            string indicesStr = "[";
            for (size_t i = 0; i < indices.size(); i++) {
                indicesStr += to_string(indices[i]);
                if (i < indices.size() - 1) indicesStr += ",";
            }
            indicesStr += "]";
            
            string compareData = "{\"heap\":[" + getHeapArrayJSON() + "],\"indices\":" + indicesStr + "}";
            addTrace("compare", "Comparing children", compareData);
            
            if (left < size && ((isMinHeap && heap[left] < heap[extreme]) ||
                               (!isMinHeap && heap[left] > heap[extreme]))) {
                extreme = left;
            }
            
            if (right < size && ((isMinHeap && heap[right] < heap[extreme]) ||
                                (!isMinHeap && heap[right] > heap[extreme]))) {
                extreme = right;
            }
            
            if (extreme != index) {
                addTrace("swap", "Swapping " + to_string(heap[index]) + " with child " 
                        + to_string(heap[extreme]), getHeapStateJSON());
                
                swap(heap[index], heap[extreme]);
                index = extreme;
            } else {
                addTrace("ok", "Heap property restored", "{\"heap\":[" + getHeapArrayJSON() + "],\"indices\":[]}");
                break;
            }
        }
    }
    
    string getHeapArrayJSON() const {
        stringstream ss;
        for (size_t i = 0; i < heap.size(); i++) {
            ss << heap[i];
            if (i < heap.size() - 1) ss << ",";
        }
        return ss.str();
    }
    
public:
    BinaryHeap(bool minHeap = true) : isMinHeap(minHeap) {}
    
    string getHeapStateJSON() const {
        return "{\"heap\":[" + getHeapArrayJSON() + "],\"type\":\"" 
               + (isMinHeap ? "min" : "max") + "\"}";
    }
    
    void insert(int value) {
        clearTrace();
        
        if (heap.size() >= MAX_HEAP_SIZE) {
            addTrace("error", "Heap is full", "{}");
            return;
        }
        
        heap.push_back(value);
        addTrace("insert", "Inserted " + to_string(value), 
                "{\"heap\":[" + getHeapArrayJSON() + "],\"indices\":[" 
                + to_string(heap.size() - 1) + "]}");
        
        heapifyUp(heap.size() - 1);
        
        addTrace("final", "Insertion complete", getHeapStateJSON());
    }
    
    int extract() {
        clearTrace();
        
        if (heap.empty()) {
            addTrace("error", "Heap is empty", "{}");
            return -1;
        }
        
        int root = heap[0];
        addTrace("highlight", "Removing root " + to_string(root), 
                "{\"heap\":[" + getHeapArrayJSON() + "],\"indices\":[0]}");
        
        heap[0] = heap.back();
        heap.pop_back();
        
        addTrace("update", "Moved last element to root", getHeapStateJSON());
        
        if (!heap.empty()) {
            heapifyDown(0);
        }
        
        addTrace("final", "Extracted " + to_string(root), getHeapStateJSON());
        return root;
    }
    
    void setType(bool minHeap) {
        isMinHeap = minHeap;
        heap.clear();
    }
    
    bool isEmpty() const { return heap.empty(); }
    int size() const { return heap.size(); }
};

BinaryHeap heap(true);

// ==================== AVL TREE ====================
struct AVLNode {
    int value;
    AVLNode* left;
    AVLNode* right;
    int height;
    
    AVLNode(int val) : value(val), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;
    
    int getHeight(AVLNode* node) {
        return node ? node->height : 0;
    }
    
    int getBalanceFactor(AVLNode* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }
    
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        
        x->right = y;
        y->left = T2;
        
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        
        return x;
    }
    
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        
        y->left = x;
        x->right = T2;
        
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        
        return y;
    }
    
    AVLNode* insertNode(AVLNode* node, int value) {
        if (!node) {
            addTrace("insert", "Created new node " + to_string(value), getTreeJSON());
            return new AVLNode(value);
        }
        
        string traceData = getTreeJSON();
        vector<int> path = {node->value};
        
        if (value < node->value) {
            addTrace("traverse", "Go left from " + to_string(node->value) + " (value " 
                    + to_string(value) + " < " + to_string(node->value) + ")", traceData);
            node->left = insertNode(node->left, value);
        } else if (value > node->value) {
            addTrace("traverse", "Go right from " + to_string(node->value) + " (value " 
                    + to_string(value) + " > " + to_string(node->value) + ")", traceData);
            node->right = insertNode(node->right, value);
        } else {
            addTrace("warning", "Value " + to_string(value) + " already exists", traceData);
            return node;
        }
        
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        
        int balance = getBalanceFactor(node);
        
        if (balance > 1) {
            if (value < node->left->value) {
                addTrace("rotate", "Right rotation needed at " + to_string(node->value), getTreeJSON());
                return rightRotate(node);
            } else {
                addTrace("rotate", "Left-Right rotation needed at " + to_string(node->value), getTreeJSON());
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }
        }
        
        if (balance < -1) {
            if (value > node->right->value) {
                addTrace("rotate", "Left rotation needed at " + to_string(node->value), getTreeJSON());
                return leftRotate(node);
            } else {
                addTrace("rotate", "Right-Left rotation needed at " + to_string(node->value), getTreeJSON());
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }
        }
        
        return node;
    }
    
    AVLNode* findMinNode(AVLNode* node) {
        while (node->left) node = node->left;
        return node;
    }
    
    AVLNode* deleteNode(AVLNode* node, int value) {
        if (!node) {
            addTrace("warning", "Value " + to_string(value) + " not found", getTreeJSON());
            return node;
        }
        
        string traceData = getTreeJSON();
        
        if (value < node->value) {
            addTrace("traverse", "Search left for " + to_string(value), traceData);
            node->left = deleteNode(node->left, value);
        } else if (value > node->value) {
            addTrace("traverse", "Search right for " + to_string(value), traceData);
            node->right = deleteNode(node->right, value);
        } else {
            if (!node->left || !node->right) {
                AVLNode* temp = node->left ? node->left : node->right;
                
                addTrace("delete", "Deleting node " + to_string(node->value), traceData);
                
                if (!temp) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                delete temp;
            } else {
                AVLNode* temp = findMinNode(node->right);
                node->value = temp->value;
                addTrace("replace", "Replacing " + to_string(node->value) + " with " 
                        + to_string(temp->value), traceData);
                node->right = deleteNode(node->right, temp->value);
            }
        }
        
        if (!node) return node;
        
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        
        int balance = getBalanceFactor(node);
        
        if (balance > 1) {
            if (getBalanceFactor(node->left) >= 0) {
                addTrace("rotate", "Right rotation after deletion", getTreeJSON());
                return rightRotate(node);
            } else {
                addTrace("rotate", "Left-Right rotation after deletion", getTreeJSON());
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }
        }
        
        if (balance < -1) {
            if (getBalanceFactor(node->right) <= 0) {
                addTrace("rotate", "Left rotation after deletion", getTreeJSON());
                return leftRotate(node);
            } else {
                addTrace("rotate", "Right-Left rotation after deletion", getTreeJSON());
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }
        }
        
        return node;
    }
    
    string nodeToJSON(AVLNode* node) {
        if (!node) return "null";
        
        stringstream ss;
        ss << "{\"value\":" << node->value 
           << ",\"height\":" << node->height 
           << ",\"balance\":" << getBalanceFactor(node)
           << ",\"left\":" << nodeToJSON(node->left)
           << ",\"right\":" << nodeToJSON(node->right) << "}";
        
        return ss.str();
    }
    
    void preorderTraversal(AVLNode* node, vector<int>& result) {
        if (node) {
            result.push_back(node->value);
            preorderTraversal(node->left, result);
            preorderTraversal(node->right, result);
        }
    }
    
    void inorderTraversal(AVLNode* node, vector<int>& result) {
        if (node) {
            inorderTraversal(node->left, result);
            result.push_back(node->value);
            inorderTraversal(node->right, result);
        }
    }
    
public:
    AVLTree() : root(nullptr) {}
    
    void insert(int value) {
        clearTrace();
        addTrace("start", "Inserting " + to_string(value), getTreeJSON());
        root = insertNode(root, value);
        addTrace("final", "Insertion complete", getTreeJSON());
    }
    
    void remove(int value) {
        clearTrace();
        addTrace("start", "Deleting " + to_string(value), getTreeJSON());
        root = deleteNode(root, value);
        addTrace("final", "Deletion complete", getTreeJSON());
    }
    
    string getTreeJSON() {
        return "{\"tree\":" + nodeToJSON(root) + "}";
    }
    
    string getTraversalJSON(string order = "preorder") {
        vector<int> result;
        
        if (order == "preorder") {
            preorderTraversal(root, result);
        } else if (order == "inorder") {
            inorderTraversal(root, result);
        }
        
        stringstream ss;
        ss << "[";
        for (size_t i = 0; i < result.size(); i++) {
            ss << result[i];
            if (i < result.size() - 1) ss << ",";
        }
        ss << "]";
        
        return "{\"traversal\":" + ss.str() + ",\"order\":\"" + order + "\"}";
    }
    
    string getBalanceFactorsJSON() {
        return getTreeJSON(); // Balance factors are included in nodeToJSON
    }
};

AVLTree avlTree;

// ==================== GRAPH ====================
struct Edge {
    int destination;
    int weight;
    
    Edge(int dest, int w) : destination(dest), weight(w) {}
};

class Graph {
private:
    vector<vector<Edge>> adjacencyList;
    int nodeCount;
    
public:
    Graph() : nodeCount(0) {
        adjacencyList.resize(MAX_NODES);
    }
    
    void addEdge(int u, int v, int w) {
        if (u >= MAX_NODES || v >= MAX_NODES) return;
        
        nodeCount = max(nodeCount, max(u, v) + 1);
        adjacencyList[u].emplace_back(v, w);
        adjacencyList[v].emplace_back(u, w);
        
        systemStatus = "Added edge " + to_string(u) + "-" + to_string(v) + " weight " + to_string(w);
    }
    
    string getGraphJSON() {
        stringstream nodes, edges;
        nodes << "[";
        edges << "[";
        
        bool firstNode = true;
        bool firstEdge = true;
        
        for (int i = 0; i < nodeCount; i++) {
            if (!firstNode) nodes << ",";
            nodes << i;
            firstNode = false;
            
            for (const Edge& e : adjacencyList[i]) {
                if (i < e.destination) { // Avoid duplicate edges
                    if (!firstEdge) edges << ",";
                    edges << "{\"u\":" << i << ",\"v\":" << e.destination 
                          << ",\"w\":" << e.weight << "}";
                    firstEdge = false;
                }
            }
        }
        
        nodes << "]";
        edges << "]";
        
        return "{\"nodes\":" + nodes.str() + ",\"edges\":" + edges.str() + "}";
    }
    
    void bfs(int start, vector<int>& traversal) {
        clearTrace();
        vector<bool> visited(nodeCount, false);
        queue<int> q;
        
        q.push(start);
        visited[start] = true;
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            
            traversal.push_back(current);
            
            string state = "{\"current\":" + to_string(current) + 
                          ",\"visited\":[";
            for (int i = 0; i < nodeCount; i++) {
                if (visited[i]) {
                    state += to_string(i);
                    if (i != nodeCount - 1) state += ",";
                }
            }
            state += "],\"queue\":[";
            queue<int> temp = q;
            while (!temp.empty()) {
                state += to_string(temp.front());
                temp.pop();
                if (!temp.empty()) state += ",";
            }
            state += "]}";
            
            addTrace("visit", "Visiting node " + to_string(current), state);
            
            for (const Edge& e : adjacencyList[current]) {
                if (!visited[e.destination]) {
                    visited[e.destination] = true;
                    q.push(e.destination);
                    
                    string edgeState = "{\"from\":" + to_string(current) + 
                                      ",\"to\":" + to_string(e.destination) + "}";
                    addTrace("discover", "Discovering node " + to_string(e.destination), edgeState);
                }
            }
        }
        
        addTrace("complete", "BFS traversal complete", "{\"traversal\":[" + getTraversalString(traversal) + "]}");
    }
    
    void dfs(int start, vector<int>& traversal) {
        clearTrace();
        vector<bool> visited(nodeCount, false);
        stack<int> s;
        
        s.push(start);
        
        while (!s.empty()) {
            int current = s.top();
            s.pop();
            
            if (!visited[current]) {
                visited[current] = true;
                traversal.push_back(current);
                
                string state = "{\"current\":" + to_string(current) + 
                              ",\"visited\":[";
                for (int i = 0; i < nodeCount; i++) {
                    if (visited[i]) {
                        state += to_string(i);
                        if (i != nodeCount - 1) state += ",";
                    }
                }
                state += "],\"stack\":[";
                stack<int> temp = s;
                vector<int> tempVec;
                while (!temp.empty()) {
                    tempVec.push_back(temp.top());
                    temp.pop();
                }
                reverse(tempVec.begin(), tempVec.end());
                for (size_t i = 0; i < tempVec.size(); i++) {
                    state += to_string(tempVec[i]);
                    if (i < tempVec.size() - 1) state += ",";
                }
                state += "]}";
                
                addTrace("visit", "Visiting node " + to_string(current), state);
                
                // Push neighbors in reverse order for proper DFS
                vector<int> neighbors;
                for (const Edge& e : adjacencyList[current]) {
                    if (!visited[e.destination]) {
                        neighbors.push_back(e.destination);
                    }
                }
                reverse(neighbors.begin(), neighbors.end());
                
                for (int neighbor : neighbors) {
                    s.push(neighbor);
                    
                    string edgeState = "{\"from\":" + to_string(current) + 
                                      ",\"to\":" + to_string(neighbor) + "}";
                    addTrace("push", "Pushing node " + to_string(neighbor) + " to stack", edgeState);
                }
            }
        }
        
        addTrace("complete", "DFS traversal complete", "{\"traversal\":[" + getTraversalString(traversal) + "]}");
    }
    
    void dijkstra(int start, vector<int>& distances) {
        clearTrace();
        distances.assign(nodeCount, INF);
        vector<bool> visited(nodeCount, false);
        
        distances[start] = 0;
        
        auto cmp = [](pair<int, int> left, pair<int, int> right) {
            return left.first > right.first;
        };
        priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
        pq.push({0, start});
        
        while (!pq.empty()) {
            int current = pq.top().second;
            int currentDist = pq.top().first;
            pq.pop();
            
            if (visited[current]) continue;
            visited[current] = true;
            
            string state = "{\"current\":" + to_string(current) + 
                          ",\"distance\":" + to_string(currentDist) + 
                          ",\"distances\":[";
            for (int i = 0; i < nodeCount; i++) {
                state += to_string(distances[i]);
                if (i < nodeCount - 1) state += ",";
            }
            state += "]}";
            
            addTrace("process", "Processing node " + to_string(current) + 
                    " with distance " + to_string(currentDist), state);
            
            for (const Edge& e : adjacencyList[current]) {
                int newDist = currentDist + e.weight;
                
                if (newDist < distances[e.destination]) {
                    distances[e.destination] = newDist;
                    pq.push({newDist, e.destination});
                    
                    string updateState = "{\"from\":" + to_string(current) + 
                                        ",\"to\":" + to_string(e.destination) + 
                                        ",\"oldDist\":" + to_string(distances[e.destination] - e.weight) + 
                                        ",\"newDist\":" + to_string(newDist) + "}";
                    addTrace("relax", "Relaxing edge " + to_string(current) + "-" + 
                            to_string(e.destination) + " to " + to_string(newDist), updateState);
                }
            }
        }
        
        string finalState = "{\"distances\":[";
        for (int i = 0; i < nodeCount; i++) {
            finalState += to_string(distances[i]);
            if (i < nodeCount - 1) finalState += ",";
        }
        finalState += "]}";
        
        addTrace("complete", "Dijkstra's algorithm complete", finalState);
    }
    
    void primMST(int start, vector<pair<int, int>>& mstEdges) {
        clearTrace();
        vector<bool> inMST(nodeCount, false);
        vector<int> minWeight(nodeCount, INF);
        vector<int> parent(nodeCount, -1);
        
        minWeight[start] = 0;
        
        auto cmp = [](pair<int, int> left, pair<int, int> right) {
            return left.first > right.first;
        };
        priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
        pq.push({0, start});
        
        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            
            if (inMST[u]) continue;
            inMST[u] = true;
            
            if (parent[u] != -1) {
                mstEdges.emplace_back(parent[u], u);
                
                string edgeState = "{\"u\":" + to_string(parent[u]) + 
                                  ",\"v\":" + to_string(u) + 
                                  ",\"weight\":" + to_string(minWeight[u]) + "}";
                addTrace("add_edge", "Adding edge " + to_string(parent[u]) + "-" + 
                        to_string(u) + " to MST", edgeState);
            }
            
            string state = "{\"current\":" + to_string(u) + 
                          ",\"inMST\":[";
            for (int i = 0; i < nodeCount; i++) {
                if (inMST[i]) {
                    state += to_string(i);
                    state += ",";
                }
            }
            if (!mstEdges.empty()) state.pop_back(); // Remove trailing comma
            state += "]}";
            
            addTrace("process", "Adding node " + to_string(u) + " to MST", state);
            
            for (const Edge& e : adjacencyList[u]) {
                if (!inMST[e.destination] && e.weight < minWeight[e.destination]) {
                    minWeight[e.destination] = e.weight;
                    parent[e.destination] = u;
                    pq.push({e.weight, e.destination});
                    
                    string updateState = "{\"node\":" + to_string(e.destination) + 
                                        ",\"parent\":" + to_string(u) + 
                                        ",\"weight\":" + to_string(e.weight) + "}";
                    addTrace("update", "Updating node " + to_string(e.destination) + 
                            " with parent " + to_string(u), updateState);
                }
            }
        }
        
        string mstState = "{\"edges\":[";
        for (size_t i = 0; i < mstEdges.size(); i++) {
            mstState += "{\"u\":" + to_string(mstEdges[i].first) + 
                       ",\"v\":" + to_string(mstEdges[i].second) + "}";
            if (i < mstEdges.size() - 1) mstState += ",";
        }
        mstState += "]}";
        
        addTrace("complete", "Prim's algorithm complete. MST has " + 
                to_string(mstEdges.size()) + " edges", mstState);
    }
    
private:
    string getTraversalString(const vector<int>& traversal) {
        stringstream ss;
        for (size_t i = 0; i < traversal.size(); i++) {
            ss << traversal[i];
            if (i < traversal.size() - 1) ss << ",";
        }
        return ss.str();
    }
};

Graph graph;

// ==================== HASH TABLE ====================
class HashTable {
private:
    vector<vector<int>> table;
    int capacity;
    
public:
    HashTable(int size = HASH_SIZE) : capacity(size) {
        table.resize(capacity);
    }
    
    void insert(int value) {
        clearTrace();
        
        int index = value % capacity;
        
        string beforeState = getTableJSON();
        addTrace("calculate", "Hash index for " + to_string(value) + " is " + to_string(index), beforeState);
        
        table[index].push_back(value);
        
        string afterState = getTableJSON();
        addTrace("insert", "Inserted " + to_string(value) + " at index " + to_string(index), afterState);
        
        addTrace("final", "Insertion complete", getTableJSON());
    }
    
    string getTableJSON() {
        stringstream ss;
        ss << "[";
        for (int i = 0; i < capacity; i++) {
            ss << "[";
            for (size_t j = 0; j < table[i].size(); j++) {
                ss << table[i][j];
                if (j < table[i].size() - 1) ss << ",";
            }
            ss << "]";
            if (i < capacity - 1) ss << ",";
        }
        ss << "]";
        
        return "{\"table\":" + ss.str() + ",\"capacity\":" + to_string(capacity) + "}";
    }
    
    bool search(int value) {
        int index = value % capacity;
        for (int val : table[index]) {
            if (val == value) return true;
        }
        return false;
    }
};

HashTable hashTable;

// ==================== EXTERN C FUNCTIONS ====================
extern "C" {
    // Trace functions
    const char* get_trace() {
        string json = getTraceJSON();
        char* result = new char[json.length() + 1];
        strcpy(result, json.c_str());
        return result;
    }
    
    const char* get_log() {
        char* result = new char[systemStatus.length() + 1];
        strcpy(result, systemStatus.c_str());
        return result;
    }
    
    // Heap functions
    void heap_set_mode(int mode) {
        heap.setType(mode == 1);
        systemStatus = "Heap set to " + string(mode == 1 ? "min" : "max") + " mode";
    }
    
    const char* heap_insert(int value) {
        heap.insert(value);
        return get_trace();
    }
    
    const char* heap_extract() {
        heap.extract();
        return get_trace();
    }
    
    const char* get_heap_data() {
        string json = heap.getHeapStateJSON();
        char* result = new char[json.length() + 1];
        strcpy(result, json.c_str());
        return result;
    }
    
    // AVL tree functions
    void avl_insert(int value) {
        avlTree.insert(value);
        systemStatus = "Inserted " + to_string(value) + " into AVL tree";
    }
    
    void avl_delete(int value) {
        avlTree.remove(value);
        systemStatus = "Deleted " + to_string(value) + " from AVL tree";
    }
    
    const char* get_avl_json() {
        string json = avlTree.getTreeJSON();
        char* result = new char[json.length() + 1];
        strcpy(result, json.c_str());
        return result;
    }
    
    const char* avl_preorder() {
        string json = avlTree.getTraversalJSON("preorder");
        char* result = new char[json.length() + 1];
        strcpy(result, json.c_str());
        return result;
    }
    
    const char* avl_balance_factors() {
        string json = avlTree.getBalanceFactorsJSON();
        char* result = new char[json.length() + 1];
        strcpy(result, json.c_str());
        return result;
    }
    
    // Graph functions
    void graph_add_edge(int u, int v, int w) {
        graph.addEdge(u, v, w);
    }
    
    const char* get_graph_json() {
        string json = graph.getGraphJSON();
        char* result = new char[json.length() + 1];
        strcpy(result, json.c_str());
        return result;
    }
    
    const char* run_bfs(int start) {
        vector<int> traversal;
        graph.bfs(start, traversal);
        return get_trace();
    }
    
    const char* run_dfs(int start) {
        vector<int> traversal;
        graph.dfs(start, traversal);
        return get_trace();
    }
    
    const char* run_dijkstra(int start) {
        vector<int> distances;
        graph.dijkstra(start, distances);
        return get_trace();
    }
    
    const char* run_prim(int start) {
        vector<pair<int, int>> mstEdges;
        graph.primMST(start, mstEdges);
        return get_trace();
    }
    
    // Hash table functions
    void hash_insert(int value) {
        hashTable.insert(value);
        systemStatus = "Inserted " + to_string(value) + " into hash table";
    }
    
    const char* get_hash_json() {
        string json = hashTable.getTableJSON();
        char* result = new char[json.length() + 1];
        strcpy(result, json.c_str());
        return result;
    }
    
    // Memory cleanup
    void free_string(char* str) {
        delete[] str;
    }
}
