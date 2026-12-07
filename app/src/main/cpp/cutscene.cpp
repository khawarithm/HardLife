// Cutscene sinematik: tidur (time-lapse), ditangkap, dirampok, makan, minum, isi bensin. Gameplay dibekukan; kamera, pose, bingkai film dan teks diatur di sini.
#include <cstdarg>
#include <cstdio>
#include "game.h"
static std::string fmt(const char* f, ...) { char b[200]; va_list a; va_start(a, f); std::vsnprintf(b, sizeof b, f, a); va_end(a); return b; }

void Game::startCut(int type, float dur, const std::string& cap, std::function<void()> end) {
    if (cut.on) return;
    cut = Cutscene(); cut.on = true; cut.type = type; cut.dur = dur; cut.cap = cap; cut.onEnd = end; cut.restore = panel; cut.wasRiding = riding;
    cut.fp = riding ? D().pos : pos; cut.face = riding ? D().h : face; cut.gh0 = gh; cut.gh1 = gh; panel = PN_NONE;
    for (auto& p : ptr) { p.on = false; p.role = 0; }
    if (!riding && type == CUT_ROB) { /* menghadap perampok diatur di cutTick */ }
}

static float ease(float x) { x = clampf(x, 0, 1); return x * x * (3 - 2 * x); }

void Game::cutTick(float dt) {
    cut.t += dt; tAnim += dt; float k = clampf(cut.t / cut.dur, 0, 1);
    Anim a = A_IDLE; switch (cut.type) {
        case CUT_SLEEP: a = A_KO; gh = std::fmod(cut.gh0 + (cut.gh1 - cut.gh0) * ease(k), 24.f); break;
        case CUT_ARREST: case CUT_ROB: a = cut.wasRiding ? A_RIDE : A_SURRENDER; break;
        case CUT_EAT: a = A_EAT; break; case CUT_DRINK: a = A_DRINK; break;
        case CUT_REFUEL: a = cut.wasRiding ? A_RIDE : A_IDLE; own.fuel = cut.fuel0 + (cut.fuel1 - cut.fuel0) * ease(k); break;
    }
    blendPose(pPose, poseFor(a, tAnim * 6, cut.t * 1.0f, 0), std::min(1.f, dt * 10));
    if (cut.type == CUT_ROB) for (auto& n : npcs) if (n.uid == cut.npcUid) {       // perampok menodong: menghadap pemain
        V3 d = cut.fp - n.pos; n.h = std::atan2(d.x, d.z); blendPose(n.pose, poseFor(A_TALK, tAnim * 4, cut.t * 1.7f, 0), std::min(1.f, dt * 8));
        if (!cut.wasRiding) face = std::atan2(-d.x, -d.z); }
    if (cut.t >= cut.dur) {
        int ty = cut.type; auto f = cut.onEnd; int rp = cut.restore; cut.on = false;
        if (ty == CUT_EAT || ty == CUT_DRINK || ty == CUT_REFUEL) panel = (Panel)rp;
        if (ty == CUT_ARREST) { if (f) startFade(f); }
        else if (f) f();
    }
}

bool Game::cutCam(V3& eye, V3& look) {
    float t = cut.t, f = cut.face; V3 fp = cut.fp, dir(std::sin(f), 0, std::cos(f)), rt(std::cos(f), 0, -std::sin(f));
    switch (cut.type) {
    case CUT_EAT: case CUT_DRINK: { float a = f + .55f + t * .12f; eye = fp + V3(std::sin(a), 0, std::cos(a)) * (2.5f - t * .1f) + V3(0, 1.45f, 0); look = fp + V3(0, 1.35f, 0); return true; }
    case CUT_SLEEP: { float a = .7f + t * .1f; eye = fp + V3(std::sin(a) * 3.6f, 2.5f, std::cos(a) * 3.6f); look = fp + V3(0, .6f, 0); return true; }
    case CUT_ARREST: { eye = fp + rt * (3.8f - t * .35f) + dir * 1.0f + V3(0, 1.25f, 0); look = fp + dir * 1.0f + V3(0, 1.2f, 0); return true; }
    case CUT_ROB: { V3 rp = fp + dir * 2; for (auto& n : npcs) if (n.uid == cut.npcUid) rp = n.pos; V3 m = (fp + rp) * .5f, d = rp - fp; d.y = 0; V3 p = V3(-d.z, 0, d.x).norm(); eye = m + p * (3.6f - t * .3f) + V3(0, 1.4f, 0); look = m + V3(0, 1.3f, 0); return true; }
    case CUT_REFUEL: { float a = f + 1.4f + t * .18f; eye = fp + V3(std::sin(a), 0, std::cos(a)) * 4.0f + V3(0, 1.3f, 0); look = fp + V3(0, .8f, 0); return true; }
    }
    return false;
}

