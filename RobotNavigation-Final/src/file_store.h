#pragma once
#include "simulator.h"
#include <cstdio>
#include <cstring>

// Plain-text files are stored in the program's working directory.
class FileStore {
public:
    static bool saveMap(const Simulator& sim, const char* path = "navigation_map.txt") {
        std::FILE* file = std::fopen(path, "w");
        if (!file) return false;
        bool ok = std::fprintf(file, "ROBOT_NAV_MAP 1\n%d %d\n%d %d\n",
                               COLS, ROWS, sim.start, sim.goal) >= 0;
        for (int row = 0; row < ROWS; ++row) {
            for (int col = 0; col < COLS; ++col) {
                if (std::fprintf(file, "%d ", sim.weight[row * COLS + col]) < 0) ok = false;
            }
            if (std::fprintf(file, "\n") < 0) ok = false;
        }
        if (std::fclose(file) != 0) ok = false;
        return ok;
    }

    static bool loadMap(Simulator& sim, const char* path = "navigation_map.txt") {
        std::FILE* file = std::fopen(path, "r");
        if (!file) return false;
        char magic[32]{};
        int version = 0, cols = 0, rows = 0, start = -1, goal = -1;
        int weights[CELLS]{};
        bool ok = std::fscanf(file, "%31s %d %d %d %d %d", magic, &version,
                              &cols, &rows, &start, &goal) == 6;
        ok = ok && std::strcmp(magic, "ROBOT_NAV_MAP") == 0 && version == 1;
        ok = ok && cols == COLS && rows == ROWS;
        ok = ok && start >= 0 && start < CELLS && goal >= 0 && goal < CELLS && start != goal;
        for (int i = 0; i < CELLS && ok; ++i) {
            ok = std::fscanf(file, "%d", &weights[i]) == 1;
            ok = ok && (weights[i] == WALL || weights[i] == NORMAL || weights[i] == TERRAIN);
        }
        if (std::fclose(file) != 0) ok = false;
        if (!ok || weights[start] != NORMAL || weights[goal] != NORMAL) return false;

        // Apply only after the entire file has passed validation.
        sim.start = start;
        sim.goal = goal;
        for (int i = 0; i < CELLS; ++i) sim.weight[i] = weights[i];
        sim.clearRun();
        return true;
    }

    static bool exportRoute(const Simulator& sim, const char* path = "navigation_route.txt") {
        if (!sim.route.head) return false;
        std::FILE* file = std::fopen(path, "w");
        if (!file) return false;
        bool ok = std::fprintf(file, "ROBOT_NAV_ROUTE 1\nCost: %d\nSteps: %d\n",
                               sim.cost, sim.steps) >= 0;
        if (std::fprintf(file, "Column Row EntryCost\n") < 0) ok = false;
        for (const RouteList::Node* n = sim.route.head; n; n = n->next) {
            int cell = n->cell;
            int cost = cell == sim.start ? 0 : sim.weight[cell];
            if (std::fprintf(file, "%d %d %d\n", cell % COLS, cell / COLS, cost) < 0) ok = false;
        }
        if (std::fclose(file) != 0) ok = false;
        return ok;
    }
};
