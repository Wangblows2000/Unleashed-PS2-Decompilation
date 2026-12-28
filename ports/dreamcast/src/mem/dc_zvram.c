/* dc_zvram: PVR VRAM for the compressed ANON page store. See dc_zvram.h. */
#include "dc_vramrd.h"
#include "dc_zvram.h"
#include "../platform/dc_hwwatch.h"   /* dc_perf_vf */
#include <stdio.h>
#include <string.h>
#ifdef DC_ZV_HOST       /* host test (tests/mem/zvram_rt.c): "VRAM" is plain memory, the 64-bit steps are C */
static inline int irq_disable(void) { return 0; }
static inline void irq_restore(int o) { (void)o; }
void *zv_host_alloc(uint32_t n);   /* the test: below 4 GiB (block store addresses are 32-bit) */
void zv_host_free(void *p);
extern uint32_t zv_host_ms;
#define pvr_mem_malloc(n) zv_host_alloc(n)
#define pvr_mem_free(p) zv_host_free(p)
#define DC_PVRMEM_TOP(n) zv_host_alloc(n)
#define ZV_NOW_MS() zv_host_ms
#define ZV_UPD() 0u
#define ZV_QUIET() (zv_host_ms - zv_rel_ms >= DC_ZV_CALM_MS)
#else
#include <kos.h>
#include "dc_pvrmem.h"      /* zframes from the top of VRAM (DC_PVRMEM_TOP), with the other tenants */
#include "dc_vmem.h"
#define ZV_NOW_MS() ((uint32_t)timer_ms_gettime64())
#define ZV_UPD() dc_vm_updates()
#define ZV_QUIET() dc_vm_quiet(zv_rel_ms, zv_rel_u, DC_ZV_CALM_MS)
#endif

static uint32_t zv_a[DC_ZV_MAX];              /* zframe slot -> VRAM address, 0 = released */
static uint32_t zv_n, zv_have, zv_rel_ms, zv_rel_u;   /* slots, zframes held, last release (ms | 1, update) */
/* grow probes (i30): VRAM is taken back only inside the boot blocks' range [zv_lo, zv_hi) (a block KOS places elsewhere
 * goes straight back: zframes never scatter through texture space), and after a failed probe (KOS refused: it prints
 * "out of PVR memory" each time; or a block outside the range) the next one waits until vram_free is DC_ZV_BLK above
 * its lowest value since (zv_fail) or ZV_FAIL_FLIPS grow calls passed (a heap that defragments at the same total) */
#define ZV_FAIL_FLIPS 64u
static uint32_t zv_lo, zv_hi, zv_fail, zv_fail_n;
static uint32_t zv_dry;                       /* calls until the code slots are asked again (they had none to give) */
/* src/mem/dc_vmem.c: one VRAM zframe out of the store (its blocks moved; IRQs masked inside), 0 = none could go */
extern uint32_t dc_vm_zv_yield(void) __attribute__((weak));
extern uint32_t dc_vm_zv_yield_at(uint32_t a) __attribute__((weak));   /* the same for the zvram zframe at a */
extern uint32_t dc_zr_vused(uint32_t a) __attribute__((weak));        /* src/mem/dc_zram.c: its blocks in use (~0u: none) */
extern uint32_t dc_zr_frames(void) __attribute__((weak));             /* .. its zframes in main RAM */
extern uint32_t dc_zr_vblocks(uint32_t *total) __attribute__((weak));  /* .. its blocks in VRAM, in use and in all */
extern uint32_t dc_cold_l2_give(uint32_t lo, uint32_t hi) __attribute__((weak));   /* src/mem/dc_cold.c: a code slot's block in the range */
extern int dc_zr_vadd(uint32_t a) __attribute__((weak));   /* src/mem/dc_zram.c: a VRAM zframe joins the store (IRQs off) */
#ifndef DC_NOSTATS
static void zv_selftest(uint8_t *v);
#endif

