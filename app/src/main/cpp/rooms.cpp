// Interior bangunan yang bisa dimasuki: rumah (kasur, kulkas, TV, lemari, celengan, kamar mandi), mall (food court, toko baju, ATM), rumah sakit (loket, rawat inap)
#include "world.h"

namespace {
struct RB {
    Mesh lit, emis; std::vector<Box> bx; std::vector<Poi> poi; float ox = room::OX, oz = room::OZ;
    void B(float x, float y, float z, float sx, float sy, float sz, uint32_t col, int mat = 0, float bev = 0) { setMat(mat); M4 t = M4::T({ox + x, y, oz + z}); if (bev > 0) pBoxB(lit, t, {sx, sy, sz}, hexc(col), bev); else pBox(lit, t, {sx, sy, sz}, hexc(col)); setMat(0); }
    void E(float x, float y, float z, float sx, float sy, float sz, uint32_t col) { pBox(emis, M4::T({ox + x, y, oz + z}), {sx, sy, sz}, hexc(col)); }
    void C(float x0, float x1, float z0, float z1) { bx.push_back({ox + x0, ox + x1, oz + z0, oz + z1}); }
    void solid(float cx, float cz, float sx, float sz, float h, uint32_t col, int mat = 0, float bev = .03f) { B(cx, h / 2, cz, sx, h, sz, col, mat, bev); C(cx - sx / 2, cx + sx / 2, cz - sz / 2, cz + sz / 2); }
    void wall(float x0, float x1, float z0, float z1, float h, uint32_t col, int mat = MT_PLASTER) { B((x0 + x1) / 2, h / 2, (z0 + z1) / 2, x1 - x0, h, z1 - z0, col, mat); C(x0, x1, z0, z1); }
    void P(int t, float x, float z) { poi.push_back({t, ox + x, oz + z}); }
    void cyl(float x, float y, float z, float rt, float rb, float h, uint32_t col, int seg = 10, int mat = 0) { setMat(mat); pCyl(lit, M4::T({ox + x, y, oz + z}), rt, rb, h, seg, false, 0, 2 * PI, hexc(col)); setMat(0); }
    void sph(float x, float y, float z, float r, uint32_t col, int mat = 0) { setMat(mat); pSph(lit, M4::T({ox + x, y, oz + z}), {r, r, r}, hexc(col), 8); setMat(0); }
    void sign(float x, float y, float z, float w, float h, uint32_t col, const std::string& t, float yaw, uint32_t tc = 0xffe9a8) {
        B(x, y, z, std::fabs(std::cos(yaw)) > .5f ? w : .2f, h, std::fabs(std::cos(yaw)) > .5f ? .2f : w, col, 0, .04f); V3 n(std::sin(yaw), 0, std::cos(yaw));
        text3(lit, V3(ox + x + n.x * .11f, y, oz + z + n.z * .11f), yaw, w * .9f, h * .62f, t, hexc(tc)); text3(emis, V3(ox + x + n.x * .125f, y, oz + z + n.z * .125f), yaw, w * .9f, h * .62f, t, hexc(tc));
    }
    // ruang persegi dengan pintu di dinding selatan (z = 0) pada x = dx
    void shell(float W, float D, float dx, float H, uint32_t wallc, uint32_t floorc, int floorMat) {
        B(W / 2, -.05f, D / 2, W + .6f, .1f, D + .6f, floorc, floorMat);
        wall(-.3f, 0, 0, D, H, wallc); wall(W, W + .3f, 0, D, H, wallc); wall(-.3f, W + .3f, D, D + .3f, H, wallc);
        wall(-.3f, dx - 1.1f, -.3f, 0, H, wallc); wall(dx + 1.1f, W + .3f, -.3f, 0, H, wallc); B(dx, H - .5f, -.15f, 2.2f, 1.0f, .3f, wallc, MT_PLASTER);
        B(dx, 1.4f, -.18f, 2.2f, 2.8f, .08f, 0xdfeeff, 0); E(dx, 1.4f, -.3f, 2.0f, 2.7f, .04f, 0xdff0ff);        // celah pintu terang (cahaya luar)
        B(dx, .02f, 1.0f, 1.6f, .04f, .9f, 0x7a2a2a, MT_PLASTER);                                               // keset
        for (float x = 1.5f; x < W - 1; x += 3.2f) { B(x, H - .12f, D - .1f, 1.4f, .08f, .08f, 0xfff4d0); E(x, H - .2f, D - .3f, 1.2f, .05f, .3f, 0xfff4d0); }
    }
};

void buildHome(RB& r) {
    const float W = 14, D = 10; r.shell(W, D, 7, 3.2f, 0xe9e2cf, 0x9a6b3f, MT_WOOD); r.P(P_EXIT, 7, 1.0f);
    // kamar tidur
    r.wall(5, 5.2f, 5.0f, 6.3f, 3.2f, 0xe9e2cf); r.wall(5, 5.2f, 8.7f, D, 3.2f, 0xe9e2cf);
    r.B(2.2f, .25f, 8.3f, 1.6f, .5f, 2.2f, 0x6b4a2b, MT_WOOD, .04f); r.B(2.2f, .58f, 8.25f, 1.5f, .18f, 2.05f, 0xf2f3f7, 0, .06f); r.B(2.2f, .72f, 9.1f, 1.0f, .14f, .4f, 0xffffff, 0, .05f); r.B(2.2f, .66f, 7.6f, 1.55f, .1f, 1.1f, 0x3b6fbf, 0, .04f); r.C(1.4f, 3.0f, 7.2f, 9.4f);
    r.solid(.6f, 5.6f, 1.0f, .5f, .5f, 0x6b4a2b, MT_WOOD); r.sph(.6f, .72f, 5.6f, .12f, 0xfff0b0); r.E(.6f, .72f, 5.6f, .2f, .2f, .2f, 0xffe9a8);
    r.solid(1.4f, 9.6f, 2.0f, .8f, 2.3f, 0x8a5a2b, MT_WOOD); r.B(1.4f, 1.1f, 9.19f, .06f, 2.0f, .02f, 0x4a2b12);
    r.P(P_BED, 3.9f, 7.8f); r.P(P_WARDROBE, 0.8f, 8.2f);
    // kamar mandi
    r.wall(10.5f, 10.7f, 6.5f, 7.0f, 3.2f, 0xdfe9ee); r.wall(10.5f, 10.7f, 8.3f, D, 3.2f, 0xdfe9ee); r.wall(10.5f, W, 6.4f, 6.6f, 3.2f, 0xdfe9ee);
    r.B(12.3f, .01f, 8.2f, 3.4f, .03f, 3.2f, 0xbfd8e4, MT_PAVE); r.solid(13.2f, 9.2f, 1.2f, 1.2f, .12f, 0xe8f4fb, MT_PAVE); r.B(13.2f, 1.1f, 9.2f, 1.2f, 2.2f, 1.2f, 0xcfe8f5, 0); r.cyl(11.2f, .3f, 9.3f, .22f, .2f, .6f, 0xffffff, 10); r.solid(11.2f, 8.6f, .6f, .4f, .8f, 0xf4f4f4, MT_PAVE);
    r.P(P_SHOWER, 11.8f, 7.8f);
    // dapur + makan
    r.solid(13.5f, 1.2f, .9f, .9f, 2.0f, 0xf2f4f6, MT_METAL, .05f); r.B(13.04f, 1.6f, 1.2f, .03f, .06f, .5f, 0x888888); r.solid(13.5f, 3.4f, .9f, 2.8f, .9f, 0xe9e2cf, MT_WOOD); r.B(13.5f, .92f, 3.4f, .9f, .05f, 2.8f, 0x55585e, MT_PAVE); r.E(13.5f, .96f, 3.0f, .4f, .02f, .4f, 0xff6a3a);
    r.P(P_FRIDGE, 12.3f, 1.8f);
    r.solid(10.4f, 3.6f, 1.8f, 1.0f, .78f, 0x8a5a2b, MT_WOOD); for (int i = 0; i < 4; i++) { float cx = 9.6f + (i % 2) * 1.6f, cz = 2.7f + (i / 2) * 1.8f; r.B(cx, .25f, cz, .45f, .5f, .45f, 0x6b4a2b, MT_WOOD); }
    // ruang tamu
    r.solid(4.2f, 2.8f, 1.0f, 2.6f, .85f, 0x8e5a3a, 0, .12f); r.B(3.8f, .6f, 2.8f, .3f, .7f, 2.6f, 0x8e5a3a, 0, .1f); r.B(2.4f, .01f, 2.8f, 2.4f, .03f, 2.8f, 0x3b5a7a, MT_PLASTER); r.solid(2.6f, 2.8f, .8f, 1.2f, .4f, 0x6b4a2b, MT_WOOD);
    r.solid(.45f, 2.8f, .5f, 2.4f, .5f, 0x2b2f36, MT_WOOD); r.B(.22f, 1.1f, 2.8f, .1f, 1.0f, 1.8f, 0x0b0c10, 0, .02f); r.E(.26f, 1.1f, 2.8f, .04f, .9f, 1.6f, 0x6fb1ff); r.P(P_TV, 1.7f, 2.8f);
    // celengan di rak
    r.solid(7.6f, 9.6f, 2.0f, .6f, .9f, 0x8a5a2b, MT_WOOD); r.sph(7.6f, 1.08f, 9.6f, .22f, 0xff9ab0); r.sph(7.85f, 1.12f, 9.6f, .09f, 0xff7a96); r.P(P_SAVE, 7.6f, 8.7f);
    for (float x : {3.0f, 9.0f}) { r.B(x, 1.9f, D - .05f, 2.0f, 1.2f, .05f, 0x9fd0ff, 0); r.E(x, 1.9f, D - .1f, 1.8f, 1.0f, .03f, 0xbfe0ff); }
    r.sign(7, 2.7f, D - .12f, 4, .5f, 0x3a2a14, "RUMAH SENDIRI", PI, 0xffe9a8);
}

void buildMall(RB& r) {
    const float W = 36, D = 26; r.shell(W, D, 18, 5.0f, 0xeceef2, 0xd9dadf, MT_PAVE); r.P(P_EXIT, 18, 1.0f);
    r.cyl(18, .25f, 13, 3.2f, 3.4f, .5f, 0xb9bec6, 20, MT_PAVE); r.cyl(18, .52f, 13, 2.9f, 2.9f, .1f, 0x1e88e5, 20, MT_WATER); r.cyl(18, 1.2f, 13, .25f, .3f, 1.4f, 0xd8dce2, 8); r.C(14.7f, 21.3f, 9.7f, 16.3f);
    // toko-toko di dinding utara
    const char* nm[5] = {"MINIMARKET", "TOKO BAJU", "ELEKTRONIK", "ATM CENTER", "BUKU & KADO"}; const uint32_t sc[5] = {0x2e8b57, 0xd62828, 0x2c6fbb, 0xe0a800, 0x8e44ad};
    for (int i = 0; i < 5; i++) { float x = 3.6f + i * 7.2f; r.B(x, 1.6f, D - .3f, 6.4f, 3.2f, .3f, 0x1b2c38, 0, .04f); r.B(x, 3.5f, D - .9f, 6.6f, .5f, 1.4f, sc[i], MT_PLASTER); r.sign(x, 4.2f, D - .75f, 5.8f, .8f, 0x14202b, nm[i], PI, 0xffffff); r.E(x, 1.6f, D - .5f, 5.6f, 2.6f, .04f, 0xfff0d0); }
    r.solid(11.0f, 21.4f, 3.0f, .8f, 1.0f, 0x8a5a2b, MT_WOOD); r.P(P_CLOTH, 11.0f, 19.8f);      // toko baju
    r.solid(25.4f, 21.6f, 1.2f, .8f, 1.5f, 0x2b2f36, MT_METAL); r.E(25.4f, 1.3f, 21.15f, .8f, .5f, .04f, 0x6dff9a); r.P(P_ATM, 25.4f, 20.0f);        // ATM
    // food court (barat)
    r.solid(5.0f, 15.5f, 6.0f, 1.2f, 1.0f, 0xe0a800, MT_PLASTER); r.B(5.0f, 3.0f, 15.5f, 6.2f, .4f, 1.5f, 0xd62828, MT_PLASTER); r.sign(5.0f, 3.9f, 15.0f, 5.5f, .8f, 0x14202b, "FOOD COURT", PI, 0xffd24d); r.P(P_FOODCT, 5.0f, 13.6f);
    for (int i = 0; i < 4; i++) { float cx = 3.0f + (i % 2) * 5, cz = 7.5f + (i / 2) * 3.5f; r.solid(cx, cz, 1.2f, 1.2f, .75f, 0xf2f2f2, MT_PAVE); for (int k = 0; k < 4; k++) r.B(cx + (k % 2 ? .9f : -.9f), .25f, cz + (k < 2 ? .9f : -.9f), .4f, .5f, .4f, 0xd62828, 0, .04f); }
    for (float x : {28.5f, 31.5f}) { r.B(x, .2f, 8.0f, 1.6f, .4f, .5f, 0x8a5a2b, MT_WOOD); r.P(P_BENCH, x, 7.4f); }
    for (float x : {2.0f, 34.0f}) for (float z : {3.0f, 22.0f}) { r.cyl(x, .35f, z, .4f, .3f, .7f, 0x8a5a2b, 8); r.sph(x, 1.2f, z, .7f, 0x3f7d3a, MT_GRASS); }
    r.solid(31.5f, 14.0f, 5.0f, 2.4f, 1.2f, 0x6c7a89, MT_METAL); for (int i = 0; i < 8; i++) r.B(29.5f + i * .55f, 1.3f + i * .0f, 14.0f, .45f, .08f, 2.0f, 0xd0d4da, MT_METAL);     // eskalator (dekorasi)
}

void buildHosp(RB& r) {
    const float W = 24, D = 16; r.shell(W, D, 12, 4.0f, 0xf2f4f6, 0xdfe6ea, MT_PAVE); r.P(P_EXIT, 12, 1.0f);
    r.B(W / 2, .01f, 1.2f, W - 2, .03f, .1f, 0x2e8b57); r.B(W / 2, 3.0f, D - .05f, 8, 1.2f, .08f, 0xd62828); r.B(W / 2, 3.0f, D - .12f, 1.2f, .08f, .3f, 0xffffff); r.B(W / 2, 3.0f, D - .12f, .3f, .08f, 1.2f, 0xffffff);
    r.solid(5.0f, 12.8f, 6.0f, 1.2f, 1.1f, 0xcfd6dc, MT_PAVE); r.B(5.0f, 3.0f, 14.4f, 6.2f, .5f, .3f, 0x2c6fbb, MT_PLASTER); r.sign(5.0f, 3.0f, 14.2f, 5.6f, .8f, 0x2c6fbb, "LOKET BPJS", PI, 0xffffff); r.P(P_PAYDESK, 5.0f, 11.0f);
    r.sign(19.0f, 3.2f, 14.6f, 6, .8f, 0x2e8b57, "RAWAT INAP", PI, 0xffffff);
    for (int i = 0; i < 2; i++) { float z = 10.5f + i * 3.0f - 3.0f * i; (void)z; }
    for (int i = 0; i < 2; i++) { float x = 17.0f + i * 4.0f; r.solid(x, 12.6f, 1.2f, 2.2f, .55f, 0xf2f2f2, MT_METAL); r.B(x, .6f, 12.0f, 1.1f, .1f, .8f, 0x3b6fbf, 0, .04f); r.B(x, 2.0f, 11.3f, 1.4f, 2.2f, .05f, 0xbfe3ff, 0); }
    r.P(P_HBED, 19.0f, 10.2f);
    for (int i = 0; i < 4; i++) { float x = 4.0f + i * 1.3f; r.solid(x, 5.0f, 1.0f, .8f, .5f, 0x2c6fbb, 0, .05f); }
    r.solid(12.0f, 8.0f, 1.0f, 1.0f, .9f, 0xe8e8e8, MT_PAVE); r.cyl(12.0f, 1.2f, 8.0f, .3f, .4f, .8f, 0x3f7d3a, 8, MT_GRASS);
    r.E(1.0f, 2.2f, 8.0f, .04f, 1.6f, 4.0f, 0xbfe0ff);
}
}

void World::enterRoom(int type) {
    leaveRoom(); RB r; roomType = type;
    if (type == ROOM_HOME) buildHome(r); else if (type == ROOM_MALL) buildMall(r); else buildHosp(r);
    gfx->upload(roomLit, r.lit); gfx->upload(roomEmis, r.emis); roomBx = r.bx; roomPoi = r.poi; roomOn = true;
    float dx = type == ROOM_HOME ? 7.f : type == ROOM_MALL ? 18.f : 12.f; roomSpawn = V3(room::OX + dx, 0, room::OZ + 2.2f);
}
void World::leaveRoom() { if (!roomOn) return; gfx->release(roomLit); gfx->release(roomEmis); roomBx.clear(); roomPoi.clear(); roomOn = false; }
