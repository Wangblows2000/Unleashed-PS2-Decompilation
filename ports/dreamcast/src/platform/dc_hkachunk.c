/* hkaChunkCache sizing statistics (nonrender plan b94 #11 step 1; docs: build-plan/nonrender_plan_b94.md P1).
 *
 * hkaWaveletSkeletalAnimation::sampleTracks (0x540010) decodes a wavelet block every call because the game passes
 * no hkaChunkCache (a3 = 0): func_0053FD00 (anim, frame, buf, tracks) unpacks block frame / anim[0x24] of the data at
 * anim[0x54] into buf (tracks * blockSize floats). The planned native cache would return a block decoded on an
 * earlier frame, keyed as Havok's own 0x53FE40 keys it (anim[0x54] + block index, size tracks * blockSize * 4).
 * Before building it, this wrap measures what such a cache would see: each decode is fed, as (anim, key, size), to
 * four simulated LRU caches of 32 / 64 / 128 / 256 KiB (keys and sizes only, no data), and every 2 s with decodes
 * one line is printed:
 *   hkachunk: <decodes>/s <KiB decoded>/s anims <distinct> chunk max <B> avg <B> | hit% 32K a 64K b 128K c 256K d
 *             | refused (chunk > cap) ...
 * The decode itself is unchanged (the wrap calls the translated original with the same 16 argument registers and
 * returns its v0). */
#include <stdint.h>
#include <stdio.h>
#include <arch/timer.h>

#define S32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define HKS_CAPS 4
#define HKS_MAX 512
typedef struct { uint32_t anim, key, size, tick; } hks_e;
static const uint32_t hks_cap[HKS_CAPS] = { 32u << 10, 64u << 10, 128u << 10, 256u << 10 };
static hks_e hks_tab[HKS_CAPS][HKS_MAX];
static uint32_t hks_n[HKS_CAPS], hks_used[HKS_CAPS], hks_hit[HKS_CAPS], hks_ref[HKS_CAPS];
static uint32_t hks_calls, hks_bytes, hks_max, hks_tick, hks_anims[64], hks_nanim;
static uint64_t hks_t0;

static void hks_access(int c, uint32_t anim, uint32_t key, uint32_t size) {
    hks_e *t = hks_tab[c];
    for (uint32_t i = 0; i < hks_n[c]; i++)
        if (t[i].key == key && t[i].anim == anim && t[i].size == size) { t[i].tick = hks_tick; hks_hit[c]++; return; }
    if (size > hks_cap[c]) { hks_ref[c]++; return; }
    while (hks_used[c] + size > hks_cap[c] || hks_n[c] == HKS_MAX) {   /* evict least recently used */
        uint32_t lo = 0;
        for (uint32_t i = 1; i < hks_n[c]; i++) if (t[i].tick < t[lo].tick) lo = i;
        hks_used[c] -= t[lo].size;
        t[lo] = t[--hks_n[c]];
    }
    t[hks_n[c]++] = (hks_e){ anim, key, size, hks_tick };
    hks_used[c] += size;
}

static void hks_report(void) {
    const uint64_t now = timer_ms_gettime64();
    if (!hks_t0) { hks_t0 = now; return; }
    const uint64_t dt = now - hks_t0;
    if (dt < 2000) return;
    if (hks_calls) {
        unsigned p[HKS_CAPS];
        for (int c = 0; c < HKS_CAPS; c++) p[c] = (unsigned)(100ull * hks_hit[c] / hks_calls);
        printf("hkachunk: %u decodes/s %u KiB/s anims %u chunk max %u avg %u | hit%% 32K %u 64K %u 128K %u 256K %u | refused %u %u %u %u\n",
               (unsigned)(hks_calls * 1000ull / dt), (unsigned)(hks_bytes * 1000ull / dt / 1024), (unsigned)hks_nanim,
               (unsigned)hks_max, (unsigned)(hks_bytes / hks_calls), p[0], p[1], p[2], p[3], (unsigned)hks_ref[0], (unsigned)hks_ref[1],
               (unsigned)hks_ref[2], (unsigned)hks_ref[3]);
    }
    hks_t0 = now;
    hks_calls = hks_bytes = hks_max = hks_nanim = 0;
    for (int c = 0; c < HKS_CAPS; c++) hks_hit[c] = hks_ref[c] = 0;   /* the simulated contents carry over */
}

uint32_t __real_func_0053FD00(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                              float, float, float, float, float, float, float, float);
uint32_t __wrap_func_0053FD00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,
                              uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18,
                              float f19) {
    const uint32_t bs = S32(a0 + 0x24);
    if (bs) {
        const uint32_t key = S32(a0 + 0x54) + a1 / bs, size = a3 * bs * 4;
        hks_tick++; hks_calls++; hks_bytes += size;
        if (size > hks_max) hks_max = size;
        uint32_t i = 0;
        while (i < hks_nanim && hks_anims[i] != a0) i++;
        if (i == hks_nanim && hks_nanim < 64) hks_anims[hks_nanim++] = a0;
        for (int c = 0; c < HKS_CAPS; c++) hks_access(c, a0, key, size);
    }
    if ((hks_calls & 63) == 1 || !hks_t0) hks_report();
    return __real_func_0053FD00(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