uint32_t dc_zvram_init(uint32_t bytes) {
    uint32_t n = bytes / DC_ZV_FRAME;
    if (zv_n || !n) return zv_n;
    if (n > DC_ZV_MAX) n = DC_ZV_MAX;
    while (zv_n < n) {                                   /* one block each (a release frees single zframes) */
        void *p = DC_PVRMEM_TOP(DC_ZV_FRAME);            /* 32-byte aligned */
        if (!p) break;
        zv_a[zv_n++] = (uint32_t)(uintptr_t)p;
    }
    zv_have = zv_n;
    zv_lo = 0xFFFFFFFFu; zv_hi = 0;
    for (uint32_t k = 0; k < zv_n; k++) {
        if (zv_a[k] < zv_lo) zv_lo = zv_a[k];
        if (zv_a[k] + DC_ZV_FRAME > zv_hi) zv_hi = zv_a[k] + DC_ZV_FRAME;
    }
    if (!zv_n) { printf("zvram: no VRAM for %lu zframes: the compressed store stays in main RAM\n", (unsigned long)n); return 0; }
    printf("zvram: %lu KiB of VRAM from %p: %lu zframes of the compressed ANON store (main RAM zframes only past them; "
           "they yield to textures before L2 code slots)\n", (unsigned long)(zv_n * DC_ZV_FRAME >> 10),
           (void *)(uintptr_t)zv_a[0], (unsigned long)zv_n);
#ifndef DC_NOSTATS
    zv_selftest((uint8_t *)(uintptr_t)zv_a[0]);
#endif
    return zv_n;
}
uint32_t dc_zvram_frames(uint32_t *a) {
    uint32_t n = 0;
    for (uint32_t k = 0; k < zv_n; k++) if (zv_a[k]) a[n++] = zv_a[k];
    return n;
}
uint32_t dc_zvram_release(uint32_t bytes) {
    uint32_t got = 0;
    while (got < bytes && zv_have && dc_vm_zv_yield) {
        uint32_t a = dc_vm_zv_yield(), k = 0;
        if (!a) break;
        while (k < zv_n && zv_a[k] != a) k++;
        if (k < zv_n) zv_a[k] = 0;
        zv_have--;
        pvr_mem_free((void *)(uintptr_t)a);
        got += DC_ZV_FRAME;
        zv_rel_ms = ZV_NOW_MS() | 1u; zv_rel_u = ZV_UPD();
    }
    return got;
}
/* One large VRAM request (a 600 KiB screen capture buffer) that KOS refused with enough VRAM free: the hole has to be
 * contiguous. g105 DR: free 842 KiB -> 1.9 MiB as 25 L2 slots and the raw tier went, still refused, until 10 zvram
 * zframes went. Adjacent zvram zframes (the boot ones are one run) make the hole by themselves: n of them whose blocks
 * coalesce into one free chunk of at least bytes, the run with the fewest blocks in use (to move), the highest of equals.
 * Returns the bytes freed (0: no such run held). */
uint32_t dc_zvram_release_run(uint32_t bytes) {
    if (!dc_vm_zv_yield_at || !dc_zr_vused) return 0;
    uint32_t n = (bytes + (DC_ZV_BLK - DC_ZV_FRAME) + DC_ZV_FRAME - 1u) / DC_ZV_FRAME, s[DC_ZV_MAX], m = 0;
    for (uint32_t k = 0; k < zv_n; k++) if (zv_a[k]) {   /* held addresses, ascending (insertion) */
        uint32_t a = zv_a[k], j = m++;
        while (j && s[j - 1] > a) { s[j] = s[j - 1]; j--; }
        s[j] = a;
    }
    uint32_t best = ~0u, bu = ~0u;
    for (uint32_t i = 0; n && i + n <= m; i++) {
        uint32_t u = 0, k = 0;
        for (; k < n; k++) {
            if (k && s[i + k] - s[i + k - 1] > DC_ZV_BLK) break;   /* a gap: not one chunk once freed */
            uint32_t b = dc_zr_vused(s[i + k]);
            if (b == ~0u) break;
            u += b;
        }
        if (k == n && u <= bu) { bu = u; best = i; }
    }
    if (best == ~0u) return 0;
    uint32_t got = 0;
    for (uint32_t k = 0; k < n; k++) {
        uint32_t a = s[best + k], j = 0;
        if (dc_vm_zv_yield_at(a) != a) break;
        while (j < zv_n && zv_a[j] != a) j++;
        if (j < zv_n) zv_a[j] = 0;
        zv_have--;
        pvr_mem_free((void *)(uintptr_t)a);
        got += DC_ZV_FRAME;
        zv_rel_ms = ZV_NOW_MS() | 1u; zv_rel_u = ZV_UPD();
    }
    printf("zvram: %lu adjacent zframes from %p for a %lu B VRAM request (%lu blocks moved), %lu held\n", (unsigned long)(got / DC_ZV_FRAME),
           (void *)(uintptr_t)s[best], (unsigned long)bytes, (unsigned long)bu, (unsigned long)zv_have);
    return got;
}
/* The store holds pages in main RAM and its VRAM is full: a zframe more in VRAM is a frame more for the game */
static int zv_wanted(void) {
    uint32_t vt = 0;
    if (!dc_cold_l2_give || !dc_zr_frames || !dc_zr_vblocks || !dc_zr_frames()) return 0;
    const uint32_t vu = dc_zr_vblocks(&vt);
    return vt - vu < DC_ZV_FRAME / 2048u;
}
/* Back once per flip: from the free VRAM, else from the code slots. These grow into the boot range while the calm time runs: then every
 * block the heap gave lay outside it, and the store stayed without its 832 KiB until power-off (bench29b: 9 zframes in main RAM in
 * night SNW, the pool short by as many frames). One code slot a call (its page may have to move, 1 ms). */