// kasur + pemain berbaring (tidur), polisi (ditangkap)
void Game::drawCutProps() {
    V3 fp = cut.fp; M4 base = M4::T({fp.x, 0, fp.z}) * M4::RY(cut.face);
    gfx.draw(bedG, base); drawHuman(gfx, hPlayer, cupG, bunG, base * M4::T({0, .66f, .55f}) * M4::RX(-PI / 2), pPose);
}

void Game::drawCut() {
    float t = cut.t, d = cut.dur, bars = 40 * u * ease(std::min(t / .45f, (d - t) / .45f + .0f)); if (bars < 0) bars = 0;
    // efek layar per adegan
    if (cut.type == CUT_ARREST) { bool r = ((int)(t * 4)) % 2 == 0; gfx.rect(0, 0, (float)W, (float)H, r ? 1.f : .1f, .1f, r ? .1f : 1.f, .16f); }
    if (cut.type == CUT_ROB) gfx.rect(0, 0, (float)W, (float)H, .6f, 0, 0, .1f + .06f * std::sin(t * 9));
    if (cut.type == CUT_SLEEP) { float dark = .5f * (.5f - .5f * std::cos(clampf(t / d, 0, 1) * 2 * PI)); gfx.rect(0, 0, (float)W, (float)H, 0, 0, .05f, dark);
        for (int i = 0; i < 3; i++) { float ph = std::fmod(t * .5f + i * .33f, 1.f), x = W * .5f + 20 * u + i * 12 * u + std::sin(ph * 6 + i) * 6 * u, y = H * .4f - ph * 70 * u; std::string z = i == 0 ? "Z" : i == 1 ? "z" : "z"; gfx.text(x, y, (3.4f - i * .7f) * u, z, .9f, .95f, 1, 1 - ph); } }
    if (cut.type == CUT_REFUEL) { float k = clampf(own.fuel / 100, 0, 1), bw = 140 * u, bx = (W - bw) / 2, by = H - bars - 34 * u; gfx.rrect(bx - 3 * u, by - 3 * u, bw + 6 * u, 16 * u, 4 * u, 0, 0, 0, .6f); bar(bx, by, bw, 10 * u, k, 1.f, .85f, .2f);
        std::string s = fmt("TANGKI %d%%", (int)own.fuel); gfx.text((W - gfx.textW(s, 1.8f * u)) / 2, by - 14 * u, 1.8f * u, s, 1, 1, 1); }
    gfx.rect(0, 0, (float)W, bars, 0, 0, 0, 1); gfx.rect(0, H - bars, (float)W, bars, 0, 0, 0, 1);
    std::string shown = cut.cap.substr(0, std::min(cut.cap.size(), (size_t)(t * 22 + 1))); float cs = 3.2f * u;
    gfx.limit(10 * u, W - 10 * u); gfx.text((W - gfx.textW(cut.cap, cs)) / 2, H - bars + (bars - 8 * cs) / 2, cs, shown, 1, .95f, .75f, ease(t / .5f));
    float fa = (cut.type == CUT_ARREST || cut.type == CUT_SLEEP) ? ease((t - (d - .7f)) / .7f) : 0.f; if (fa > 0) gfx.rect(0, 0, (float)W, (float)H, 0, 0, 0, fa);
    gfx.limit(0, (float)W);
    if (btn(60, W - 62 * u, bars + 4 * u, 56 * u, 16 * u, "LEWATI")) cut.t = std::max(cut.t, cut.dur - .05f);
}
