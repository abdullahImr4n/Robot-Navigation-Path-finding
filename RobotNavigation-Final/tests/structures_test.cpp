#include "../src/structures.h"
#include <cstdio>

int main() {
    int failures = 0;
    auto check = [&](bool ok, const char* name) {
        if (!ok) { std::printf("FAIL: %s\n", name); ++failures; }
    };
    RouteList list;
    list.pushFront(3); list.pushFront(2);
    check(list.length() == 2 && list.head->cell == 2, "linked list order");
    list.clear(); check(!list.head, "linked list clear");

    MinHeap heap;
    check(heap.pop() == -1 && heap.empty(), "empty heap guard");
    heap.offer(10, 8); heap.offer(20, 3); heap.offer(30, 6); heap.offer(10, 1);
    check(heap.pop() == 10, "heap decrease key");
    check(heap.pop() == 20 && heap.pop() == 30 && heap.empty(), "heap order");

    int weights[CELLS]{};
    weights[0] = 1; weights[1] = 5; weights[COLS] = 1;
    GridGraph graph; graph.build(weights);
    int neighbors = 0, total = 0;
    for (const GridGraph::Edge* edge = graph.firstEdge(0); edge; edge = edge->next) {
        ++neighbors;
        total += edge->cost;
    }
    check(neighbors == 2 && total == 6, "graph weighted edges");

    MapTree tree; tree.add(2, "Warehouse"); tree.add(1, "City Blocks"); tree.add(3, "Terrain Field");
    check(tree.find(1) && std::strcmp(tree.find(1)->name, "City Blocks") == 0, "BST lookup");
    check(!tree.find(9), "BST missing key");
    check(tree.find(1) && tree.find(2) && tree.find(3) && !tree.find(0) && !tree.find(4), "BST ordering");
    const MapTree::Node* middle = tree.find(2);
    check(middle && middle->left && middle->right &&
          middle->left->id == 1 && middle->right->id == 3, "BST child ordering");
    NameTrie trie; trie.add("City Blocks", 1); trie.add("Warehouse", 2);
    check(trie.prefix("ciT") == 1 && trie.prefix("Ware") == 2, "trie prefix");
    check(trie.prefix("unknown") == -1, "trie missing prefix");
    check(trie.prefix("WAREHOUSE") == 2 && trie.prefix("cItYb") == 1, "trie case insensitive");
    if (!failures) std::puts("All structure tests passed.");
    return failures ? 1 : 0;
}