/* One empty zframe to the code slots (dc_cold_l2_grow: they lack exactly one block), while ZV_IDLE of them are empty: 1 MiB of the store stood
 * unused at a play start (0x18: 720 of 1728 KiB) beside a code cache short of slots, once the title's textures no longer pushed the boot zframes
 * out. Those given away (zv_given) come back, unlike those the textures took, only when fewer than ZV_IDLE - 2 are empty. 1 = one block freed */
#define ZV_IDLE 5u
#define ZV_OWN 4u                             /* never fewer: in play the head slots of pinned code pages are lent to the store, and go back at its end */
static uint32_t zv_given;
static uint32_t zv_idle(void) {                         /* empty zframes' worth of blocks */
    uint32_t vt = 0, vu = dc_zr_vblocks ? dc_zr_vblocks(&vt) : 0;
    return (vt - vu) / (DC_ZV_FRAME / 2048u);
}
/* also while the textures hold others of them: the block just given was the first free one here, so the next flip took it back and the one
 * after gave it again (f4E: yielded 13 -> 21, back 7 -> 14 in 1300 fields), its blocks copied each time: 487 of 547 VRAM writes */
static int zv_rest(void) { return zv_given && zv_idle() >= ZV_IDLE - 2u; }
uint32_t dc_zvram_give(void) {
    uint32_t lo = ~0u, hi = ~0u;                         /* the lowest or the highest, the one with fewer blocks to move: those held stay one run (dc_zvram_release_run), no code slot among them */
    if (zv_have <= ZV_OWN || !dc_vm_zv_yield_at || zv_idle() < ZV_IDLE || (dc_zr_frames && dc_zr_frames())) return 0;
    for (uint32_t k = 0; k < zv_n; k++) if (zv_a[k]) {
        if (lo == ~0u || zv_a[k] < zv_a[lo]) lo = k;
        if (hi == ~0u || zv_a[k] > zv_a[hi]) hi = k;
    }
    if (dc_zr_vused && dc_zr_vused(zv_a[hi]) < dc_zr_vused(zv_a[lo])) lo = hi;
    const uint32_t a = zv_a[lo];
    if (dc_vm_zv_yield_at(a) != a) return 0;             /* its blocks go to the empty ones */
    zv_a[lo] = 0; zv_have--; zv_given++;
    return a;
}
unsigned dc_zvram_trim(void) {
    const uint32_t a = dc_zvram_give();
    if (a) pvr_mem_free((void *)(uintptr_t)a);
    return a != 0;
}
unsigned dc_zvram_grow(uint32_t vram_free) {
    unsigned n = 0;
    int heap = 1;
    if (zv_have == zv_n || !dc_zr_vadd || (zv_rel_ms && !ZV_QUIET())) return 0;
    if (zv_fail) {                                       /* backoff after a failed probe */
        if (vram_free < zv_fail) zv_fail = vram_free ? vram_free : 1u;
        if (vram_free < zv_fail + DC_ZV_BLK && ++zv_fail_n < ZV_FAIL_FLIPS) heap = 0;
        else zv_fail = 0;
    }
    if (zv_dry) zv_dry--;
    for (uint32_t k = 0; k < zv_n && n < DC_ZV_STEP; k++) {
        if (zv_a[k]) continue;
        if (zv_rest()) break;
        void *p = NULL;
        int given = 0;
        if (heap && vram_free >= DC_ZV_KEEP + DC_ZV_BLK) {
            p = DC_PVRMEM_TOP(DC_ZV_FRAME);
            if (p && ((uint32_t)(uintptr_t)p < zv_lo || (uint32_t)(uintptr_t)p + DC_ZV_FRAME > zv_hi)) { pvr_mem_free(p); p = NULL; }
            if (!p) { zv_fail = vram_free; zv_fail_n = 0; heap = 0; }
        }
        if (!p && !n && !zv_dry && zv_wanted()) {
            p = (void *)(uintptr_t)dc_cold_l2_give(zv_lo, zv_hi);
            given = p != NULL;
            if (!p) zv_dry = ZV_FAIL_FLIPS;
        }
        if (!p) break;
        int old = irq_disable();
        int ok = dc_zr_vadd((uint32_t)(uintptr_t)p);
        irq_restore(old);
        if (!ok) { pvr_mem_free(p); break; }
        zv_a[k] = (uint32_t)(uintptr_t)p; zv_have++; n++;
        if (zv_given > zv_n - zv_have) zv_given = zv_n - zv_have;
        if (given) break;
        vram_free -= DC_ZV_BLK;
    }
    return n;
}

