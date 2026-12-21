/* dc_zvram: PVR VRAM for the compressed ANON page store. See dc_zvram.h. */
#include "dc_zvram.h"
#include <stdio.h>
#ifdef DC_ZV_HOST       /* host test (tests/mem/zvram_rt.c): "VRAM" is plain memory, the 64-bit steps are C */
#include <stdlib.h>
#include <string.h>
static inline int irq_disable(void) { return 0; }
static inline void irq_restore(int o) { (void)o; }
void *zv_host_alloc(uint32_t n);   /* the test: below 4 GiB (block store addresses are 32-bit) */
void zv_host_free(void *p);
extern uint32_t zv_host_ms;
#define pvr_mem_malloc(n) zv_host_alloc(n)
#define pvr_mem_free(p) zv_host_free(p)
#define DC_PVRMEM_TOP(n) zv_host_alloc(n)
#define ZV_NOW_MS() zv_host_ms
#else
#include <kos.h>
#include "dc_pvrmem.h"      /* zframes from the top of VRAM (DC_PVRMEM_TOP), with the other tenants */
#define ZV_NOW_MS() ((uint32_t)timer_ms_gettime64())
#endif

static uint32_t zv_a[DC_ZV_MAX];              /* zframe slot -> VRAM address, 0 = released */
static uint32_t zv_n, zv_have, zv_rel_ms;     /* slots, zframes held, last release (ms | 1) */
/* grow probes (i30): VRAM is taken back only inside the boot blocks' range [zv_lo, zv_hi) (a block KOS places elsewhere
 * goes straight back: zframes never scatter through texture space), and after a failed probe (KOS refused: it prints
 * "out of PVR memory" each time; or a block outside the range) the next one waits until vram_free is DC_ZV_BLK above
 * its lowest value since (zv_fail) or ZV_FAIL_FLIPS grow calls passed (a heap that defragments at the same total) */
#define ZV_FAIL_FLIPS 64u
static uint32_t zv_lo, zv_hi, zv_fail, zv_fail_n;
/* src/mem/dc_vmem.c: one VRAM zframe out of the store (its blocks moved; IRQs masked inside), 0 = none could go */
extern uint32_t dc_vm_zv_yield(void) __attribute__((weak));
extern uint32_t dc_vm_zv_yield_at(uint32_t a) __attribute__((weak));   /* the same for the zvram zframe at a */
extern uint32_t dc_zr_vused(uint32_t a) __attribute__((weak));        /* src/mem/dc_zram.c: its blocks in use (~0u: none) */
extern int dc_zr_vadd(uint32_t a) __attribute__((weak));   /* src/mem/dc_zram.c: a VRAM zframe joins the store (IRQs off) */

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
        zv_rel_ms = ZV_NOW_MS() | 1u;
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
        zv_rel_ms = ZV_NOW_MS() | 1u;
    }
    printf("zvram: %lu adjacent zframes from %p for a %lu B VRAM request (%lu blocks moved), %lu held\n", (unsigned long)(got / DC_ZV_FRAME),
           (void *)(uintptr_t)s[best], (unsigned long)bytes, (unsigned long)bu, (unsigned long)zv_have);
    return got;
}
unsigned dc_zvram_grow(uint32_t vram_free) {
    unsigned n = 0;
    if (zv_have == zv_n || !dc_zr_vadd || (zv_rel_ms && ZV_NOW_MS() - zv_rel_ms < DC_ZV_CALM_MS)) return 0;
    if (zv_fail) {                                       /* backoff after a failed probe */
        if (vram_free < zv_fail) zv_fail = vram_free ? vram_free : 1u;
        if (vram_free < zv_fail + DC_ZV_BLK && ++zv_fail_n < ZV_FAIL_FLIPS) return 0;
        zv_fail = 0;
    }
    for (uint32_t k = 0; k < zv_n && n < DC_ZV_STEP && vram_free >= DC_ZV_KEEP + DC_ZV_BLK; k++) {
        if (zv_a[k]) continue;
        void *p = DC_PVRMEM_TOP(DC_ZV_FRAME);
        if (p && ((uint32_t)(uintptr_t)p < zv_lo || (uint32_t)(uintptr_t)p + DC_ZV_FRAME > zv_hi)) { pvr_mem_free(p); p = NULL; }
        if (!p) { zv_fail = vram_free ? vram_free : 1u; zv_fail_n = 0; break; }
        int old = irq_disable();
        int ok = dc_zr_vadd((uint32_t)(uintptr_t)p);
        irq_restore(old);
        if (!ok) { pvr_mem_free(p); break; }
        zv_a[k] = (uint32_t)(uintptr_t)p; zv_have++; n++;
        vram_free -= DC_ZV_BLK;
    }
    return n;
}

/* 32-byte steps, 64-bit bus accesses (FPSCR.SZ = 1 inside; KOS runs handlers and threads with SZ = 0), at most 8 steps
 * (256 B) per interrupt-masked stretch. d and s 8-byte aligned. to_ram with d 32-byte aligned allocates the RAM line
 * with movca.l (no read of the line). */
