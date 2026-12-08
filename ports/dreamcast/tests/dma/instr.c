/* Transfer audit instrumentation for a game build (build-dma only, never in the shipped game).
 * Linked with -Wl,--wrap=<fn> for every function below: counts calls / bytes, log2 size histogram, alignment class
 * of copies, SH-4 time for device transfers and large copies, top callers of memcpy-class functions by bytes.
 * Prints "DMAI ..." lines every DMAI_PERIOD_MS (thread context only, never from an interrupt). */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <kos.h>
#include <arch/timer.h>

#define DMAI_PERIOD_MS 5000
enum { F_MEMCPY, F_MEMMOVE, F_MEMSET, F_GMEMCPY, F_GMEMMOVE, F_TXRLOAD, F_PRIM, F_SPULOAD, F_SPULOADSQ, F_SPUDMA,
       F_CDPIO, F_CDEX, F_ADXFREAD, F_PVRDMA, F_N };
static const char *const fname[F_N] = { "memcpy", "memmove", "memset", "game_memcpy_0067EB10", "game_memmove_0067EBC0",
    "pvr_txr_load", "pvr_prim", "spu_memload", "spu_memload_sq", "spu_dma_transfer", "cdrom_read_pio", "cdrom_read_ex",
    "ADXF_ReadNw", "pvr_dma_transfer" };
#define NCALLER 12
static struct fs {
    uint32_t calls, hist[25], al[3];
    uint64_t bytes, ns;
    struct { uint32_t pc, calls; uint64_t bytes; } top[NCALLER];
} S[F_N];
static volatile int in_rec;
static uint64_t last_dump;

static void dump(void) {
    printf("DMAI: ---- t=%lu ms\n", (unsigned long)timer_ms_gettime64());
    for (int f = 0; f < F_N; f++) {
        struct fs *s = &S[f];
        if (!s->calls) continue;
        char h[200]; int o = 0;
        for (int b = 0; b < 25; b++) if (s->hist[b]) o += snprintf(h + o, sizeof h - o, " %d:%lu", b, (unsigned long)s->hist[b]);
        printf("DMAI %s calls %lu bytes %llu ns %llu | al16 %lu al4 %lu mis %lu | log2:%s\n", fname[f], (unsigned long)s->calls,
               (unsigned long long)s->bytes, (unsigned long long)s->ns, (unsigned long)s->al[0], (unsigned long)s->al[1],
               (unsigned long)s->al[2], h);
        for (int k = 0; k < NCALLER; k++) if (s->top[k].calls)
            printf("DMAI   %s caller %08lx calls %lu bytes %llu\n", fname[f], (unsigned long)s->top[k].pc,
                   (unsigned long)s->top[k].calls, (unsigned long long)s->top[k].bytes);
    }
}

static inline void rec(int f, uint32_t n, uintptr_t a, uintptr_t b, uint64_t ns, uint32_t pc) {
    struct fs *s = &S[f];
    irq_mask_t m = irq_disable();
    s->calls++; s->bytes += n; s->ns += ns;
    s->hist[n ? 32 - __builtin_clz(n) - 1 : 0]++;
    uintptr_t x = a | b;
    s->al[(x & 15) == 0 ? 0 : (x & 3) == 0 ? 1 : 2]++;
    if (pc) {
        int k, mi = 0;
        for (k = 0; k < NCALLER; k++) if (s->top[k].pc == pc) break;
        if (k == NCALLER) {
            for (k = 0; k < NCALLER; k++) if (s->top[k].bytes < s->top[mi].bytes) mi = k;
            k = mi; if (s->top[k].bytes > n) { irq_restore(m); goto out; }   /* keep heavier callers */
            s->top[k].pc = pc; s->top[k].calls = 0; s->top[k].bytes = 0;
        }
        s->top[k].calls++; s->top[k].bytes += n;
    }
    irq_restore(m);
out:
    if (!in_rec && !irq_inside_int() && (s->calls & 1023) == 0) {
        uint64_t now = timer_ms_gettime64();
        if (now - last_dump >= DMAI_PERIOD_MS) { in_rec = 1; last_dump = now; dump(); in_rec = 0; }
    }
}
#define NOW() timer_ns_gettime64()
#define PC() ((uint32_t)(uintptr_t)__builtin_return_address(0))