/* 32-byte cache-line bursts (dc_vramrd.h), at most 8 (256 B) per interrupt-masked stretch. No 8-byte access to VRAM.
 * Every line written is read back and written again while it differs (wr_check). These are the only copies of game memory
 * (ANON pages, whole or compressed): unlike an L2 page (dc_cold.c: checksum, then the disc) a bad one cannot be fetched
 * again, and one wrong byte in a compressed page garbles the rest of it, textures the game keeps there included. The
 * console had 44 damaged L2 pages in one session. The read-back costs ~0.61 us a line on the console: 0.3 ms for a
 * compressed page of 15 KiB (7-30 ms to compress), 1.25 ms for a raw one. */
#ifdef DC_ZV_HOST
#define VP2(a) ((volatile uint32_t *)(uintptr_t)(a))
#else
#define VP2(a) ((volatile uint32_t *)(((uintptr_t)(a) & 0x1FFFFFFFu) | 0xA0000000u))
#endif
#ifndef DC_NOSTATS
/* test pads, tests/mem: 1 the next line written arrives damaged, 2 the same and no rewrite helps, 3 the next read of a
 * line or more returns a wrong word, 4 it finds its data damaged */
volatile uint32_t dc_zv_poke;
#define ZV_POKE(k) (dc_zv_poke == (k) && (dc_zv_poke = 0, 1))
#else
#define ZV_POKE(k) 0
#endif
static __attribute__((noinline)) int wr_again(uint8_t *d, const uint8_t *s, int stuck) {   /* the line differed */
    dc_perf_vf[DCV_ANON]++;                              /* lines, not attempts */
    for (int t = 0; t < 3; t++) {
        dc_vram_wr_lines(d, s, 1);
        if (stuck) *VP2(d) ^= 0x100u;
        if (dc_vram_eq_lines(d, s, 1)) return 1;
    }
    dc_perf_vf[DCV_ANSTUCK]++;
    return 0;
}
static inline int wr_check(uint8_t *d, const void *src, uint32_t lines) {   /* interrupts masked; 1 = VRAM holds the lines */
    const uint8_t *s = src;
    int ok = 1, stuck = ZV_POKE(2);
    if (stuck || ZV_POKE(1)) *VP2(d) ^= 0x100u;
    for (uint32_t k; (k = dc_vram_eq_lines(d, s, lines)) < lines; stuck = 0) {
        ok &= wr_again(d + 32 * k, s + 32 * k, stuck);
        if (!(lines -= ++k)) break;
        d += 32 * k; s += 32 * k;
    }
    return ok;
}
int dc_zvram_write(void *vdst, const void *src, uint32_t n) {
    uint8_t *d = vdst;
    const uint8_t *s = src;
    int ok = 1;
    while (n) {
        const uint32_t o = (uint32_t)((uintptr_t)d & 31);
        uint32_t k;
        if (!o && n >= 32 && !((uintptr_t)s & 7)) {
            k = n >> 5 < 8 ? n >> 5 : 8;
            int old = irq_disable();
            dc_vram_wr_lines(d, s, k);
            ok &= wr_check(d, s, k);
            irq_restore(old);
            k *= 32;
        } else {                                         /* part of a line (the rest of it kept), or a source off 8 bytes */
            uint64_t ln[4] __attribute__((aligned(32)));
            k = 32 - o < n ? 32 - o : n;
            int old = irq_disable();
            if (k < 32) dc_zvram_read2(ln, d - o, 32);
            memcpy((uint8_t *)ln + o, s, k);
            dc_vram_wr_lines(d - o, ln, 1);
            ok &= wr_check(d - o, ln, 1);
            irq_restore(old);
        }
        d += k; s += k; n -= k;
    }
    return ok;
}
/* VRAM is read in 32-bit words at least (no byte accesses) */
static inline uint32_t vrd32(uintptr_t a) { return *(volatile uint32_t *)a; }
void dc_zvram_read(void *dst, const void *vsrc, uint32_t n) {
    uint8_t *d = dst;
    uintptr_t s = (uintptr_t)vsrc;
    const int flip = n >= 32 && ZV_POKE(3);
    if (n >= 32 && ZV_POKE(4)) *VP2((s + 3) & ~(uintptr_t)3) ^= 0x100u;
    while (n && (s & 3)) { *d++ = (uint8_t)(vrd32(s & ~(uintptr_t)3) >> ((s & 3) * 8)); s++; n--; }
    if (!((uintptr_t)d & 3)) for (; n >= 4 && (s & 31); n -= 4, d += 4, s += 4) *(uint32_t *)d = vrd32(s);   /* up to a line */
    while (!(s & 31) && !((uintptr_t)d & 7) && n >= 32) {
        const uint32_t k = n >> 5 < 8 ? n >> 5 : 8;
        int old = irq_disable();
        if (!((uintptr_t)d & 31)) dc_vram_rd_lines(d, (const void *)s, k);
        else for (uint32_t i = 0; i < k; i++) {          /* off a line boundary: through one line on the stack */
            uint64_t ln[4] __attribute__((aligned(32)));
            dc_vram_rd_lines(ln, (const uint8_t *)s + i * 32u, 1);
            uint64_t *q = (uint64_t *)(d + i * 32u);
            q[0] = ln[0]; q[1] = ln[1]; q[2] = ln[2]; q[3] = ln[3];
        }
        irq_restore(old);
        d += k * 32u; s += k * 32u; n -= k * 32u;
    }
    if (!((uintptr_t)d & 3)) for (; n >= 4; n -= 4, d += 4, s += 4) *(uint32_t *)d = vrd32(s);
    else for (; n >= 4; n -= 4, d += 4, s += 4) { uint32_t w = vrd32(s); d[0] = (uint8_t)w; d[1] = (uint8_t)(w >> 8); d[2] = (uint8_t)(w >> 16); d[3] = (uint8_t)(w >> 24); }
    if (n) { uint32_t w = vrd32(s); for (uint32_t k = 0; k < n; k++) d[k] = (uint8_t)(w >> (8 * k)); }
    if (flip) *(uint8_t *)dst ^= 1u;
}
void dc_zvram_read2(void *dst, const void *vsrc, uint32_t n) {
    uint8_t *d = dst, t[32] __attribute__((aligned(32)));   /* (small: exception stack) */
    const uint8_t *s = vsrc;
    dc_zvram_read(d, s, n);
    for (uint32_t k; n; d += k, s += k, n -= k) {
        k = n < sizeof t ? n : (uint32_t)sizeof t;
        for (int r = 0; r < 4; r++) {
            dc_zvram_read(t, s, k);
            if (!memcmp(t, d, k)) break;
            if (!r) dc_perf_vf[DCV_ANRD]++;
            memcpy(d, t, k);
        }
    }
}
#ifndef DC_NOSTATS
/* At boot, on a zframe nobody uses yet: a word changed through P2 right after the write must be found, counted once and
 * repaired. So the read-back sees the VRAM, not the cache line just written: without this a console photo with no faults
 * would prove nothing. Result: field X of the perf line (dc_hud.c). */
static void zv_selftest(uint8_t *v) {
    uint32_t a[16] __attribute__((aligned(32))), b[16] __attribute__((aligned(32)));
    const uint32_t f0 = dc_perf_vf[DCV_ANON];
    for (uint32_t i = 0; i < 16; i++) a[i] = 0x9E3779B1u * (i + 1);
    dc_zv_poke = 1;
    int ok = dc_zvram_write(v, a, sizeof a);
    ok &= dc_perf_vf[DCV_ANON] == f0 + 1 && !dc_zv_poke;
    dc_zvram_read(b, v, sizeof b);
    ok &= !memcmp(a, b, sizeof a);
    dc_zv_poke = 0; dc_perf_vf[DCV_ANON] = f0;
    dc_perf_vtest = ok ? 1 : 2;
    printf("zvram: read-back self-test %s\n", ok ? "ok" : "FAILED: a damaged line was not seen or not repaired");
}
#endif
