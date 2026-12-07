// Suara mesin dan knalpot sintetis (tanpa berkas audio). Karakter suara mengikuti knalpot yang dipasang.
// Game menulis parameter (rpm, gas, volume, knalpot) lewat atomic; thread audio memanggil render().
#pragma once
#include <atomic>
#include <cstdint>

struct VoiceParams { std::atomic<float> rpm{1500}, thr{0}, amp{0}; std::atomic<int> prof{0}, pops{0}; };

struct AmbParams { std::atomic<float> city{0}, wind{0}, rain{0}, birds{0}, crickets{0}, music{0}; std::atomic<int> mood{0}; };

struct Audio {
    static constexpr int RATE = 24000, VOICES = 4;
    VoiceParams v[VOICES]; AmbParams amb; std::atomic<bool> on{true};
    void render(int16_t* out, int frames);          // mono 16-bit
    bool start(); void stop();                       // backend Android (AAudio); di host tidak melakukan apa-apa
    void pop(int voice) { v[voice].pops.fetch_add(1); }
private:
    struct St { float ph[3] = {0, 0, 0}, lp = 0, rpm = 1500, thr = 0, amp = 0, popE = 0, nz = 0; uint32_t rng = 12345; } st[VOICES];
    struct Am { float city = 0, wind = 0, rain = 0, birds = 0, crick = 0, music = 0, brown = 0, wlp = 0, wph = 0, rlp = 0, bph = 0, bf = 0, bamp = 0, bt = 0, cph = 0, cmod = 0, mph[4] = {0, 0, 0, 0}, mlp = 0, penv = 0, pph = 0, pf = 440; double t = 0; int beat = 0; float bcount = 0; uint32_t rng = 777; } am;
    void* stream = nullptr;
};
