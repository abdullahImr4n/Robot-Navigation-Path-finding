#include "dashboard.h"
#include "controls.h"
#include <cstdio>
#include <cstring>

bool loadFont(sf::Font& font, const char* const* paths, int count) {
    for (int i = 0; i < count; ++i) {
        std::FILE* file = std::fopen(paths[i], "rb");
        if (!file) continue;
        std::fclose(file);
        if (font.loadFromFile(paths[i])) return true;
    }
    return false;
}

bool loadFonts(sf::Font& regular, sf::Font& bold) {
    const char* normalPaths[] = {
        "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    const char* boldPaths[] = {
        "C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf"
    };
    if (!loadFont(regular, normalPaths, 4)) return false;
    return loadFont(bold, boldPaths, 4) || loadFont(bold, normalPaths, 4);
}

void fitView(sf::RenderWindow& window) {
    // Keep the dashboard proportions when the window is resized.
    sf::Vector2u size = window.getSize();
    if (!size.x || !size.y) return;
    float actual = float(size.x) / float(size.y);
    float wanted = float(Layout::WIDTH) / float(Layout::HEIGHT);
    sf::FloatRect viewport(0, 0, 1, 1);
    if (actual > wanted) {
        viewport.width = wanted / actual;
        viewport.left = (1 - viewport.width) * .5f;
    } else {
        viewport.height = actual / wanted;
        viewport.top = (1 - viewport.height) * .5f;
    }
    sf::View view(sf::FloatRect(0, 0, Layout::WIDTH, Layout::HEIGHT));
    view.setViewport(viewport);
    window.setView(view);
}

// Optional image export used by the automated visual checks.
int savePreview(const char* kind, const char* file, Simulator& sim,
                Controls& controls, const MapTree& maps, sf::Font& regular, sf::Font& bold) {
    sf::RenderTexture frame;
    if (!frame.create(Layout::WIDTH, Layout::HEIGHT)) return 2;
    if (std::strcmp(kind, "--preview-2d") == 0) controls.mode = Layout::TopDown;
    if (std::strcmp(kind, "--preview-idle") != 0) {
        sim.startRun();
        while (sim.phase == Searching) sim.searchStep();
        if (sim.phase == Driving) sim.update(.65f);
    }
    frame.clear(sf::Color(10, 17, 30));
    Dashboard deck(frame, regular, bold);
    deck.draw(sim, controls.tool, maps, controls.mapId, "", false, {-1, -1}, 1.f, controls.mode);
    frame.display();
    return frame.getTexture().copyToImage().saveToFile(file) ? 0 : 3;
}

int main(int argc, char** argv) {
    sf::Font regular, bold;
    if (!loadFonts(regular, bold)) {
        std::fprintf(stderr, "A system font is required. See README.md.\n");
        return 1;
    }

    MapTree maps;
    maps.add(2, "Warehouse");
    maps.add(1, "City Blocks");
    maps.add(3, "Terrain Field");
    NameTrie names;
    names.add("City Blocks", 1);
    names.add("Warehouse", 2);
    names.add("Terrain Field", 3);
    Simulator sim;
    Controls controls(sim, names);
    sim.loadMap(controls.mapId);

    if (argc == 3 && (std::strcmp(argv[1], "--preview") == 0 ||
                      std::strcmp(argv[1], "--preview-idle") == 0 ||
                      std::strcmp(argv[1], "--preview-2d") == 0)) {
        return savePreview(argv[1], argv[2], sim, controls, maps, regular, bold);
    }

    sf::RenderWindow window(sf::VideoMode(1188, 756), "Robot Navigation | DS Lab");
    window.setFramerateLimit(60);
    fitView(window);
    Dashboard deck(window, regular, bold);
    sf::Clock clock;
    float time = 0;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > .1f) dt = .1f;
        time += dt;

        sf::Event event{};
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::Resized) fitView(window);
            controls.handle(event, window);
        }

        sim.update(dt);
        controls.update(dt);
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        window.clear(sf::Color(10, 17, 30));
        deck.draw(sim, controls.tool, maps, controls.mapId, controls.query,
                  controls.typing, {int(mouse.x), int(mouse.y)}, time, controls.mode, dt, controls.notice());
        window.display();
    }
    return 0;
}
