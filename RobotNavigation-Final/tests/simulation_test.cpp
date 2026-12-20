#include "../src/simulator.h"
#include <cstdio>

int main() {
    int failures=0;
    auto check=[&](bool ok,const char* name) {
        if (!ok) { std::printf("FAIL: %s\n",name); ++failures; }
    };
    Simulator sim;
    sim.start=0; sim.goal=2;
    for (int i=0;i<CELLS;++i) sim.weight[i]=WALL;
    // Direct route costs 6. The four-step detour costs 4.
    sim.weight[0]=NORMAL; sim.weight[1]=TERRAIN; sim.weight[2]=NORMAL;
    sim.weight[COLS]=NORMAL; sim.weight[COLS+1]=NORMAL; sim.weight[COLS+2]=NORMAL;
    sim.startRun();
    for (int i=0;i<=CELLS && sim.phase==Searching;++i) sim.searchStep();
    check(sim.phase==Driving && sim.cost==4 && sim.steps==4,"weighted detour");
    sim.paused=true; sim.update(1);
    check(sim.robot==sim.start && sim.phase==Driving,"pause");
    sim.paused=false; sim.update(2);
    check(sim.phase==Complete && sim.robot==sim.goal,"robot arrival");
    sim.weight[COLS]=WALL; sim.weight[1]=WALL;
    sim.startRun();
    for (int i=0;i<=CELLS && sim.phase==Searching;++i) sim.searchStep();
    check(sim.phase==Blocked,"unreachable goal");
    if (!failures) std::puts("All simulation tests passed.");
    return failures ? 1 : 0;
}
