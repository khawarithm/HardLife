#include <algorithm>
#include "audio.h"
#include <cmath>

namespace {
struct Prof { float oct, lp, dist, gain, h2; };
// indeks = knalpot: standar, slip-on, brong, thai pipe, titanium, drag cannon
const Prof PROF[6] = {{1.f, 1300, 2, .30f, .25f}, {1.f, 1900, 3, .36f, .35f}, {1.f, 2800, 7, .46f, .55f}, {1.5f, 4200, 9, .46f, .80f}, {1.25f, 5200, 5, .44f, .60f}, {.75f, 2600, 14, .60f, .50f}};
const float POPCH[6] = {0, 0, .25f, .18f, .08f, .60f};
}

void Audio::render(int16_t* out, int frames) {
    for (int i = 0; i < frames; i++) out[i] = 0;
    if (!on.load()) return;
    static float mixbuf[4096]; int done = 0;
    while (done < frames) {
        int n = std::min(frames - done, 4096); for (int i = 0; i < n; i++) mixbuf[i] = 0;
        for (int k = 0; k < VOICES; k++) {
            St& s = st[k]; VoiceParams& vp = v[k]; float tAmp = vp.amp.load(), tRpm = vp.rpm.load(), tThr = vp.thr.load();
            int pi = vp.prof.load(); if (pi < 0 || pi > 5) pi = 0; const Prof& p = PROF[pi];
            if (tAmp < .001f && s.amp < .001f) continue;
            if (vp.pops.load() > 0 && (s.rng = s.rng * 1664525u + 1013904223u, (s.rng >> 8) / 16777216.f < POPCH[pi])) s.popE = 1;
            if (vp.pops.load() > 0) vp.pops.fetch_sub(1);
            for (int i = 0; i < n; i++) {
                s.rpm += (tRpm - s.rpm) * .0006f; s.thr += (tThr - s.thr) * .0008f; s.amp += (tAmp - s.amp) * .0010f;
                float f = std::max(20.f, s.rpm / 60.f * p.oct) / RATE;
                s.ph[0] += f; s.ph[1] += f * 2.005f; s.ph[2] += f * .5f; for (float& ph : s.ph) ph -= std::floor(ph);
                float saw = 2 * s.ph[0] - 1, sq = s.ph[1] < .5f ? 1.f : -1.f, tri = 4 * std::fabs(s.ph[2] - .5f) - 1;
                float x = .55f * saw + p.h2 * .5f * sq + .45f * tri;
                float fc = p.lp * (.5f + s.rpm / 11000.f * .9f) * (.8f + s.thr * .4f), a = 1 - std::exp(-2 * 3.14159f * fc / RATE);
                s.lp += a * (x - s.lp);
                float y = std::tanh(s.lp * (1 + p.dist * .25f)) * p.gain * (.28f + s.thr * .72f) * s.amp;
                if (s.popE > .001f) { s.rng = s.rng * 1664525u + 1013904223u; float nz = ((s.rng >> 8) / 16777216.f - .5f) * 2; y += (nz - s.nz) * s.popE * .6f; s.nz = nz; s.popE *= .9985f; }
                mixbuf[i] += y;
            }
        }
        {   // ---- backsound: ambience kota (lalu lintas, angin, hujan, burung siang, jangkrik malam) + musik latar procedural ----
            Am& m = am; const float tc = amb.city.load(), tw = amb.wind.load(), tr = amb.rain.load(), tb = amb.birds.load(), tk = amb.crickets.load(), tm = amb.music.load(); const int mood = amb.mood.load();
            static const float CH[2][4][3] = {{{261.6f, 329.6f, 392.f}, {220.f, 261.6f, 329.6f}, {174.6f, 220.f, 261.6f}, {196.f, 246.9f, 293.7f}},     // siang: C Am F G
                                              {{220.f, 261.6f, 329.6f}, {174.6f, 220.f, 261.6f}, {146.8f, 174.6f, 220.f}, {164.8f, 207.7f, 246.9f}}};   // malam / dalam: Am F Dm E
            static const float PENT[6] = {1.f, 1.125f, 1.25f, 1.5f, 1.667f, 2.f}; const float bpm = mood == 1 ? 66.f : mood == 2 ? 84.f : 92.f; const int ci = mood == 0 ? 0 : 1;
            for (int i = 0; i < n; i++) {
                auto rnd = [&]() { m.rng = m.rng * 1664525u + 1013904223u; return ((m.rng >> 8) / 16777216.f - .5f) * 2; };
                m.city += (tc - m.city) * .0002f; m.wind += (tw - m.wind) * .0002f; m.rain += (tr - m.rain) * .0004f; m.birds += (tb - m.birds) * .0003f; m.crick += (tk - m.crick) * .0003f; m.music += (tm - m.music) * .0002f;
                float w = rnd(), y = 0;
                m.brown = (m.brown + w * .02f) * .995f; y += m.brown * 2.2f * m.city;                                                 // dengung lalu lintas jauh
                m.wlp += (w - m.wlp) * .02f; y += m.wlp * (.5f + .5f * std::sin((float)(m.t * .3))) * m.wind * .9f;                    // angin
                m.rlp += (w - m.rlp) * .55f; y += (w - m.rlp) * .55f * m.rain;                                                         // hujan (derau tinggi)
                if (m.bt <= 0 && m.birds > .02f) { if (((m.rng >> 12) & 0x3fff) < 6) { m.bt = .12f + ((m.rng >> 4) & 7) * .02f; m.bf = 2600 + ((m.rng >> 9) & 1023); m.bamp = .5f; } }
                if (m.bt > 0) { m.bt -= 1.f / RATE; m.bf += 18; m.bph += m.bf / RATE; if (m.bph > 1) m.bph -= 1; y += std::sin(m.bph * 6.2832f) * m.bamp * (m.bt > 0 ? std::min(1.f, m.bt * 20) : 0) * m.birds * .6f; }   // kicau
                m.cmod += 33.f / RATE; if (m.cmod > 1) m.cmod -= 1; m.cph += 4300.f / RATE; if (m.cph > 1) m.cph -= 1; y += std::sin(m.cph * 6.2832f) * (m.cmod < .35f ? std::sin(m.cmod / .35f * 3.1416f) : 0.f) * (std::sin((float)(m.t * 1.1)) > -.3f ? 1.f : 0.f) * m.crick * .25f;   // jangkrik
                // musik: pad akor + petikan pentatonik
                float beatLen = 60.f / bpm; m.t += 1.0 / RATE; m.bcount += 1.f / RATE;
                if (m.bcount >= beatLen) { m.bcount -= beatLen; m.beat++; if ((m.beat & 1) == 0 || ((m.rng >> 7) & 3) == 0) { m.pf = CH[ci][(m.beat / 4) % 4][0] * 2 * PENT[(m.rng >> 11) % 6]; m.penv = 1.f; } }
                const float* ch = CH[ci][(m.beat / 4) % 4]; float pad = 0; for (int k = 0; k < 3; k++) { m.mph[k] += ch[k] * .5f / RATE; if (m.mph[k] > 1) m.mph[k] -= 1; pad += 4 * std::fabs(m.mph[k] - .5f) - 1; }
                m.mlp += (pad - m.mlp) * .05f; m.pph += m.pf / RATE; if (m.pph > 1) m.pph -= 1; m.penv *= .99985f;
                y += (m.mlp * .22f + std::sin(m.pph * 6.2832f) * m.penv * .16f) * m.music;
                mixbuf[i] += y * .55f;
            }
        }
        for (int i = 0; i < n; i++) { float y = mixbuf[i] * .8f; y = y > 1 ? 1 : y < -1 ? -1 : y; out[done + i] = (int16_t)(y * 30000); }
        done += n;
    }
}

#ifndef __ANDROID__
bool Audio::start() { return true; }
void Audio::stop() {}
#endif
