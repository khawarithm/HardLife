#include "human.h"

namespace {
void limb(Mesh& m, const M4& xf, float r0, float r1, float len, V3 col) {          // silinder dari titik pivot ke bawah sejauh len
    pCyl(m, xf * M4::T({0, -len / 2, 0}), r0, r1, len, 8, false, 0, 2 * PI, col);
}
}

void buildHumanMeshes(const HumanStyle& s, HumanMeshes& H) {
    V3 shirt = hexc(s.shirt), pants = hexc(s.pants), skin = hexc(s.skin), hair = hexc(s.hair), shoe = hexc(s.shoe), shirtD = shirt * .78f, skinD = skin * .9f, belt = V3(.1f, .09f, .08f);
    const M4 I; setMat(0); const int SG = 10; const float fm = s.female ? .92f : 1.f;
    // ---- badan: pinggul, pinggang, dada, bahu, leher, kepala dengan wajah
    { Mesh& m = H.torso;
      pBoxB(m, M4::T({0, .97f, 0}), {.35f * fm, .17f, .21f}, pants, .06f);                                         // pinggul
      pBoxB(m, M4::T({0, 1.06f, 0}), {.355f * fm, .035f, .215f}, belt, .01f);                                      // ikat pinggang
      pBoxB(m, M4::T({0, 1.20f, 0}), {.33f * fm, .26f, .20f}, shirt, .07f);                                        // perut/pinggang (lebih ramping)
      pBoxB(m, M4::T({0, 1.42f, 0}), {.40f * fm, .22f, .225f}, shirt, .09f);                                       // dada
      if (s.female) { pSph(m, M4::T({-.075f, 1.37f, .085f}), {.07f, .06f, .06f}, shirt, SG); pSph(m, M4::T({.075f, 1.37f, .085f}), {.07f, .06f, .06f}, shirt, SG); }
      if (s.jacket) { pBoxB(m, M4::T({0, 1.1f, 0}), {.38f * fm, .06f, .225f}, shirtD, .02f); pBox(m, M4::T({0, 1.30f, .105f}), {.012f, .48f, .01f}, V3(.85f, .85f, .85f)); pBoxB(m, M4::T({0, 1.545f, -.005f}), {.2f, .04f, .16f}, shirtD, .02f); }   // kerah, resleting
      else pBoxB(m, M4::T({0, 1.545f, .0f}), {.17f, .025f, .13f}, shirtD, .01f);
      for (int sd = -1; sd <= 1; sd += 2) pSph(m, M4::T({sd * .225f * fm, 1.485f, 0}), {.072f, .068f, .072f}, shirt, SG);                // bahu
      pCyl(m, M4::T({0, 1.585f, 0}), .045f, .052f, .09f, SG, false, 0, 2 * PI, skin);                                                   // leher
      pSph(m, M4::T({0, 1.695f, 0}), {.098f, .118f, .108f}, skin, 12);                                                                    // tempurung kepala
      pSph(m, M4::T({0, 1.655f, .018f}), {.088f, .085f, .09f}, skin, 10);                                                                // rahang/pipi
      for (int sd = -1; sd <= 1; sd += 2) {
          pSph(m, M4::T({sd * .037f, 1.705f, .092f}), {.017f, .013f, .01f}, V3(.97f, .97f, .97f), 6); pSph(m, M4::T({sd * .037f, 1.705f, .1f}), {.008f, .009f, .006f}, V3(.08f, .05f, .04f), 5);   // mata + pupil
          pBox(m, M4::T({sd * .037f, 1.73f, .097f}), {.04f, .008f, .01f}, hair * .8f);                                                       // alis
          pSph(m, M4::T({sd * .101f, 1.685f, -.005f}), {.014f, .03f, .02f}, skinD, 6);                                                       // telinga
      }
      pSph(m, M4::T({0, 1.675f, .105f}), {.016f, .024f, .02f}, skinD, 6);                                                                  // hidung
      pBox(m, M4::T({0, 1.632f, .098f}), {.045f, .007f, .008f}, V3(.55f, .25f, .25f));                                                     // mulut
      // rambut berlapis + poni
      pSph(m, M4::T({0, 1.745f, -.018f}), {.106f, .092f, .118f}, hair, 10); pSph(m, M4::T({0, 1.73f, -.06f}), {.1f, .1f, .08f}, hair, 8);
      pBox(m, M4::T({0, 1.775f, .07f}), {.17f, .03f, .045f}, hair);
      if (s.longHair || s.female) { pBoxB(m, M4::T({0, 1.58f, -.085f}), {.19f, .32f, .07f}, hair, .035f); pSph(m, M4::T({0, 1.43f, -.09f}), {.07f, .06f, .05f}, hair, 8); }
      if (s.cap) { pCyl(m, M4::T({0, 1.78f, 0}), .108f, .115f, .06f, 12, false, 0, 2 * PI, V3(.9f, .2f, .2f)); pBox(m, M4::T({0, 1.762f, .135f}), {.15f, .014f, .1f}, V3(.8f, .15f, .15f)); }
    }
    for (int sd = 0; sd < 2; sd++) {
        { Mesh& m = H.armU[sd]; V3 sl = shirt; limb(m, I, .056f, .047f, .28f, sl); pSph(m, I, {.058f, .058f, .058f}, sl, SG); if (s.shortSleeve) pCyl(m, M4::T({0, -.2f, 0}), .047f, .042f, .16f, SG, false, 0, 2 * PI, skin); pSph(m, M4::T({0, -.28f, 0}), {.042f, .042f, .042f}, s.shortSleeve ? skin : shirt, 8); }
        { Mesh& m = H.armF[sd]; V3 fc = (s.jacket && !s.shortSleeve) ? shirt : (s.shortSleeve ? skin : shirt); limb(m, I, .043f, .034f, .24f, fc); pSph(m, M4::T({0, -.24f, 0}), {.035f, .035f, .035f}, skin, 8);
          if (s.jacket && !s.shortSleeve) pCyl(m, M4::T({0, -.225f, 0}), .038f, .04f, .03f, SG, false, 0, 2 * PI, shirtD);                          // manset
          pBoxB(m, M4::T({0, -.30f, .005f}), {.075f, .08f, .035f}, skin, .015f);                                                                   // telapak tangan
          for (int f = 0; f < 4; f++) pBox(m, M4::T({-.027f + f * .018f, -.365f, .008f}), {.014f, .06f, .018f}, skin);                              // jari
          pBox(m, M4::T({sd == 0 ? .04f : -.04f, -.29f, .025f}), {.02f, .05f, .02f}, skin); }                                                        // ibu jari
        { Mesh& m = H.legU[sd]; limb(m, I, .088f, .068f, .46f, pants); pSph(m, I, {.088f, .088f, .088f}, pants, SG); pSph(m, M4::T({0, -.1f, -.02f}), {.09f, .12f, .09f}, pants, SG);
          if (s.shorts) pCyl(m, M4::T({0, -.34f, 0}), .07f, .064f, .24f, SG, false, 0, 2 * PI, skin); }
        { Mesh& m = H.legF[sd]; limb(m, I, .063f, .046f, .42f, s.shorts ? skin : pants); pSph(m, I, {.062f, .062f, .062f}, s.shorts ? skin : pants, SG); pSph(m, M4::T({0, -.12f, -.025f}), {.062f, .09f, .06f}, s.shorts ? skin : pants, SG);   // betis
          pBoxB(m, M4::T({0, -.435f, .045f}), {.1f, .075f, .25f}, shoe, .03f); pBox(m, M4::T({0, -.465f, .05f}), {.105f, .018f, .26f}, V3(.9f, .9f, .9f)); pSph(m, M4::T({0, -.43f, .165f}), {.05f, .04f, .05f}, shoe, 6); }   // sepatu + sol putih
    }
    if (s.helmet) { Mesh& m = H.helmet; V3 hc = hexc(s.helmet); pSph(m, M4::T({0, 1.715f, -.005f}), {.145f, .135f, .155f}, hc, 12); pBox(m, M4::T({0, 1.688f, .125f}), {.19f, .05f, .05f}, V3(.05f, .07f, .1f)); pSph(m, M4::T({0, 1.7f, .1f}), {.115f, .045f, .065f}, V3(.08f, .12f, .2f), 8); pBox(m, M4::T({0, 1.62f, -.02f}), {.2f, .02f, .2f}, hc * .85f); }
    { Mesh& m = H.lod;
      pBoxB(m, M4::T({0, 1.25f, 0}), {.42f, .72f, .24f}, shirt, .06f); pSph(m, M4::T({0, 1.7f, 0}), {.11f, .13f, .11f}, skin, 5); pSph(m, M4::T({0, 1.75f, -.01f}), {.115f, .1f, .12f}, hair, 5);
      for (int sd = -1; sd <= 1; sd += 2) { pBox(m, M4::T({sd * .1f, .48f, 0}), {.15f, .96f, .17f}, pants); pBox(m, M4::T({sd * .3f, 1.18f, 0}), {.1f, .6f, .12f}, shirt); } }
}