void *__real_memcpy(void *, const void *, size_t);
void *__wrap_memcpy(void *d, const void *s, size_t n) {
    if (in_rec) return __real_memcpy(d, s, n);
    uint64_t t = n >= 4096 ? NOW() : 0; void *r = __real_memcpy(d, s, n);
    rec(F_MEMCPY, n, (uintptr_t)d, (uintptr_t)s, t ? NOW() - t : 0, PC()); return r;
}
void *__real_memmove(void *, const void *, size_t);
void *__wrap_memmove(void *d, const void *s, size_t n) {
    if (in_rec) return __real_memmove(d, s, n);
    uint64_t t = n >= 4096 ? NOW() : 0; void *r = __real_memmove(d, s, n);
    rec(F_MEMMOVE, n, (uintptr_t)d, (uintptr_t)s, t ? NOW() - t : 0, PC()); return r;
}
void *__real_memset(void *, int, size_t);
void *__wrap_memset(void *d, int c, size_t n) {
    if (in_rec) return __real_memset(d, c, n);
    uint64_t t = n >= 4096 ? NOW() : 0; void *r = __real_memset(d, c, n);
    rec(F_MEMSET, n, (uintptr_t)d, 0, t ? NOW() - t : 0, PC()); return r;
}
uint32_t __real_func_0067EB10(uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_0067EB10(uint32_t d, uint32_t s, uint32_t n) {
    uint64_t t = n >= 4096 ? NOW() : 0; uint32_t r = __real_func_0067EB10(d, s, n);
    rec(F_GMEMCPY, n, d, s, t ? NOW() - t : 0, PC()); return r;
}
uint32_t __real_func_0067EBC0(uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_0067EBC0(uint32_t d, uint32_t s, uint32_t n) {
    uint64_t t = n >= 4096 ? NOW() : 0; uint32_t r = __real_func_0067EBC0(d, s, n);
    rec(F_GMEMMOVE, n, d, s, t ? NOW() - t : 0, PC()); return r;
}
void __real_pvr_txr_load(const void *, pvr_ptr_t, size_t);
void __wrap_pvr_txr_load(const void *s, pvr_ptr_t d, size_t n) {
    uint64_t t = NOW(); __real_pvr_txr_load(s, d, n); rec(F_TXRLOAD, n, (uintptr_t)d, (uintptr_t)s, NOW() - t, PC());
}
int __real_pvr_prim(const void *, size_t);
int __wrap_pvr_prim(const void *s, size_t n) {
    uint64_t t = NOW(); int r = __real_pvr_prim(s, n); rec(F_PRIM, n, 0, (uintptr_t)s, NOW() - t, PC()); return r;
}
void __real_spu_memload(uintptr_t, const void *, size_t);
void __wrap_spu_memload(uintptr_t d, const void *s, size_t n) {
    uint64_t t = NOW(); __real_spu_memload(d, s, n); rec(F_SPULOAD, n, d, (uintptr_t)s, NOW() - t, PC());
}
void __real_spu_memload_sq(uintptr_t, const void *, size_t);
void __wrap_spu_memload_sq(uintptr_t d, const void *s, size_t n) {
    uint64_t t = NOW(); __real_spu_memload_sq(d, s, n); rec(F_SPULOADSQ, n, d, (uintptr_t)s, NOW() - t, PC());
}
int __real_spu_dma_transfer(void *, uintptr_t, size_t, int, void (*)(void *), void *);
int __wrap_spu_dma_transfer(void *s, uintptr_t d, size_t n, int block, void (*cb)(void *), void *a) {
    uint64_t t = NOW(); int r = __real_spu_dma_transfer(s, d, n, block, cb, a); rec(F_SPUDMA, n, d, (uintptr_t)s, NOW() - t, PC()); return r;
}
int __real_cdrom_read_sectors(void *, uint32_t, size_t);
int __wrap_cdrom_read_sectors(void *b, uint32_t sec, size_t cnt) {
    uint64_t t = NOW(); int r = __real_cdrom_read_sectors(b, sec, cnt); rec(F_CDPIO, cnt * 2048, (uintptr_t)b, 0, NOW() - t, PC()); return r;
}
int __real_cdrom_read_sectors_ex(void *, uint32_t, size_t, bool);
int __wrap_cdrom_read_sectors_ex(void *b, uint32_t sec, size_t cnt, bool dma) {
    uint64_t t = NOW(); int r = __real_cdrom_read_sectors_ex(b, sec, cnt, dma); rec(F_CDEX, cnt * 2048, (uintptr_t)b, dma, NOW() - t, PC()); return r;
}
int32_t __real_ADXF_ReadNw(void *, int32_t, void *);
int32_t __wrap_ADXF_ReadNw(void *f, int32_t nsct, void *buf) {
    uint64_t t = NOW(); int32_t r = __real_ADXF_ReadNw(f, nsct, buf); rec(F_ADXFREAD, nsct > 0 ? (uint32_t)nsct * 2048 : 0, (uintptr_t)buf, 0, NOW() - t, PC()); return r;
}
int __real_pvr_dma_transfer(const void *, uintptr_t, size_t, int, bool, void (*)(void *), void *);
int __wrap_pvr_dma_transfer(const void *s, uintptr_t d, size_t n, int ty, bool block, void (*cb)(void *), void *a) {
    uint64_t t = NOW(); int r = __real_pvr_dma_transfer(s, d, n, ty, block, cb, a); rec(F_PVRDMA, n, d, (uintptr_t)s, NOW() - t, PC()); return r;
}
