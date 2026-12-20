#pragma once
#include "layout.h"
#include "simulator.h"
#include <cmath>
#include <cstdio>

// SFML draws in 2D. The board and robot use an isometric projection
// with shaded top/side faces to create the 3D appearance.
class Dashboard {
    sf::RenderTarget& target;
    sf::Font& regular;
    sf::Font& bold;
    using V = sf::Vector2f;
    Layout::ViewMode mode = Layout::Isometric;
    float hover[14]{}, frameDt = .016f;
    int hoverCell = -1;
    sf::Vector2i mousePosition{-1,-1};
    const sf::Color ink{230, 239, 252}, muted{145, 165, 193};
    const sf::Color edge{48, 68, 96}, panel{20, 31, 49};
    const sf::Color teal{55, 226, 192}, cyan{73, 168, 255};
    const sf::Color amber{255, 190, 93};
    static V shift(V p, float x, float y) { return {p.x + x, p.y + y}; }
    static sf::Uint8 mixChannel(int a, int b, float amount) {
        return sf::Uint8(a + (b - a) * amount);
    }
    static sf::Color mix(sf::Color a, sf::Color b, float f) {
        return {mixChannel(a.r,b.r,f), mixChannel(a.g,b.g,f),
                mixChannel(a.b,b.b,f), mixChannel(a.a,b.a,f)};
    }
    float hoverAmount(int id, bool hot) {
        // Frame-rate-independent easing towards the current hover state.
        float f = 1.f-std::exp(-14.f*frameDt);
        hover[id] += ((hot ? 1.f : 0.f)-hover[id])*f;
        return hover[id];
    }
    void rect(float x, float y, float w, float h, sf::Color c) {
        sf::RectangleShape s({w, h}); s.setPosition(x, y); s.setFillColor(c); target.draw(s);
    }
    void round(float x, float y, float w, float h, float radius, sf::Color c) {
        sf::ConvexShape s; s.setPointCount(28);
        const float cx[4] = {x+w-radius, x+w-radius, x+radius, x+radius};
        const float cy[4] = {y+radius, y+h-radius, y+h-radius, y+radius};
        for (int corner = 0; corner < 4; ++corner) {
            for (int j = 0; j < 7; ++j) {
                float a = (-90.f + corner*90.f + j*15.f) * 0.0174532925f;
                s.setPoint(corner*7+j, {cx[corner]+radius*std::cos(a), cy[corner]+radius*std::sin(a)});
            }
        }
        s.setFillColor(c); target.draw(s);
    }
    void card(float x, float y, float w, float h) {
        round(x, y+4, w, h, 16, sf::Color(6, 12, 23));
        round(x, y, w, h, 16, edge);
        round(x+1, y+1, w-2, h-2, 15, panel);
    }
    void text(const char* str, float x, float y, unsigned size, sf::Color c, bool strong = false) {
        sf::Text t(str, strong ? bold : regular, size);
        t.setFillColor(c); t.setPosition(x, y); target.draw(t);
    }
    void dot(V p, float r, sf::Color c) {
        sf::CircleShape s(r); s.setOrigin(r, r); s.setPosition(p); s.setFillColor(c); target.draw(s);
    }
    void ellipse(V p, float rx, float ry, sf::Color c) {
        sf::CircleShape s(1, 32); s.setOrigin(1, 1); s.setScale(rx, ry);
        s.setPosition(p); s.setFillColor(c); target.draw(s);
    }
    void line(V a, V b, float width, sf::Color c) {
        float dx = b.x-a.x, dy = b.y-a.y;
        float length = std::sqrt(dx*dx + dy*dy);
        if (length < .01f) return;
        sf::RectangleShape s({length, width}); s.setOrigin(0, width/2);
        s.setPosition(a); s.setRotation(std::atan2(dy, dx)*57.2957795f);
        s.setFillColor(c); target.draw(s);
    }
    void face(V a, V b, V c, V d, sf::Color color) {
        sf::Vertex q[4] = {sf::Vertex(a,color), sf::Vertex(b,color), sf::Vertex(c,color), sf::Vertex(d,color)};
        target.draw(q, 4, sf::Quads);
    }
    void outline(V a, V b, V c, V d, sf::Color color) {
        line(a,b,1,color); line(b,c,1,color); line(c,d,1,color); line(d,a,1,color);
    }
    void background() {
        sf::Vertex q[4] = {
            sf::Vertex({0,0}, sf::Color(15,24,41)),
            sf::Vertex({float(Layout::WIDTH),0}, sf::Color(24,34,57)),
            sf::Vertex({float(Layout::WIDTH),float(Layout::HEIGHT)}, sf::Color(10,17,30)),
            sf::Vertex({0,float(Layout::HEIGHT)}, sf::Color(11,19,33))
        };
        target.draw(q, 4, sf::Quads);
    }
    void brand() {
        card(24, 18, 1272, 72);
        round(38, 29, 50, 50, 12, sf::Color(23, 59, 77));
        V t{63,37}, r{80,46}, b{63,55}, l{46,46};
        face(t,r,b,l,teal); face(l,b,{63,70},{46,60},sf::Color(23,133,132));
        face(b,r,{80,60},{63,70},sf::Color(37,176,163));
        text("Robot Navigation", 103, 25, 30, ink, true);
        text("AUTONOMOUS SYSTEMS  /  DATA STRUCTURES LAB", 104, 60, 13, muted);
        round(1056, 35, 218, 36, 18, sf::Color(20, 54, 58));
        text("SIMULATION ONLINE", 1083, 43, 15, teal, true);
    }
    void tile(int col, int row, const Simulator& sim) {
        int i = row*COLS+col;
        // Inset each diamond slightly to leave a visible grid seam.
        constexpr float m = .045f;
        V t = Layout::point(col+m,row+m,mode);
        V r = Layout::point(col+1-m,row+m,mode);
        V b = Layout::point(col+1-m,row+1-m,mode);
        V l = Layout::point(col+m,row+1-m,mode);
        bool wall = sim.weight[i] == WALL;
        float h = wall && mode == Layout::Isometric ? 24.f : 0.f;
        sf::Color top(39, 57, 80);
        if (sim.weight[i] == TERRAIN) top = sf::Color(133, 86, 42);
        if (sim.closed[i]) top = sf::Color(34, 91, 137);
        if (sim.queued[i]) top = sf::Color(44, 130, 185);
        if (sim.onPath[i]) top = sf::Color(35, 160, 140);
        if (wall) top = sf::Color(113, 112, 174);
        if (i == sim.start) top = sf::Color(35, 181, 152);
        if (i == sim.goal) top = sf::Color(223, 143, 56);
        if (wall && mode == Layout::Isometric) {
            V tt = shift(t,0,-h), rr = shift(r,0,-h), bb = shift(b,0,-h), ll = shift(l,0,-h);
            face(ll,bb,b,l,sf::Color(58, 57, 99));
            face(bb,rr,r,b,sf::Color(79, 77, 132));
            line(ll,bb,1.3f,sf::Color(147,141,203));
            t=tt; r=rr; b=bb; l=ll;
        }
        face(t,r,b,l,top);
        outline(t,r,b,l,wall ? sf::Color(143,139,199) : sf::Color(53,74,98));
        // Draw each half of the route on its own tile, before nearer walls.
        if (sim.onPath[i]) {
            V p=Layout::center(i,mode);
            int links[2] = {sim.previous[i],sim.routeNext[i]};
            for (int link : links) if (link >= 0 && sim.onPath[link]) {
                V q=Layout::center(link,mode);
                V mid{(p.x+q.x)*.5f,(p.y+q.y)*.5f};
                line(p,mid,5,sf::Color(30,110,105)); line(p,mid,2.4f,teal);
            }
        }
        if (wall && mode == Layout::Isometric) {
            line(shift(l,5,-1),shift(b,-2,-3),1.2f,sf::Color(160,151,218));
        } else if (sim.weight[i] == TERRAIN && !sim.onPath[i] && !sim.closed[i]) {
            V p = Layout::center(i,mode);
            line(shift(p,-6,2),shift(p,1,-2),1.4f,amber);
            line(shift(p,0,4),shift(p,7,0),1.4f,amber);
        }
        if (i == sim.goal) {
            V p = Layout::center(i,mode);
            ellipse(p,7,3, sf::Color(255,226,157));
            line(p,shift(p,0,-15),2,amber);
            face(shift(p,0,-15),shift(p,11,-12),shift(p,11,-7),shift(p,0,-10),amber);
        }
        if (i == sim.start) {
            V p=Layout::center(i,mode);
            ellipse(p,8,3,sf::Color(105,249,212));
            ellipse(p,5,1.8f,sf::Color(28,111,103));
        }
        if (i == hoverCell) {
            sf::Color highlight(110,224,255);
            line(t,r,2,highlight); line(r,b,2,highlight);
            line(b,l,2,highlight); line(l,t,2,highlight);
        }
    }
    static V robotPoint(V p, float x, float y) {
        return shift(p, x * 1.25f, y * 1.25f);
    }
    void robot(V p, float time, bool moving) {
        float bob = std::sin(time*5.f)*(moving ? 1.4f : .7f);
        p.y -= 3 + bob;
        ellipse(robotPoint(p,0,3),23,8,sf::Color(5,15,26,145));
        // Two visible wheels and a shaded body.
        ellipse(robotPoint(p,-12,0),6,9,sf::Color(10,20,35));
        ellipse(robotPoint(p,12,0),6,9,sf::Color(10,20,35));
        dot(robotPoint(p,-12,0),2.5f,cyan); dot(robotPoint(p,12,0),2.5f,cyan);
        V t=robotPoint(p,0,-24), r=robotPoint(p,15,-17);
        V b=robotPoint(p,0,-10), l=robotPoint(p,-15,-17);
        face(l,b,shift(b,0,16),shift(l,0,16),sf::Color(33,83,119));
        face(b,r,shift(r,0,16),shift(b,0,16),sf::Color(27,56,90));
        face(t,r,b,l,sf::Color(104,212,236));
        outline(t,r,b,l,sf::Color(166,239,255));
        line(shift(l,3,5),shift(b,-3,5),3,teal);
        line(shift(b,4,5),shift(r,-3,5),3,cyan);
        line(shift(t,0,4),shift(t,0,-10),2,sf::Color(140,183,208));
        dot(shift(t,0,-10),3.5f+std::sin(time*4)*.6f, sf::Color(55,226,192,150));
        dot(shift(t,0,-10),1.7f,teal);
    }
    void flatRobot(V p, float time, bool moving) {
        float pulse=std::sin(time*4.f);
        dot(shift(p,1,2),11,sf::Color(7,17,28,170));
        dot(p,10.5f+(.5f*pulse),sf::Color(29,143,131));
        dot(p,8,sf::Color(24,65,88));
        rect(p.x-6,p.y-5,12,9,sf::Color(106,212,236));
        rect(p.x-4,p.y-3,8,3,sf::Color(20,47,69));
        dot(shift(p,0,5),1.8f, moving ? teal : cyan);
    }
    void board(const Simulator& sim, float time) {
        card(24,106,912,630);
        text("01  /  ROUTING CANVAS", 44, 120, 14, cyan, true);
        text("Navigation field", 44, 141, 26, ink, true);
        button(Layout::views[0],"Isometric",mode == Layout::Isometric,mousePosition,9);
        button(Layout::views[1],"2D view",mode == Layout::TopDown,mousePosition,10);
        if (mode == Layout::Isometric) {
            V t=Layout::project(-.25f,-.25f), r=Layout::project(COLS+.25f,-.25f);
            V b=Layout::project(COLS+.25f,ROWS+.25f), l=Layout::project(-.25f,ROWS+.25f);
            face(shift(t,0,20),shift(r,0,20),shift(b,0,20),shift(l,0,20),sf::Color(8,17,29));
            face(l,b,shift(b,0,13),shift(l,0,13),sf::Color(22,39,59));
            face(b,r,shift(r,0,13),shift(b,0,13),sf::Color(28,49,72));
            face(t,r,b,l,sf::Color(22,38,57));
        } else {
            round(113,194,734,496,10,sf::Color(8,17,29));
            round(113,191,734,496,10,sf::Color(28,49,72));
        }
        // Back-to-front order keeps raised walls in front of distant cells.
        for (int depth = 0; depth < COLS+ROWS-1; ++depth)
            for (int row = 0; row < ROWS; ++row) {
                int col = depth-row;
                if (col >= 0 && col < COLS) tile(col,row,sim);
            }
        V pos = Layout::center(sim.robot,mode);
        if (sim.phase == Driving && sim.next) {
            V end = Layout::center(sim.next->cell,mode);
            float f = sim.elapsed / .16f;
            if (f > 1) f = 1;
            pos = {pos.x+(end.x-pos.x)*f, pos.y+(end.y-pos.y)*f};
        }
        bool moving=sim.phase == Driving && !sim.paused;
        if (mode == Layout::Isometric) robot(pos,time,moving);
        else flatRobot(pos,time,moving);
        rect(44,681,872,1,edge);
        dot({53,706},5,sf::Color(113,112,174)); text("Wall",65,695,16,muted);
        dot({157,706},5,amber); text("Terrain",169,695,16,muted);
        dot({280,706},5,cyan); text("Search",292,695,16,muted);
        dot({408,706},5,teal); text("Route",420,695,16,muted);
        text("4-direction movement", 731,695,15,muted);
    }
    void button(Layout::Rect r, const char* name, bool active, sf::Vector2i mouse, int id, bool primary = false) {
        float h=hoverAmount(id,r.contains(mouse));
        float y=r.y-2.f*h;
        sf::Color base=primary ? sf::Color(29,143,131) : active ? sf::Color(27,71,93) : sf::Color(26,42,62);
        sf::Color lit=primary ? sf::Color(40,175,156) : sf::Color(39,68,91);
        if (h > .02f) round(r.x-2,y-2,r.w+4,r.h+4,11,sf::Color(73,168,255,sf::Uint8(45*h)));
        round(r.x,y,r.w,r.h,9,mix(active ? cyan : edge,cyan,h*.8f));
        round(r.x+1,y+1,r.w-2,r.h-2,8,mix(base,lit,h));
        text(name,r.x+12,y+8,17,primary || active ? ink : mix(muted,ink,h),primary || active);
    }
    void controls(const Simulator& sim, Tool tool, const MapTree& maps, int mapId,
                  const char* query, bool typing, sf::Vector2i mouse) {
        card(956,106,340,630);
        text("02  /  CONTROL DECK",972,120,14,cyan,true);
        text("Edit tools",972,140,22,ink,true);
        const char* toolNames[4] = {"Wall", "Terrain x5", "Start", "Goal"};
        for (int i=0;i<4;++i) button(Layout::tools[i],toolNames[i],int(tool)==i,mouse,i);
        const char* runName = sim.running() ? (sim.paused ? "Resume simulation" : "Pause simulation")
            : sim.phase == Ready ? "Run route planner" : "Run again";
        button(Layout::run,runName,false,mouse,4,true);
        button(Layout::reset,"Reset current map",false,mouse,5);
        text("MAP PRESET",972,389,13,muted,true);
        button(Layout::prev,"<",false,mouse,6); button(Layout::next,">",false,mouse,7);
        const MapTree::Node* map = maps.find(mapId);
        if (map) text(map->name,1030,431,18,ink,true);
        else if (mapId == 0) text("Custom map",1030,431,18,ink,true);
        float h=hoverAmount(8,Layout::search.contains(mouse));
        round(972,470,308,36,8,typing ? cyan : mix(edge,cyan,h));
        round(973,471,306,34,7,sf::Color(13,23,38));
        text(*query ? query : "Search map name / click",983,477,15,*query ? ink : muted);
        text("ROUTE TELEMETRY",972,521,14,cyan,true);
        const char* names[3] = {"Cells visited","Route steps","Total cost"};
        int values[3] = {sim.visited,sim.steps,sim.cost};
        for (int i=0;i<3;++i) {
            float y=548+i*55.f;
            round(972,y,308,47,9,sf::Color(25,42,63));
            text(names[i],985,y+11,17,muted);
            char number[24]; std::snprintf(number,sizeof(number),"%d",values[i]);
            text(number,1225,y+9,19,teal,true);
        }
    }
public:
    Dashboard(sf::RenderTarget& t, sf::Font& f, sf::Font& b) : target(t), regular(f), bold(b) {}
    void draw(const Simulator& sim, Tool tool, const MapTree& maps, int mapId,
              const char* query, bool typing, sf::Vector2i mouse, float time,
              Layout::ViewMode view = Layout::Isometric, float dt = .016f,
              const char* notice = nullptr) {
        mode=view; mousePosition=mouse; frameDt=dt > .1f ? .1f : dt;
        hoverCell=Layout::cellAt(mouse,mode);
        if (mode == Layout::Isometric) {
            int cap=Layout::cellAt({mouse.x,mouse.y+24},mode);
            if (cap>=0 && sim.weight[cap]==WALL) hoverCell=cap;
        }
        background(); brand();
        dot({1073,53},4.5f+std::sin(time*3)*.8f,teal);
        board(sim,time); controls(sim,tool,maps,mapId,query,typing,mouse);
        card(24,752,1272,64);
        dot({46,784},5,sim.phase == Blocked ? amber : teal);
        text(notice ? notice : sim.status(),60,770,18,ink,true);
        button(Layout::saveMap,"Save map",false,mouse,11);
        button(Layout::loadMap,"Load map",false,mouse,12);
        button(Layout::exportRoute,"Export route",false,mouse,13);
        text("DIJKSTRA  /  WEIGHTED GRAPH",826,773,16,muted,true);
        text("DS LAB / 01",1156,773,16,cyan,true);
    }
};