void buildHuman(Gfx& g, HumanGfx& h, const HumanStyle& s) {
    HumanMeshes M; buildHumanMeshes(s, M);
    g.upload(h.torso, M.torso); g.upload(h.helmet, M.helmet); g.upload(h.lod, M.lod);
    for (int i = 0; i < 2; i++) { g.upload(h.armU[i], M.armU[i]); g.upload(h.armF[i], M.armF[i]); g.upload(h.legU[i], M.legU[i]); g.upload(h.legF[i], M.legF[i]); }
    h.ok = true;
}
void releaseHuman(Gfx& g, HumanGfx& h) {
    g.release(h.torso); g.release(h.helmet); g.release(h.lod); for (int i = 0; i < 2; i++) { g.release(h.armU[i]); g.release(h.armF[i]); g.release(h.legU[i]); g.release(h.legF[i]); } h.ok = false;
}
void buildProps(Gfx& g, Gpu& cup, Gpu& bun, Gpu& sS, Gpu& sM, Gpu& sL) {
    { Mesh m; pCyl(m, M4::T({0, -.02f, .03f}), .036f, .028f, .09f, 8, false, 0, 2 * PI, V3(.95f, .95f, .98f)); pCyl(m, M4::T({0, .018f, .03f}), .03f, .03f, .01f, 8, false, 0, 2 * PI, V3(.35f, .2f, .1f)); g.upload(cup, m); }
    { Mesh m; pSph(m, M4::T({0, -.03f, .04f}), {.055f, .04f, .05f}, V3(.85f, .6f, .3f), 6); pSph(m, M4::T({0, -.02f, .04f}), {.05f, .018f, .045f}, V3(.45f, .25f, .1f), 6); g.upload(bun, m); }
    auto sh = [&](Gpu& gp, float r) { Mesh m; pDisc(m, M4::T({0, .05f, 0}) * M4::RX(-PI / 2), r, V3(0, 0, 0), .55f, 0, 20); g.upload(gp, m); };
    sh(sS, .75f); sh(sM, 1.25f); sh(sL, 2.7f);
}

