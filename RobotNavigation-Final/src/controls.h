#pragma once
#include "layout.h"
#include "simulator.h"
#include "file_store.h"

// Converts SFML input events into actions on the simulation.
class Controls {
    Simulator& sim;
    const NameTrie& names;
    bool dragging = false;
    int lastCell = -1;
    int queryLength = 0;
    int customWeights[CELLS]{}, customStart = 0, customGoal = 0;
    const char* message = nullptr;
    float messageTime = 0;

    void notify(const char* text) {
        message = text;
        messageTime = 4.f;
    }
    void saveMap() {
        notify(FileStore::saveMap(sim) ? "Map saved" : "Map save failed");
    }
    void loadMap() {
        if (!FileStore::loadMap(sim)) {
            notify("Map missing or invalid");
            return;
        }
        mapId = 0;
        customStart = sim.start;
        customGoal = sim.goal;
        for (int i = 0; i < CELLS; ++i) customWeights[i] = sim.weight[i];
        typing = false;
        notify("Saved map loaded");
    }
    void exportRoute() {
        if (!sim.route.head) {
            notify("Run a route before exporting");
            return;
        }
        notify(FileStore::exportRoute(sim) ? "Route exported" : "Route export failed");
    }

    int pickCell(sf::Vector2i p) const {
        // Wall tops are drawn 24 pixels above the grid in isometric view.
        if (mode == Layout::Isometric) {
            int wallTop = Layout::cellAt({p.x, p.y + 24}, mode);
            if (wallTop >= 0 && sim.weight[wallTop] == WALL) return wallTop;
        }
        return Layout::cellAt(p, mode);
    }
    void runOrPause() {
        if (sim.running()) sim.paused = !sim.paused;
        else sim.startRun();
    }
    void changeMap(int id) {
        typing = false;
        mapId = id;
        if (id == 0) {
            sim.start = customStart;
            sim.goal = customGoal;
            for (int i = 0; i < CELLS; ++i) sim.weight[i] = customWeights[i];
            sim.clearRun();
            return;
        }
        sim.loadMap(mapId);
    }
    void keyPressed(sf::Keyboard::Key key) {
        if (typing) {
            if (key == sf::Keyboard::BackSpace && queryLength) query[--queryLength] = 0;
            if (key == sf::Keyboard::Escape) {
                typing = false;
                queryLength = 0;
                query[0] = 0;
            }
            if (key == sf::Keyboard::Enter) {
                int found = names.prefix(query);
                if (found > 0) changeMap(found);
                typing = false;
            }
            return;
        }
        switch (key) {
        case sf::Keyboard::Num1: tool = WallTool; break;
        case sf::Keyboard::Num2: tool = TerrainTool; break;
        case sf::Keyboard::Num3: tool = StartTool; break;
        case sf::Keyboard::Num4: tool = GoalTool; break;
        case sf::Keyboard::Space: runOrPause(); break;
        case sf::Keyboard::R: changeMap(mapId); break;
        case sf::Keyboard::V:
            mode = mode == Layout::Isometric ? Layout::TopDown : Layout::Isometric;
            break;
        default: break;
        }
    }
    void textEntered(unsigned character) {
        bool letter = (character >= 'a' && character <= 'z') ||
                      (character >= 'A' && character <= 'Z');
        if (typing && letter && queryLength < 30) {
            query[queryLength++] = char(character);
            query[queryLength] = 0;
        }
    }
    void click(sf::Vector2i p) {
        int cell = pickCell(p);
        if (cell >= 0) {
            typing = false;
            dragging = true;
            lastCell = cell;
            sim.edit(cell, tool);
            return;
        }
        for (int i = 0; i < 4; ++i) {
            if (Layout::tools[i].contains(p)) {
                tool = Tool(i);
                typing = false;
                return;
            }
        }
        if (Layout::views[0].contains(p)) {
            typing = false;
            mode = Layout::Isometric;
        } else if (Layout::views[1].contains(p)) {
            typing = false;
            mode = Layout::TopDown;
        } else if (Layout::run.contains(p)) {
            typing = false;
            runOrPause();
        } else if (Layout::reset.contains(p)) {
            changeMap(mapId);
        } else if (Layout::prev.contains(p)) {
            changeMap(mapId == 0 ? 3 : (mapId + 1) % 3 + 1);
        } else if (Layout::next.contains(p)) {
            changeMap(mapId % 3 + 1);
        } else if (Layout::search.contains(p)) {
            typing = true;
            queryLength = 0;
            query[0] = 0;
        } else if (Layout::saveMap.contains(p)) {
            typing = false;
            saveMap();
        } else if (Layout::loadMap.contains(p)) {
            loadMap();
        } else if (Layout::exportRoute.contains(p)) {
            typing = false;
            exportRoute();
        }
    }
    void moveMouse(sf::Vector2i p) {
        if (!dragging || (tool != WallTool && tool != TerrainTool)) return;
        int cell = pickCell(p);
        if (cell >= 0 && cell != lastCell) {
            sim.edit(cell, tool);
            lastCell = cell;
        }
    }
public:
    int mapId = 1;
    Tool tool = WallTool;
    Layout::ViewMode mode = Layout::Isometric;
    bool typing = false;
    char query[32]{};

    Controls(Simulator& simulation, const NameTrie& mapNames)
        : sim(simulation), names(mapNames) {}

    void update(float dt) {
        if (messageTime > 0) {
            messageTime -= dt;
            if (messageTime <= 0) message = nullptr;
        }
    }
    const char* notice() const { return message; }

    void handle(const sf::Event& event, const sf::RenderWindow& window) {
        if (event.type == sf::Event::KeyPressed) keyPressed(event.key.code);
        if (event.type == sf::Event::TextEntered) textEntered(event.text.unicode);
        if (event.type == sf::Event::LostFocus ||
            (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)) {
            dragging = false;
            lastCell = -1;
        }
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f p = window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y});
            click({int(p.x), int(p.y)});
        }
        if (event.type == sf::Event::MouseMoved) {
            sf::Vector2f p = window.mapPixelToCoords({event.mouseMove.x, event.mouseMove.y});
            moveMouse({int(p.x), int(p.y)});
        }
    }
};
