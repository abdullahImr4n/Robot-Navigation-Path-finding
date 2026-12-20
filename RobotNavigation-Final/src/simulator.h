#pragma once
#include "structures.h"

enum Tool { WallTool, TerrainTool, StartTool, GoalTool };
enum Phase { Ready, Searching, Driving, Complete, Blocked };
constexpr int WALL = 0, NORMAL = 1, TERRAIN = 5;

// All simulation rules live here. The drawing code only reads this state.
struct Simulator {
    int weight[CELLS]{}, distance[CELLS]{}, previous[CELLS]{}, routeNext[CELLS]{};
    bool closed[CELLS]{}, queued[CELLS]{}, onPath[CELLS]{};
    int start = 0, goal = 0, robot = 0, visited = 0, steps = 0, cost = 0;
    GridGraph graph;
    MinHeap heap;
    RouteList route;
    RouteList::Node* next = nullptr;
    Phase phase = Ready;
    bool paused = false;
    float elapsed = 0;

    void clearRun() {
        heap.clear(); route.clear(); next = nullptr;
        visited = steps = cost = 0; robot = start;
        phase = Ready; paused = false; elapsed = 0;
        for (int i = 0; i < CELLS; ++i) {
            distance[i] = 1000000; previous[i] = routeNext[i] = -1;
            closed[i] = queued[i] = onPath[i] = false;
        }
    }
    void loadMap(int id) {
        for (int i = 0; i < CELLS; ++i) weight[i] = NORMAL;
        start = 8 * COLS + 1; goal = 8 * COLS + 22;
        for (int y = 2; y < ROWS - 2; ++y) {
            for (int x = 3; x < COLS - 2; ++x) {
                int i = y * COLS + x;
                if (id == 1) {
                    if ((x == 7 && y != 5 && y != 12) ||
                        (x == 15 && y != 4 && y != 11)) weight[i] = WALL;
                    else if (x >= 10 && x <= 13 && y >= 6 && y <= 10) weight[i] = TERRAIN;
                } else if (id == 2) {
                    if ((y == 5 || y == 10) && x % 7 != 0 && x % 7 != 1) weight[i] = WALL;
                    else if (x >= 10 && x <= 13) weight[i] = TERRAIN;
                } else {
                    if ((x + y) % 9 == 0 && x % 3 != 0) weight[i] = WALL;
                    else if (y >= 7 && y <= 9) weight[i] = TERRAIN;
                }
            }
        }
        weight[start] = weight[goal] = NORMAL;
        clearRun();
    }
    bool running() const { return phase == Searching || phase == Driving; }
    void startRun() {
        clearRun(); graph.build(weight);
        distance[start] = 0; heap.offer(start, 0); queued[start] = true;
        phase = Searching;
    }
    void searchStep() {
        if (heap.empty()) { phase = Blocked; return; }
        int u = heap.pop(); queued[u] = false; closed[u] = true; ++visited;
        if (u == goal) {
            cost = distance[goal];
            int following = -1;
            for (int v = goal; v != -1; v = previous[v]) {
                route.pushFront(v); onPath[v] = true;
                routeNext[v] = following; following = v;
            }
            steps = route.length() - 1;
            // The robot starts at the head, then moves to the next node.
            next = route.head ? route.head->next : nullptr;
            elapsed = 0; phase = Driving; return;
        }
        // Check every outgoing edge of the current cell.
        for (const GridGraph::Edge* edge = graph.firstEdge(u); edge; edge = edge->next) {
            int v = edge->to;
            if (closed[v]) continue;
            int candidate = distance[u] + edge->cost;
            if (candidate < distance[v]) {
                distance[v] = candidate; previous[v] = u;
                heap.offer(v, candidate); queued[v] = true;
            }
        }
    }
    void update(float dt) {
        if (paused || !running()) return;
        elapsed += dt;
        if (phase == Searching) {
            while (elapsed >= 0.018f && phase == Searching) {
                elapsed -= 0.018f; searchStep();
            }
        } else if (phase == Driving) {
            while (elapsed >= 0.16f && next) {
                elapsed -= 0.16f; robot = next->cell; next = next->next;
            }
            if (!next) { phase = Complete; elapsed = 0; }
        }
    }
    void edit(int cell, Tool tool) {
        if (running() || cell < 0 || cell >= CELLS) return;
        if (tool == StartTool) {
            if (cell == goal) return;
            start = cell; weight[cell] = NORMAL;
        } else if (tool == GoalTool) {
            if (cell == start) return;
            goal = cell; weight[cell] = NORMAL;
        } else {
            if (cell == start || cell == goal) return;
            int value = tool == WallTool ? WALL : TERRAIN;
            weight[cell] = weight[cell] == value ? NORMAL : value;
        }
        clearRun();
    }
    const char* status() const {
        if (paused) return "Simulation paused";
        switch (phase) {
            case Ready: return "Ready to plan";
            case Searching: return "Exploring the map";
            case Driving: return "Robot in transit";
            case Complete: return "Destination reached";
            case Blocked: return "No route available";
        }
        return "Ready to plan";
    }
};
