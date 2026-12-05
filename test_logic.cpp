#include "app/src/main/cpp/game.h"
#include <cstdio>
#include <cassert>
using namespace sr;
static bool fin(float v) { return std::isfinite(v); }
int main() {
    Game g; g.init();
    Input in;
    int enters = 0, maxWanted = 0, maxPolice = 0; bool diedOnce = false;
    for (int f = 0; f < 60 * 240; f++) {
        float t = f / 60.f;
        // scripted play: get into the car at 2s, drive with wandering steer, jump out at 100s, run around
        in.action = (std::fmod(t, 40.f) > 2.f && std::fmod(t, 40.f) < 2.2f);
        bool driving = g.pcar >= 0;
        in.jy = driving ? 1.f : 0.8f;
        in.jx = 0.6f * std::sin(t * 0.7f) + 0.3f * std::sin(t * 2.3f);
        in.brake = std::fmod(t, 17.f) < 0.5f;
        in.camDX = (f % 300 == 0) ? 20.f : 0.f;
        bool wasIn = g.pcar >= 0;
        g.update(1.f / 60.f, in);
        if (!wasIn && g.pcar >= 0) enters++;
        maxWanted = std::max(maxWanted, g.wanted);
        int pol = 0; for (auto& c : g.cars) if (c.kind == 2 && c.alive) pol++;
        maxPolice = std::max(maxPolice, pol);
        if (g.dead) diedOnce = true;
        assert(fin(g.px) && fin(g.pz) && fin(g.camX) && fin(g.camY) && fin(g.camZ) && fin(g.hp));
        for (auto& c : g.cars) assert(fin(c.x) && fin(c.z) && fin(c.h) && fin(c.sp));
        for (auto& p : g.peds) assert(fin(p.x) && fin(p.z) && fin(p.y));
        assert(g.px > -10 && g.px < WORLD + 10 && g.pz > -10 && g.pz < WORLD + 10);
    }
    printf("OK  buildings=%zu cars=%zu peds=%zu enters=%d kills=%d cash=%d maxWanted=%d maxPolice=%d died=%d hp=%.0f\n",
           g.bld.size(), g.cars.size(), g.peds.size(), enters, g.kills, g.cash, maxWanted, maxPolice, (int)diedOnce, g.hp);
    return 0;
}
