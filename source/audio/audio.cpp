#include "audio.hpp"

#ifdef __3DS__
#include <3ds.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace acil3ds {
namespace audio {

namespace {

constexpr int   kRate      = 22050;
constexpr int   kTickLen   = 220;    // 10 ms
constexpr int   kConfLen   = 1100;   // 50 ms
constexpr int   kErrLen    = 2400;   // 110 ms
constexpr int   kAlertLen  = 2200;   // 100 ms soft clinical alert beep
constexpr int   kLungLen   = 35280;  // 1.60 s full breath cycle (0.65s insp + 0.95s exp)
constexpr float kTwoPi     = 6.28318530f;

enum Slot : int {
    kSlotTick  = 0,
    kSlotConf  = 1,
    kSlotErr   = 2,
    kSlotAlert = 3,
    kSlotL0    = 4, // Normal vesicular
    kSlotL1    = 5, // Fine late-inspiratory crackles (Velcro / KKY)
    kSlotL2    = 6, // Coarse crackles + low rhonchi
    kSlotL3    = 7, // Expiratory polyphonic wheezing (Asthma/COPD)
    kSlotL4    = 8, // High-pitched inspiratory stridor
    kSlotL5    = 9, // Diminished / almost silent (Pneumothorax)
    kSlotCnt   = 10
};

bool        g_ready  = false;
bool        g_failed = false;
int16_t*    g_pcm[kSlotCnt]{};
ndspWaveBuf g_wbuf[kSlotCnt]{};

int16_t clamp_pcm(float s) {
    int v = static_cast<int>(s * 32767.0f);
    if (v >  32767) v =  32767;
    if (v < -32767) v = -32767;
    return static_cast<int16_t>(v);
}

float hash_noise(uint32_t n) {
    n = (n << 13) ^ n;
    uint32_t m = (n * (n * n * 15731u + 789221u) + 1376312589u) & 0x7fffffffu;
    return 1.0f - static_cast<float>(m) / 1073741824.0f;
}

void build_lung_slot(int16_t* dst, int len, int kind) {
    float lp1 = 0.0f, lp2 = 0.0f;
    for (int i = 0; i < len; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float wn = hash_noise(static_cast<uint32_t>(i * 23 + kind * 1301));
        lp1 = lp1 * 0.84f + wn * 0.16f;
        lp2 = lp2 * 0.94f + lp1 * 0.06f;
        float breath_band = lp1 - lp2 * 0.40f;

        // Vesicular envelope: stronger on inspiration (0.04..0.68s), softer/shorter on expiration (0.72..1.30s)
        float insp_env = 0.0f, exp_env = 0.0f;
        if (sec >= 0.04f && sec < 0.68f) {
            float u = (sec - 0.04f) / 0.64f;
            insp_env = std::sin(3.14159265f * u);
        } else if (sec >= 0.72f && sec < 1.48f) {
            float u = (sec - 0.72f) / 0.76f;
            exp_env = std::sin(3.14159265f * u) * (kind == 3 ? 0.90f : 0.42f);
        }

        float base_gain = (kind == 5) ? 0.07f : 0.45f; // Silent/diminished in Pnx!
        float s = breath_band * (insp_env + exp_env) * base_gain;

        // 1: Fine late-inspiratory crackles (short crisp pops during 0.35..0.66s)
        if (kind == 1 && sec >= 0.34f && sec < 0.66f) {
            static constexpr float kPops[9] = {0.36f, 0.40f, 0.43f, 0.47f, 0.51f, 0.54f, 0.58f, 0.61f, 0.64f};
            for (float tp : kPops) {
                float dt = sec - tp;
                if (dt >= 0.0f && dt < 0.008f) {
                    s += std::sin(kTwoPi * 1350.0f * dt) * std::exp(-450.0f * dt) * 0.42f;
                }
            }
        }
        // 2: Coarse crackles + low snoring rhonchi
        if (kind == 2 && (insp_env > 0.15f || exp_env > 0.15f)) {
            float ph = kTwoPi * (145.0f + 22.0f * std::sin(kTwoPi * 6.0f * sec)) * sec;
            s += std::sin(ph) * (insp_env * 0.25f + exp_env * 0.30f);
            static constexpr float kCPops[6] = {0.14f, 0.26f, 0.42f, 0.56f, 0.86f, 1.05f};
            for (float tp : kCPops) {
                float dt = sec - tp;
                if (dt >= 0.0f && dt < 0.015f) {
                    s += std::sin(kTwoPi * 520.0f * dt) * std::exp(-210.0f * dt) * 0.35f;
                }
            }
        }
        // 3: Expiratory musical polyphonic wheezing (480 Hz + 640 Hz whistling on prolonged expiration)
        if (kind == 3 && exp_env > 0.05f) {
            float w = std::sin(kTwoPi * 485.0f * sec) * 0.26f + std::sin(kTwoPi * 660.0f * sec) * 0.18f;
            s += w * exp_env;
        }
        // 4: High-pitched harsh inspiratory stridor (820 Hz monophonic on inspiration!)
        if (kind == 4 && insp_env > 0.05f) {
            float st = std::sin(kTwoPi * 820.0f * sec) * 0.30f + std::sin(kTwoPi * 1640.0f * sec) * 0.10f;
            s += st * insp_env;
        }

        dst[i] = clamp_pcm(s * 0.85f);
    }
}

bool ensure_init() {
    if (g_ready)  return true;
    if (g_failed) return false;
    if (R_FAILED(ndspInit())) { g_failed = true; return false; }

    const int lens[kSlotCnt] = {
        kTickLen, kConfLen, kErrLen, kAlertLen,
        kLungLen, kLungLen, kLungLen, kLungLen, kLungLen, kLungLen
    };
    for (int s = 0; s < kSlotCnt; ++s) {
        g_pcm[s] = static_cast<int16_t*>(linearAlloc(static_cast<size_t>(lens[s]) * sizeof(int16_t)));
        if (!g_pcm[s]) {
            for (int k = 0; k < s; ++k) { linearFree(g_pcm[k]); g_pcm[k] = nullptr; }
            ndspExit();
            g_failed = true;
            return false;
        }
    }

    for (int i = 0; i < kTickLen; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(kTickLen);
        float env = std::exp(-7.5f * t) * 0.5f * (1.0f - std::cos(kTwoPi * t));
        float ph  = kTwoPi * (500.0f - 160.0f * t) * (static_cast<float>(i) / static_cast<float>(kRate));
        g_pcm[kSlotTick][i] = clamp_pcm(std::sin(ph) * env * 0.16f);
    }
    for (int i = 0; i < kConfLen; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float t   = static_cast<float>(i) / static_cast<float>(kConfLen);
        float f   = (t < 0.45f) ? 660.0f : 990.0f;
        float env = (t < 0.45f) ? std::exp(-7.0f * t) : std::exp(-6.5f * (t - 0.45f));
        g_pcm[kSlotConf][i] = clamp_pcm(std::sin(kTwoPi * f * sec) * env * 0.22f);
    }
    for (int i = 0; i < kErrLen; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float t   = static_cast<float>(i) / static_cast<float>(kErrLen);
        float env = std::exp(-4.5f * t) * std::sin(3.14159265f * t);
        g_pcm[kSlotErr][i] = clamp_pcm((std::sin(kTwoPi * 240.0f * sec) * 0.18f + std::sin(kTwoPi * 185.0f * sec) * 0.10f) * env);
    }
    for (int i = 0; i < kAlertLen; ++i) {
        float sec = static_cast<float>(i) / static_cast<float>(kRate);
        float t   = static_cast<float>(i) / static_cast<float>(kAlertLen);
        float env = std::sin(3.14159265f * t);
        g_pcm[kSlotAlert][i] = clamp_pcm(std::sin(kTwoPi * 920.0f * sec) * env * 0.16f);
    }

    for (int l = 0; l < 6; ++l) build_lung_slot(g_pcm[kSlotL0 + l], kLungLen, l);

    for (int s = 0; s < kSlotCnt; ++s) {
        DSP_FlushDataCache(g_pcm[s], static_cast<u32>(lens[s] * sizeof(int16_t)));
        std::memset(&g_wbuf[s], 0, sizeof(g_wbuf[s]));
        g_wbuf[s].data_vaddr = g_pcm[s];
        g_wbuf[s].nsamples   = static_cast<u32>(lens[s]);
    }

    ndspSetOutputMode(NDSP_OUTPUT_STEREO);
    for (int ch = 0; ch < 3; ++ch) {
        ndspChnReset(ch);
        ndspChnSetInterp(ch, NDSP_INTERP_LINEAR);
        ndspChnSetRate(ch, static_cast<float>(kRate));
        ndspChnSetFormat(ch, NDSP_FORMAT_MONO_PCM16);
        float mix[12] = {0.45f, 0.45f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        ndspChnSetMix(ch, mix);
    }

    g_ready = true;
    return true;
}

void trigger(int ch, int slot, bool enabled, float gain = 0.45f) {
    if (!enabled) return;
    if (!ensure_init() || !g_pcm[slot]) return;
    float g = std::clamp(gain, 0.08f, 0.92f);
    float mix[12] = {g, g, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    ndspChnSetMix(ch, mix);
    ndspChnWaveBufClear(ch);
    g_wbuf[slot].status = NDSP_WBUF_FREE;
    ndspChnWaveBufAdd(ch, &g_wbuf[slot]);
}

} // namespace

void init() {}

void exit() {
    if (!g_ready) return;
    for (int ch = 0; ch < 3; ++ch) ndspChnWaveBufClear(ch);
    for (int s = 0; s < kSlotCnt; ++s) {
        if (g_pcm[s]) { linearFree(g_pcm[s]); g_pcm[s] = nullptr; }
    }
    ndspExit();
    g_ready = false;
}

void play_tick(bool enabled)    { trigger(0, kSlotTick,  enabled, 0.42f); }
void play_confirm(bool enabled) { trigger(0, kSlotConf,  enabled, 0.46f); }
void play_error(bool enabled)   { trigger(0, kSlotErr,   enabled, 0.46f); }
void play_alert(bool enabled)   { trigger(1, kSlotAlert, enabled, 0.42f); }

void play_lung_cycle(bool enabled, int lung_kind, float proximity_01) {
    int k = std::clamp(lung_kind, 0, 5);
    float vol = 0.22f + 0.68f * std::clamp(proximity_01, 0.0f, 1.0f);
    trigger(2, kSlotL0 + k, enabled, vol);
}

} // namespace audio
} // namespace acil3ds
#else
namespace acil3ds {
namespace audio {
void init() {}
void exit() {}
void play_tick(bool) {}
void play_confirm(bool) {}
void play_error(bool) {}
void play_alert(bool) {}
void play_lung_cycle(bool, int, float) {}
} // namespace audio
} // namespace acil3ds
#endif