// ---------------------------------------------------------------- pose animasi
Pose poseFor(Anim a, float ph, float t, float steer) {
    Pose p; float s = std::sin(ph), c = std::cos(ph);
    switch (a) {
    case A_IDLE: { float b = std::sin(t * 1.7f); p.ar[0] = .06f + .03f * b; p.ar[1] = .06f - .03f * b; p.el[0] = p.el[1] = .12f; p.sway = .02f * std::sin(t * .9f); p.bob = .004f * b; break; }
    case A_TALK: { p.ar[0] = .06f; p.el[0] = .15f; p.ar[1] = .9f + .35f * std::sin(t * 4.3f); p.el[1] = .9f + .4f * std::sin(t * 3.1f); p.lean = .04f * std::sin(t * 2.2f); break; }
    case A_WALK: {
        p.th[0] = .52f * s; p.th[1] = -.52f * s; p.kn[0] = std::max(0.f, -c) * .8f + .08f; p.kn[1] = std::max(0.f, c) * .8f + .08f;
        p.ar[0] = -.45f * s; p.ar[1] = .45f * s; p.el[0] = .25f + .2f * std::max(0.f, -s); p.el[1] = .25f + .2f * std::max(0.f, s);
        p.bob = std::fabs(s) * .035f - .02f; p.twist = .1f * s; p.lean = .05f; break; }
    case A_RUN: {
        p.th[0] = .95f * s; p.th[1] = -.95f * s; p.kn[0] = std::max(0.f, -c) * 1.5f + .2f; p.kn[1] = std::max(0.f, c) * 1.5f + .2f;
        p.ar[0] = -.9f * s; p.ar[1] = .9f * s; p.el[0] = 1.25f; p.el[1] = 1.25f; p.bob = std::fabs(c) * .07f - .03f; p.twist = .18f * s; p.lean = .28f; break; }
    case A_EAT: {
        float u = .5f + .5f * std::sin(t * 4.2f);                                       // tangan naik-turun ke mulut
        p.ar[0] = .3f + 1.0f * u; p.el[0] = .5f + 1.5f * u; p.ar[1] = .7f; p.el[1] = 1.2f; p.prop = PR_BUN; p.nod = u * .08f; p.lean = .05f + u * .05f; p.bob = -.01f; break; }
    case A_DRINK: {
        float u = .5f + .5f * std::sin(t * 2.4f - 1.2f);
        p.ar[0] = .5f + 1.0f * u; p.el[0] = .8f + 1.1f * u; p.ar[1] = .1f; p.el[1] = .2f; p.prop = PR_CUP; p.lean = -.04f - u * .1f; break; }
    case A_RIDE: {                                                                      // duduk di motor: paha maju, lutut tekuk, tangan ke setang
        p.th[0] = p.th[1] = 1.0f; p.kn[0] = p.kn[1] = 1.2f; p.ar[0] = 1.45f - steer * .1f; p.ar[1] = 1.45f + steer * .1f; p.el[0] = p.el[1] = .6f; p.lean = .8f; p.twist = steer * .1f; p.bob = -.06f; p.helm = true; break; }
    case A_SURRENDER: { p.ar[0] = p.ar[1] = 2.9f + .05f * std::sin(t * 9); p.el[0] = p.el[1] = .25f; p.lean = -.05f; p.sway = .015f * std::sin(t * 7); p.kn[0] = p.kn[1] = .1f; break; }
    case A_KO: { p.ar[0] = .1f; p.ar[1] = -.2f; p.th[0] = .08f; p.th[1] = -.1f; p.kn[0] = .1f; p.kn[1] = .2f; break; }
    }
    return p;
}
void blendPose(Pose& c, const Pose& t, float k) {
    auto L = [&](float& a, float b) { a += (b - a) * k; };
    for (int i = 0; i < 2; i++) { L(c.th[i], t.th[i]); L(c.kn[i], t.kn[i]); L(c.ar[i], t.ar[i]); L(c.el[i], t.el[i]); }
    L(c.lean, t.lean); L(c.twist, t.twist); L(c.bob, t.bob); L(c.nod, t.nod); L(c.sway, t.sway); c.prop = t.prop; c.helm = t.helm;
}

