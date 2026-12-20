#include "../src/file_store.h"
#include <cstdio>

int main() {
    const char* mapFile = "test_navigation_map.txt";
    const char* routeFile = "test_navigation_route.txt";
    int failures = 0;
    auto check = [&](bool ok, const char* name) {
        if (!ok) { std::printf("FAIL: %s\n", name); ++failures; }
    };
    Simulator original, loaded;
    check(!FileStore::exportRoute(loaded, routeFile), "export without run rejected");
    original.loadMap(2);
    original.weight[0] = TERRAIN;
    check(FileStore::saveMap(original, mapFile), "save map");
    check(FileStore::loadMap(loaded, mapFile), "load map");
    check(loaded.start == original.start && loaded.goal == original.goal, "endpoints");
    for (int i = 0; i < CELLS; ++i) check(loaded.weight[i] == original.weight[i], "cell weight");

    std::FILE* bad = std::fopen(mapFile, "w");
    if (bad) { std::fprintf(bad, "INVALID MAP"); std::fclose(bad); }
    int oldStart = loaded.start;
    check(!FileStore::loadMap(loaded, mapFile) && loaded.start == oldStart, "reject invalid map");

    bad = std::fopen(mapFile, "w");
    if (bad) { std::fprintf(bad, "ROBOT_NAV_MAP 1\n%d %d\n0 1\n1 1\n", COLS, ROWS); std::fclose(bad); }
    check(!FileStore::loadMap(loaded, mapFile) && loaded.start == oldStart, "reject truncated map");
    bad = std::fopen(mapFile, "w");
    if (bad) {
        std::fprintf(bad, "ROBOT_NAV_MAP 1\n%d %d\n0 0\n", COLS, ROWS);
        for (int i = 0; i < CELLS; ++i) std::fprintf(bad, "1 ");
        std::fclose(bad);
    }
    check(!FileStore::loadMap(loaded, mapFile), "reject identical endpoints");
    original.weight[0] = WALL;
    check(FileStore::saveMap(original, mapFile) && FileStore::loadMap(loaded, mapFile)
          && loaded.weight[0] == WALL, "custom map round trip");

    loaded.startRun();
    while (loaded.phase == Searching) loaded.searchStep();
    check(loaded.phase == Driving, "route found");
    check(FileStore::exportRoute(loaded, routeFile), "export route");
    std::FILE* route = std::fopen(routeFile, "r");
    char header[32]{};
    if (route) { std::fscanf(route, "%31s", header); std::fclose(route); }
    check(std::strcmp(header, "ROBOT_NAV_ROUTE") == 0, "route header");
    std::remove(mapFile);
    std::remove(routeFile);
    if (!failures) std::puts("All file tests passed.");
    return failures ? 1 : 0;
}
