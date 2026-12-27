/* State that another thread changes between a look and its use (tests/mem/twice_host.sh; the functions come out of src/mem/dc_vmem.c and
 * src/dma/dc_dma.c).  Every irq_disable with interrupts on, and every address lookup of a DMA, is a place where the "other thread" runs once. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifndef DMA
#define DC_VM_FRAME 65536u
#define PIN_MS 3000u
#define DC_VM_1M 1
#define DBG_DEAD 0
#define dbglog(l, ...) printf(__VA_ARGS__)
#define arch_abort() abort()
enum { K_DIRECT, K_ANON, K_PAGED }; enum { PST_NONE, PST_CLEAN, PST_DIRTIED, PST_TEX };
typedef struct { uint32_t va, size, pa; int kind; uint32_t ashift, *apt, *fsa; uint8_t *pst; uint32_t *atw; uint16_t *pt; } region_t;
#define NP 4
static uint32_t apt[NP], fsa[NP]; static uint8_t pst[NP];
static region_t R = { 0x800000u, NP << 16, 0, K_ANON, 16, apt, fsa, pst, 0, 0 };
static struct { uint32_t fatal, anon_dma_backed; } dc_vm_stats; static struct { uint32_t prefill; } fs;
typedef struct { const char *label; } kth; static kth me = { "t" }, *thd_current = &me;
static uint32_t cur_pc, awin, fpins[8], *fpin = fpins, zn = 8, bg_v = ~0u, bg_touched, now = 10000;
static uint8_t *apool = (uint8_t *)(uintptr_t)0x0C100000u;
static int masked, hook, zeros, rereads, lost;
static uint32_t now_ms(void) { return now; }
static region_t *find(uint32_t va) { (void)va; return &R; }
static unsigned fidx(uint32_t f) { return (f - 0x0C100000u) >> 16; }
static void bg_mark(unsigned i) { if (i == bg_v) bg_touched = 1; }
static int fdropped(const region_t *r, uint32_t pg) { return r->fsa[pg] && !r->apt[pg]; }
static void other(void) { if (hook) { hook = 0; apt[1] = 0; } }      /* the evictor drops file page 1 */
static int irq_disable(void) { const int o = masked; if (!o) other(); masked = 1; return o; }
static void irq_restore(int o) { masked = o; }
static int can_block(uint32_t sr) { (void)sr; return 0; }
static int file_refill(region_t *r, uint32_t pg, uint32_t pc) { (void)pc; r->apt[pg] = 0x0C100000u + (pg << 16); rereads++; return 0; }
static void fforget(region_t *r, uint32_t pg) { if (fdropped(r, pg)) lost++; r->fsa[pg] = 0; }
static uint32_t anon_back(region_t *r, uint32_t off, int purge) { (void)purge; const uint32_t p = off >> 16; if (r->apt[p]) return r->apt[p]; fforget(r, p); zeros++; return r->apt[p] = 0x0C100000u + (p << 16); }
static void dc_vm_flush(void) { }
static int pg_has(const region_t *r, uint32_t p, uint32_t va) { (void)r; (void)p; (void)va; return 0; }
static uint8_t *pool; enum { NONE = 0xFFFF, PT_PART = 0x8000, DC_VM_PART = 4096 };
static uint8_t *mx_at(uint32_t va, uint32_t *m) { (void)va; (void)m; return NULL; }
#include "twice_vm.inc"
static void set(void) { for (int i = 0; i < NP; i++) { apt[i] = 0x0C100000u + ((uint32_t)i << 16); fsa[i] = 1; pst[i] = PST_CLEAN; } zeros = rereads = lost = 0; hook = 1; }
int main(void) {
    int bad = 0; uint32_t run;
#define T(c, what) do { const int ok_ = (c); printf("%s: %s\n", what, ok_ ? "ok" : "FAIL"); bad |= !ok_; } while (0)
    set(); uint32_t pa = dc_vm_phys(0x810000u, &run);
    T(pa == 0x0C110000u && !zeros && !lost && rereads == 1 && !masked, "dc_vm_phys, page dropped after the look: read again, not zero");
    set(); dc_vm_note_write(0x810000u + 2048, 2048);
    T(!lost && rereads == 1 && !masked, "dc_vm_note_write, page dropped after the look: the rest of the page kept");
    set(); dc_vm_note_write(0x810000u, 65536);
    T(rereads == 0 && !fsa[1] && fsa[2], "dc_vm_note_write, whole page: no read");
#ifdef PIN_HELD
    dc_vm_hold(0x0C120800u, 65536, 1); now += 60000;
    T(fpinned(2, now) && fpinned(3, now) && !fpinned(4, now) && !fpinned(1, now), "dc_vm_hold: both frames stay for a minute");
    hook = 0; dc_vm_phys(0x820000u, &run); now += 60000; T(fpinned(2, now), "dc_vm_hold: another DMA of the page does not end it");
    dc_vm_hold(0x0C120800u, 65536, 0); T(fpinned(2, now + 100) && !fpinned(2, now + 3100), "dc_vm_hold off: the usual time from then on");
    dc_vm_hold(0x0C000000u, 65536, 1); dc_vm_hold(0x0D000000u, 65536, 1); T(1, "dc_vm_hold: addresses outside the pool");
#else
    T(0, "dc_vm_hold");
#endif
    return bad;
}
#else
#define DC_NOSTATS
#define DC_STAT(x)
typedef uint32_t dc_dma_ticket; typedef void (*dc_dma_cb)(void *); typedef int irq_mask_t;
enum { DC_DMA_PVR, DC_DMA_AICA, DC_DMA_NENGINES }; enum { DC_DMA_VRAM64, DC_DMA_VRAM32, DC_DMA_TA, DC_DMA_YUV }; enum { DC_DMA_CLEAN = 1, DC_DMA_FREE_SRC = 2 };
#define QN 64
typedef struct { uint32_t src_pa, dst, len; uint8_t kind, last; dc_dma_ticket seq; dc_dma_cb cb; void *arg, *to_free; } req_t;
typedef struct { req_t q[QN]; volatile uint32_t head, tail; volatile int busy, stalled; volatile dc_dma_ticket done_seq; dc_dma_ticket issued_seq; uint32_t waiters; } engine_t;
static engine_t eng[DC_DMA_NENGINES]; static struct { uint32_t rejected, sq4_hold, chunks[2], reqs[2], bytes[2]; } dc_dma_stats;
static int inited = 1, sq_port; static void *sq_thd; static void dc_dma_init(void) { } static void run_deferred(void) { }
static int irq_disable(void) { return 0; } static void irq_restore(int o) { (void)o; }
static void *thd_get_current(void) { return 0; } static void sq_lock(void *p) { (void)p; } static void sq_unlock(void) { }
static void c2d_poll(void) { } static void c2d_mask(void) { } static void kick(int e) { (void)e; } static void engine_sleep(int e, const char *w) { (void)e; (void)w; }
static void engine_start(int e) { eng[e].busy = 1; } static void engine_idle(int e) { (void)e; }
static void dc_dma_wback(const void *p, size_t n) { (void)p; (void)n; }
static int hook; static dc_dma_ticket second;
static uint32_t dc_dma_phys(const void *p, size_t *c);
static void end(void) { engine_t *E = &eng[1]; req_t *r = &E->q[E->head % QN]; if (r->last) E->done_seq = r->seq; E->head++; E->busy = E->head != E->tail; }
#include "twice_dma.inc"
static uint8_t A[128] __attribute__((aligned(32))), B[128] __attribute__((aligned(32)));
static uint32_t dc_dma_phys(const void *p, size_t *c) { *c = 64; if (hook && !--hook) second = submit(DC_DMA_AICA, B, 0, 64, 0, 0, 0, 0); return p == B ? 0xB000 : 0xA000; }
static int done(dc_dma_ticket t) { return (int32_t)(eng[1].done_seq - t) >= 0; }
int main(void) {
    int bad = 0;
    for (int at = 1; at <= 4; at++) {          /* the other thread's request comes at each address lookup of a two-chunk one (two pin, two queue) */
        memset(eng, 0, sizeof eng); second = 0; hook = at;
        const dc_dma_ticket t = submit(DC_DMA_AICA, A, 0, 128, 0, 0, 0, 0);
        uint32_t left_a = 2, left_b = 1, prev = 0;
        while (eng[1].head != eng[1].tail) {
            const uint32_t pa = eng[1].q[eng[1].head % QN].src_pa; end();
            if (pa == 0xB000) left_b--; else left_a--;
            const int ok = t && second && t != second && done(t) == !left_a && done(second) == !left_b && (int32_t)(eng[1].done_seq - prev) >= 0;
            if (!ok) { printf("lookup %d: tickets %u %u, done %u, left %u %u: FAIL\n", at, t, second, eng[1].done_seq, left_a, left_b); bad = 1; }
            prev = eng[1].done_seq;
        }
    }
    puts(bad ? "dma tickets: FAIL" : "dma tickets: ok");
    return bad;
}
#endif
