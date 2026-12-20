#include "../src/layout.h"
#include <cstdio>

int main() {
    int failures=0;
    for (int i=0;i<CELLS;++i) {
        for (int m=0;m<2;++m) {
            Layout::ViewMode mode=Layout::ViewMode(m);
            sf::Vector2f c=Layout::center(i,mode);
            if (Layout::cellAt({int(c.x),int(c.y)},mode)!=i) ++failures;
        }
    }
    if (failures) std::printf("View mapping failures: %d\n",failures);
    else std::puts("Both view mappings passed.");
    return failures ? 1 : 0;
}
