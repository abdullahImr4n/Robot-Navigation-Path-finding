#pragma once
#include <cstring>

// Fixed-size grid, so every cell has one integer ID.
constexpr int COLS = 24, ROWS = 16, CELLS = COLS * ROWS;

// Linear singly linked list. Used to hold the final route in travel order.
class RouteList {
public:
    struct Node { int cell; Node* next; };
    Node* head = nullptr;
    RouteList() = default;
    RouteList(const RouteList&) = delete;
    RouteList& operator=(const RouteList&) = delete;
    ~RouteList() { clear(); }
    void pushFront(int cell) {
        head = new Node{cell, head};
    }
    void clear() {
        while (head) {
            Node* old = head;
            head = head->next;
            delete old;
        }
    }
    int length() const {
        int n = 0;
        for (Node* p = head; p; p = p->next) ++n;
        return n;
    }
};

// Directed adjacency lists. Entering a cell costs its terrain weight.
class GridGraph {
public:
    struct Edge { int to, cost; Edge* next; };
private:
    Edge* edges[CELLS]{};
public:
    GridGraph() = default;
    GridGraph(const GridGraph&) = delete;
    GridGraph& operator=(const GridGraph&) = delete;
    ~GridGraph() { clear(); }
    void clear() {
        for (int i = 0; i < CELLS; ++i) {
            while (edges[i]) {
                Edge* old = edges[i]; edges[i] = old->next; delete old;
            }
        }
    }
    void build(const int weight[CELLS]) {
        clear();
        const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
        for (int i = 0; i < CELLS; ++i) {
            if (!weight[i]) continue;
            for (int d = 0; d < 4; ++d) {
                int x = i % COLS + dx[d], y = i / COLS + dy[d];
                if (x < 0 || x >= COLS || y < 0 || y >= ROWS) continue;
                int j = y * COLS + x;
                if (weight[j]) edges[i] = new Edge{j, weight[j], edges[i]};
            }
        }
    }
    // Start a simple loop over the neighbors of a cell.
    const Edge* firstEdge(int cell) const { return edges[cell]; }
};

// Indexed binary min-heap. Each cell appears at most once.
class MinHeap {
    int cells[CELLS + 1]{}, position[CELLS], priority[CELLS]{}, count = 0;
    void swapAt(int a, int b) {
        int temp = cells[a];
        cells[a] = cells[b];
        cells[b] = temp;
        position[cells[a]] = a;
        position[cells[b]] = b;
    }
    void moveUp(int i) {
        while (i > 1 && priority[cells[i]] < priority[cells[i / 2]]) {
            swapAt(i, i / 2);
            i /= 2;
        }
    }
    void moveDown(int i) {
        while (2 * i <= count) {
            int child = 2 * i;
            if (child + 1 <= count && priority[cells[child + 1]] < priority[cells[child]]) {
                ++child;
            }
            if (priority[cells[i]] <= priority[cells[child]]) break;
            swapAt(i, child);
            i = child;
        }
    }
public:
    MinHeap() { clear(); }
    void clear() {
        count = 0;
        for (int i = 0; i < CELLS; ++i) position[i] = 0;
    }
    bool empty() const { return count == 0; }
    void offer(int cell, int cost) {
        int i = position[cell];
        if (i && cost >= priority[cell]) return;
        if (!i) {
            ++count;
            i = count;
            cells[i] = cell;
            position[cell] = i;
        }
        priority[cell] = cost;
        moveUp(i);
    }
    int pop() {
        if (empty()) return -1;
        int result = cells[1];
        swapAt(1, count);
        position[result] = 0;
        --count;
        moveDown(1);
        return result;
    }
};

// Binary search tree for map presets, keyed by numeric ID.
class MapTree {
public:
    struct Node { int id; char name[32]; Node* left; Node* right; };
private:
    Node* root = nullptr;
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
public:
    MapTree() = default;
    MapTree(const MapTree&) = delete;
    MapTree& operator=(const MapTree&) = delete;
    ~MapTree() { destroy(root); }
    void add(int id, const char* name) {
        Node* parent = nullptr;
        Node* current = root;
        while (current) {
            if (id == current->id) return;
            parent = current;
            if (id < current->id) current = current->left;
            else current = current->right;
        }
        Node* node = new Node{id, {}, nullptr, nullptr};
        std::strncpy(node->name, name, 31);
        if (!parent) root = node;
        else if (id < parent->id) parent->left = node;
        else parent->right = node;
    }
    const Node* find(int id) const {
        Node* n = root;
        while (n && n->id != id) n = id < n->id ? n->left : n->right;
        return n;
    }
};

// Trie for case-insensitive preset-name prefix search (letters only).
class NameTrie {
    struct Node {
        Node* child[26]{};
        int firstId = -1;
    };
    Node root;
    static int index(char c) {
        if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
        return c >= 'a' && c <= 'z' ? c - 'a' : -1;
    }
    static void destroy(Node* n) {
        for (Node* child : n->child) if (child) { destroy(child); delete child; }
    }
public:
    NameTrie() = default;
    NameTrie(const NameTrie&) = delete;
    NameTrie& operator=(const NameTrie&) = delete;
    ~NameTrie() { destroy(&root); }
    void add(const char* name, int id) {
        Node* n = &root;
        for (; *name; ++name) {
            int i = index(*name);
            if (i < 0) continue;
            if (!n->child[i]) n->child[i] = new Node;
            n = n->child[i];
            if (n->firstId < 0) n->firstId = id;
        }
    }
    int prefix(const char* text) const {
        if (!*text) return -1;
        const Node* n = &root;
        for (; *text; ++text) {
            int i = index(*text);
            if (i < 0 || !n->child[i]) return -1;
            n = n->child[i];
        }
        return n->firstId;
    }
};