void drawHuman(Gfx& g, const HumanGfx& h, const Gpu& cup, const Gpu& bun, const M4& root, const Pose& p, bool lod) {
    if (!h.ok) return;
    if (lod) { g.draw(h.lod, root); return; }
    M4 body = root * M4::T({0, p.bob, 0});
    M4 up = body * M4::T({0, .95f, 0}) * M4::RX(p.lean + p.nod) * M4::RY(p.twist) * M4::RZ(p.sway) * M4::T({0, -.95f, 0});     // tubuh atas berputar di pinggul
    g.draw(h.torso, up); if (p.helm && h.helmet.ok()) g.draw(h.helmet, up);
    for (int sd = 0; sd < 2; sd++) {
        float sx = sd == 0 ? -1.f : 1.f;
        M4 hip = body * M4::T({sx * .095f, .95f, 0}) * M4::RX(-p.th[sd]); g.draw(h.legU[sd], hip);
        M4 kn = hip * M4::T({0, -.46f, 0}) * M4::RX(p.kn[sd]); g.draw(h.legF[sd], kn);
        M4 sh = up * M4::T({sx * .245f, 1.46f, 0}) * M4::RX(-p.ar[sd]) * M4::RZ(sx * .06f); g.draw(h.armU[sd], sh);
        M4 el = sh * M4::T({0, -.28f, 0}) * M4::RX(-p.el[sd]); g.draw(h.armF[sd], el);
        if (sd == 1 && p.prop == PR_CUP) g.draw(cup, el * M4::T({0, -.27f, 0}));
        if (sd == 1 && p.prop == PR_BUN) g.draw(bun, el * M4::T({0, -.27f, 0}));
    }
}