static void copy64(uint8_t *d, const uint8_t *s, uint32_t steps, int to_ram) {
    while (steps) {
        uint32_t k = steps < 8 ? steps : 8;
        steps -= k;
        int old = irq_disable();
#ifdef DC_ZV_HOST
        memcpy(d, s, k * 32u); d += k * 32u; s += k * 32u; (void)to_ram;
#else
        if (to_ram && !((uintptr_t)d & 31))
            __asm__ volatile(
                "fschg\n"
                "1:\n\t"
                "fmov.d @%1+,dr0\n\t"
                "fmov.d @%1+,dr2\n\t"
                "fmov.d @%1+,dr4\n\t"
                "fmov.d @%1+,dr6\n\t"
                "movca.l r0,@%0\n\t"
                "add #32,%0\n\t"
                "fmov.d dr6,@-%0\n\t"
                "fmov.d dr4,@-%0\n\t"
                "fmov.d dr2,@-%0\n\t"
                "fmov.d dr0,@-%0\n\t"
                "dt %2\n\t"
                "bf/s 1b\n\t"
                "add #32,%0\n\t"
                "fschg\n"
                : "+r"(d), "+r"(s), "+r"(k) :: "r0", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "memory", "t");
        else {
            d += 32;                                     /* the stores pre-decrement from the end of the step */
            __asm__ volatile(
                "fschg\n"
                "1:\n\t"
                "fmov.d @%1+,dr0\n\t"
                "fmov.d @%1+,dr2\n\t"
                "fmov.d @%1+,dr4\n\t"
                "fmov.d @%1+,dr6\n\t"
                "fmov.d dr6,@-%0\n\t"
                "fmov.d dr4,@-%0\n\t"
                "fmov.d dr2,@-%0\n\t"
                "fmov.d dr0,@-%0\n\t"
                "dt %2\n\t"
                "bf/s 1b\n\t"
                "add #64,%0\n\t"
                "fschg\n"
                : "+r"(d), "+r"(s), "+r"(k) :: "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "memory", "t");
            d -= 32;
        }
#endif
        irq_restore(old);
    }
}
/* VRAM is accessed in 32-bit words at least (no byte accesses): an unaligned head / tail is merged into its word */
static inline uint32_t vrd32(uintptr_t a) { return *(volatile uint32_t *)a; }
static inline void vwr32(uintptr_t a, uint32_t v) { *(volatile uint32_t *)a = v; }

void dc_zvram_write(void *vdst, const void *src, uint32_t n) {
    uintptr_t d = (uintptr_t)vdst;
    const uint8_t *s = src;
    while (n && (d & 3)) {                               /* head bytes: read-modify-write of their word */
        uint32_t sh = (uint32_t)(d & 3) * 8, w = vrd32(d & ~(uintptr_t)3);
        w = (w & ~(0xFFu << sh)) | (uint32_t)*s++ << sh;
        vwr32(d & ~(uintptr_t)3, w); d++; n--;
    }
    if (!((d | (uintptr_t)s) & 7) && n >= 32) {
        copy64((uint8_t *)d, s, n >> 5, 0);
        d += n & ~31u; s += n & ~31u; n &= 31u;
    }
    if (!((uintptr_t)s & 3)) for (; n >= 4; n -= 4, d += 4, s += 4) vwr32(d, *(const uint32_t *)s);
    else for (; n >= 4; n -= 4, d += 4, s += 4) vwr32(d, (uint32_t)s[0] | (uint32_t)s[1] << 8 | (uint32_t)s[2] << 16 | (uint32_t)s[3] << 24);
    if (n) {                                             /* tail bytes */
        uint32_t w = vrd32(d);
        for (uint32_t k = 0; k < n; k++) w = (w & ~(0xFFu << (8 * k))) | (uint32_t)s[k] << (8 * k);
        vwr32(d, w);
    }
}
void dc_zvram_read(void *dst, const void *vsrc, uint32_t n) {
    uint8_t *d = dst;
    uintptr_t s = (uintptr_t)vsrc;
    while (n && (s & 3)) { *d++ = (uint8_t)(vrd32(s & ~(uintptr_t)3) >> ((s & 3) * 8)); s++; n--; }
    if (!(((uintptr_t)d | s) & 7) && n >= 32) {
        copy64(d, (const uint8_t *)s, n >> 5, 1);
        d += n & ~31u; s += n & ~31u; n &= 31u;
    }
    if (!((uintptr_t)d & 3)) for (; n >= 4; n -= 4, d += 4, s += 4) *(uint32_t *)d = vrd32(s);
    else for (; n >= 4; n -= 4, d += 4, s += 4) { uint32_t w = vrd32(s); d[0] = (uint8_t)w; d[1] = (uint8_t)(w >> 8); d[2] = (uint8_t)(w >> 16); d[3] = (uint8_t)(w >> 24); }
    if (n) { uint32_t w = vrd32(s); for (uint32_t k = 0; k < n; k++) d[k] = (uint8_t)(w >> (8 * k)); }
}
