/* dc_cold: disc-backed demand paging of cold translated code (see dc_cold.h, docs/MEMORY_FIT.md). */
#include "dc_cold.h"
#include "dc_vmem.h"
#include "../platform/dc_disc.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <kos/thread.h>
#include "../platform/dc_stackguard.h"   /* dc_thd_create: guarded reporter stacks */
#include <arch/timer.h>
#include <arch/irq.h>
#include <dc/pvr.h>

/* coldsplit.py linker-script symbols (the assembler names: SH-ELF prepends '_' to C names, so name them explicitly) */
extern char __cold_start[] __asm__("__cold_start") __attribute__((weak));
extern char __cold_end[] __asm__("__cold_end") __attribute__((weak));

static dc_disc_file cold_file;
static uint32_t cold_lo, cold_hi;
static uint32_t pageins, reads_failed;

static uint64_t fill_ns;                     /* disc page-ins: time in the read (submit to completion) */
static uint32_t fill_sct;
static struct { const char *label; uint32_t n; } by_thread[8];   /* page-ins per faulting thread (KOS label) */

static void count_thread(void) {
    const char *l = thd_current ? thd_current->label : "?";
    for (int i = 0; i < 8; i++) {
        if (!by_thread[i].label) by_thread[i].label = l;
        if (by_thread[i].label == l) { by_thread[i].n++; return; }
    }
}

/* THREAD fill: runs on the faulting thread (normal context, may block). One 64 KiB page = 32 sectors, queued at
 * the front of the dc_disc request queue so a page-in is not stuck behind bulk AFS/ADX reads. The page past the
 * end of COLD.BIN is partially filled (rest zeroed). */
static uint8_t seen[64];                                /* 512 pages = 32 MiB of .cold */
static uint32_t distinct;
#ifdef DC_COLD_REPORT
static uint16_t pin_temp[sizeof seen * 8];             /* page-ins per page (test builds): "cold: temp" rows for
                                                         * coldpack.py --temp (which pages to keep stored) */
#endif
#ifdef DC_VM_FAULTLOG
static struct { uint32_t va, n; } flog[1024];
#endif
static int cold_read(uint32_t sct, uint32_t nsct, void *buf) {
    dc_disc_req r;
    memset(&r, 0, sizeof r);
    r.lba = cold_file.lba + sct;
    r.nsct = nsct;
    r.buf = buf;
#ifdef DC_COLD_DEBUG
    printf("cold: read lba %lu nsct %lu buf %p\n", (unsigned long)r.lba, (unsigned long)nsct, buf);
#endif
    if (dc_disc_submit(&r, 1) == 0) return dc_disc_wait(&r);
    return dc_disc_read(&cold_file, sct, nsct, buf);   /* no reader thread: synchronous path */
}
/* ---- L2: spare PVR texture RAM as a second-level page cache (docs/MEMORY_FIT.md sections 18, 19) ----
 * On hardware every disc page-in is a GD-ROM seek (70-200 ms): a working set larger than the frame pool must not
 * cycle through the disc. L2 = 64 KiB page images in VRAM:
 *  - head (slots 0..L2_HEAD-1 = .cold pages 0..L2_HEAD-1, one pvr_mem block): the co-access order
 *    (src/mem/cold_order.txt) puts the code of the steady phases there (title, attract, file select, stage gameplay
 *    core). Read once at dc_cold_init through the still unused frame pool, never replaced;
 *  - victims (the other slots, one 64 KiB pvr_mem block each): a page >= L2_HEAD whose frame is taken by the clock
 *    is copied into the least recently used victim slot, so pages cycle through VRAM, not the disc (level-agnostic).
 *    ADAPTIVE: the victims take all free VRAM above L2_KEEP (dc_cold_l2_grow, called by the texture backend once per
 *    flip, the only thread that calls pvr_mem_*). Texture pressure (src/pvr/gs_pvr.c vram_alloc) takes slots back in
 *    cost order: slots that hold nothing unique first (empty, or a page some frame also holds:
 *    dc_cold_l2_release_idle), then re-creatable textures and VRAM-held ANON pages, then code pages, those unused for
 *    L2_IDLE_FLIPS flips first, down to L2_FLOOR (dc_cold_l2_release_keep); the movie player takes any
 *    (dc_cold_l2_release, src/movie/dc_movie.c).
 * A page-in of a page held in L2 is a VRAM -> frame copy: no disc access. VRAM is accessed with fmov.d only (one
 * 64-bit bus access per 8 bytes in the 64-bit area; no store queues, so no interplay with TA submission), interrupts
 * masked per 256-byte block while FPSCR.SZ = 1. Slot bookkeeping is done with interrupts masked (page-ins come from
 * several threads, the release from the texture backend); a slot being copied is busy and is neither reused nor
 * freed. */
#define L2_HEAD  20u                         /* pinned head pages: the gameplay tiers, menu loops and stage loads (i12) */
#define L2_MAX   128u                        /* slot table (8 MiB: never the limit) */
#define L2_KEEP  (256u << 10)                /* free VRAM the victims leave to the texture allocators */
#define L2_BLK   (DC_VM_FRAME + 64u)         /* VRAM taken per victim slot, with the pvr_mem chunk overhead */
static uint8_t *l2s[L2_MAX];                 /* slot -> VRAM (NULL = no block); [0, l2_head) = head block */
static uint32_t l2_head, l2_nv;              /* head slots filled, victim slots held */
static uint8_t l2_of[512];                   /* page -> slot + 1 (0 = not in L2); .cold <= 512 pages (seen[]) */
static uint16_t l2_page[L2_MAX];             /* slot -> page (0xFFFF = empty) */
static uint32_t l2_use[L2_MAX], l2_clock;    /* victim LRU stamps */
static uint32_t l2_fl[L2_MAX], l2_flip;     /* last use of a victim slot (filed or copied into a frame), in flips */
#define L2_IDLE_FLIPS 64u                    /* dc_cold_l2_release_keep: code pages unused for this many flips go first
                                              * (game frames, not wall time: the old 2 s were 2-20 frames at the current
                                              * frame rates, so pages of the stage loop looked idle and went before textures) */
#define L2_FLOOR 8u                          /* dc_cold_l2_release_keep: victim slots holding a page no frame holds that
                                              * texture pressure leaves (a code page out of L2 comes back from the disc) */
static uint8_t l2_busy[L2_MAX];              /* copies in progress */
static uint16_t *ftag;                       /* frame -> page it holds (0xFFFF = none) */
static uint8_t *fpool;                       /* the frame pool (ftag index = (dst - fpool) / DC_VM_FRAME) */
static uint32_t nfpool;
static uint32_t l2_hits, l2_victims, l2_fill_ms, l2_grown, l2_released, l2_released_idle, l2_released_dup, l2_floor_hits, l2_nv_min = ~0u, l2_nv_max;
static uint64_t l2_hit_ns, l2_vict_ns;

/* Page copy VRAM <-> frame: n % 256 == 0, both 32-aligned. Per 32-byte line four 64-bit loads, then the four stores
 * descending with pre-decrement (no pointer add between stores). to_ram (VRAM -> P1 frame): movca.l first allocates
 * the destination line in the operand cache without reading RAM (the four stores then overwrite all 32 bytes, the
 * dummy longword included), so no RAM line fetch per line; frame_publish writes the frame back. VRAM destinations
 * are uncached: plain stores. */
_Static_assert(DC_VM_FRAME % 256 == 0, "vram_copy: whole 256-byte blocks");
static void vram_copy(void *dst, const void *src, uint32_t n, int to_ram) {
    uint8_t *d = dst; const uint8_t *s = src;
    while (n) {                                 /* 256-byte blocks with interrupts masked (FPSCR.SZ = 1 inside) */
        uint32_t k = 256 / 32;
        int old = irq_disable();
        if (to_ram)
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
            d += 32;                            /* end of the first line: the stores pre-decrement */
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
        irq_restore(old);
        n -= 256;
    }
}
static void l2_count(void) { if (l2_nv < l2_nv_min) l2_nv_min = l2_nv; if (l2_nv > l2_nv_max) l2_nv_max = l2_nv; }
/* ---- L3: AICA sound RAM as a third-level page cache (memory plan item 6, resident i11) ----
 * An L2 miss takes the page from an L3 slot (G2 DMA sound RAM -> frame; ~6-8 ms per 64 KiB planned on hardware) before
 * the disc (~43 ms). Every page read from the disc is filed in a slot: G2 DMA frame -> sound RAM, asynchronous (the
 * faulting thread waits only for its own page; a frame is not refilled before its filing DMA is done, l2_victim).
 * LRU, touched at every L2 miss (filing or hit): for a working set cycling through frames + L2 the slots hold what fell
 * out of L2, without an L2 -> L3 copy. A slot's page is checked after each read against the sum taken at filing; a
 * mismatch turns L3 off with one line (never executes the read). Slots: 64 KiB of the SPU2 mirror above the sound-bank
 * high water (src/aica/aica_sd.c dc_aica_ram_alloc), taken by the rate thread every 2 s up to L3_MAX; a bank transfer
 * over a slot's range takes it back first (dc_cold_l3_release_range, sound thread). At most L3_QMAX transfers of this
 * cache are queued on G2 ch0, the FIFO of every sound upload (a stream refill behind them waits <= ~15 ms): a filing
 * that would exceed it is skipped, a read waits for the oldest. No slots (L3 off) without the src/aica allocator and
 * the src/dma read (dc_dma_aica_read). Filing pauses while it does not pay (l3_adapt). */
#define L3_MAX   32u
#define L3_QMAX  2u
#define DMA_AICA 1                                   /* src/dma/dc_dma.h DC_DMA_AICA */
typedef void (*l3_cb)(void *);
extern uint32_t dc_aica_ram_alloc(uint32_t bytes, uint32_t align) __attribute__((weak));
extern void dc_aica_ram_free(uint32_t off) __attribute__((weak));
extern uint32_t dc_dma_aica(uint32_t aram_off, const void *src, size_t len, unsigned flags, l3_cb cb, void *arg) __attribute__((weak));
extern uint32_t dc_dma_aica_read(void *dst, uint32_t aram_off, size_t len, l3_cb cb, void *arg) __attribute__((weak));
extern int dc_dma_done(int engine, uint32_t t) __attribute__((weak));
extern void dc_dma_wait(int engine, uint32_t t) __attribute__((weak));
static uint32_t l3_off[L3_MAX];                      /* slot -> sound RAM offset (0 = no slot) */
static uint16_t l3_page[L3_MAX];                     /* slot -> page (0xFFFF = empty) */
static uint8_t l3_of[512];                           /* page -> slot + 1 (same keys as l2_of: .cold, then overlays) */
static uint32_t l3_use[L3_MAX], l3_clock;            /* LRU stamps */
static uint32_t l3_tk[L3_MAX], l3_sum[L3_MAX];       /* the slot's last transfer (read or filing); page sum at filing */
static uint8_t l3_busy[L3_MAX], l3_dead[L3_MAX];     /* read / filing being queued (until its ticket is in l3_tk); being released */
static uint32_t *ftk;                                /* frame -> filing DMA reading it (0 = none) */
static uint32_t l3_q[L3_QMAX];                       /* this cache's queued transfers (fills are serialised: pager) */
static uint32_t l3_n, l3_hits, l3_files, l3_skips, l3_grown, l3_lost, l3_bad;
static uint64_t l3_hit_ns;
static uint32_t l3_w_files, l3_w_hits, l3_pause, l3_backoff, l3_paused;   /* adaptive filing (l3_adapt) */
static int l3_on(void) { return dc_aica_ram_alloc && dc_aica_ram_free && dc_dma_aica && dc_dma_aica_read && dc_dma_done && dc_dma_wait && ftk && !l3_bad; }
static uint32_t page_sum(const void *p) {
    const uint32_t *w = p; uint32_t a = 0, b = 0;
    for (uint32_t i = 0; i < DC_VM_FRAME / 4; i += 2) { a += w[i]; b ^= w[i + 1] + (a >> 7); }
    return a ^ (b * 0x9E3779B1u);
}
static uint32_t l3_queued(void) {
    uint32_t n = 0;
    for (uint32_t i = 0; i < L3_QMAX; i++) { if (l3_q[i] && !dc_dma_done(DMA_AICA, l3_q[i])) n++; else l3_q[i] = 0; }
    return n;
}
static void l3_push(uint32_t t) { for (uint32_t i = 0; i < L3_QMAX; i++) if (!l3_q[i]) { l3_q[i] = t; return; } }
static void l3_frame_wait(uint32_t k) {              /* frame k is about to be refilled: its filing DMA is done first */
    uint32_t t = ftk[k];
    if (t && !dc_dma_done(DMA_AICA, t)) dc_dma_wait(DMA_AICA, t);
    ftk[k] = 0;
}
/* page pg was just read into frame dst: file it in the least recently used slot (asynchronous) */
static void l3_file(uint32_t pg, void *dst) {
    if (!l3_n || l3_bad || pg >= sizeof l3_of) return;
    if (l3_pause) { l3_paused++; return; }
    uint32_t k = (uint32_t)((uint8_t *)dst - fpool) / DC_VM_FRAME;
    if (k >= nfpool) return;
    if (l3_queued() >= L3_QMAX) { l3_skips++; return; }
    uint32_t sum = page_sum(dst);
    int old = irq_disable();
    if (l3_of[pg]) { l3_use[l3_of[pg] - 1] = ++l3_clock; irq_restore(old); return; }   /* held (code: same bytes) */
    uint32_t s = ~0u, best = ~0u;
    for (uint32_t i = 0; i < L3_MAX; i++) {
        if (!l3_off[i] || l3_busy[i] || l3_dead[i]) continue;
        if (l3_page[i] == 0xFFFF) { s = i; break; }
        if (l3_use[i] < best) { best = l3_use[i]; s = i; }
    }
    if (s == ~0u) { irq_restore(old); return; }
    if (l3_page[s] != 0xFFFF) l3_of[l3_page[s]] = 0;
    l3_page[s] = (uint16_t)pg; l3_of[pg] = (uint8_t)(s + 1); l3_use[s] = ++l3_clock; l3_sum[s] = sum; l3_busy[s]++;
    uint32_t off = l3_off[s];
    irq_restore(old);
    uint32_t t = dc_dma_aica(off, dst, DC_VM_FRAME, 0, NULL, NULL);   /* writes the source back from the cache */
    old = irq_disable();
    if (t) l3_tk[s] = t;
    else { l3_of[pg] = 0; l3_page[s] = 0xFFFF; }      /* rejected: the slot holds nothing usable */
    l3_busy[s]--;
    irq_restore(old);
    if (t) { ftk[k] = t; l3_push(t); l3_files++; l3_w_files++; }
}
/* L3 hit: page pg from its slot into dst (0), or -1 (not held, transfer refused, or the sum check failed) */
static int l3_get(uint32_t pg, void *dst) {
    if (!l3_n || l3_bad || pg >= sizeof l3_of || !l3_of[pg]) return -1;
    uint64_t t0 = timer_ns_gettime64();
    if (l3_queued() >= L3_QMAX) {                    /* queue full: wait for the oldest (tickets count up) */
        uint32_t o = 0;
        for (uint32_t i = 0; i < L3_QMAX; i++) if (l3_q[i] && (!o || l3_q[i] < o)) o = l3_q[i];
        if (o) dc_dma_wait(DMA_AICA, o);
        l3_queued();
    }
    int old = irq_disable();
    uint32_t s = l3_of[pg];
    if (!s || l3_dead[s - 1]) { irq_restore(old); return -1; }
    l3_busy[--s]++;                                  /* only until the read is queued: release_range then waits its ticket */
    uint32_t off = l3_off[s], sum = l3_sum[s];
    irq_restore(old);
    uint32_t t = dc_dma_aica_read(dst, off, DC_VM_FRAME, NULL, NULL);   /* purges dst; dst untouched until done */
    old = irq_disable();
    if (t) l3_tk[s] = t;                             /* the slot's last transfer (fills are serialised: no later one) */
    l3_busy[s]--;
    irq_restore(old);
    if (t) { l3_push(t); dc_dma_wait(DMA_AICA, t); }
    int ok = t && page_sum(dst) == sum;
    old = irq_disable();
    if (ok && l3_page[s] == pg && !l3_dead[s]) l3_use[s] = ++l3_clock;
    irq_restore(old);
    if (t && !ok) {                                  /* the bytes read are not the page filed: never used, L3 off */
        l3_bad = 1;
        printf("cold: l3 slot %lu (sound RAM %#lx) page %lu: read back differs from the page filed: L3 off\n",
               (unsigned long)s, (unsigned long)off, (unsigned long)pg);
    }
    if (!ok) return -1;
    l3_hits++; l3_w_hits++; l3_hit_ns += timer_ns_gettime64() - t0;
    return 0;
}
/* rate thread, every 2 s: slots from the sound RAM the allocator can lend, up to L3_MAX */
static void l3_grow(void) {
    if (!l3_on()) return;
    for (uint32_t s = 0; s < L3_MAX; s++) {
        if (l3_off[s]) continue;
        uint32_t off = dc_aica_ram_alloc(DC_VM_FRAME, 32);
        if (!off) break;
        int old = irq_disable();
        l3_page[s] = 0xFFFF; l3_use[s] = 0; l3_tk[s] = 0; l3_dead[s] = 0; l3_off[s] = off; l3_n++;
        irq_restore(old);
        l3_grown++;
    }
}
/* rate thread, every 2 s: a filing costs a 64 KiB page sum, a cache write-back, ~6-8 ms of the G2 bus the sound streams
 * share and a frame that waits for it before its next fill; it pays only if the slots hold pages that fault again
 * before they are refiled. Night stages leave 8 slots under the sound banks against a ~20-page fault cycle: LRU refiles
 * every slot before its page returns (g62: 4 hits for 2000 filings). A 2 s window that filed >= 8 pages for no hit
 * (< 1 per 32 filings) pauses filing for 4 s, doubled per such window up to 64 s; the slots keep their pages and still
 * serve hits (a frozen set catches a cycle that LRU misses). Then one 2 s window files again (probe). Stage entry and
 * exit (play_watch) clear the pause: new working set. */
static void l3_adapt(void) {
    if (l3_pause) { if (!--l3_pause) l3_w_files = l3_w_hits = 0; return; }
    if (l3_w_files >= 8) {
        if (l3_w_hits * 32 < l3_w_files) { if (l3_backoff < 5) l3_backoff++; l3_pause = 1u << l3_backoff; }
        else l3_backoff = 0;
    }
    l3_w_files = l3_w_hits = 0;
}
static void l3_adapt_reset(void) { l3_pause = 0; l3_backoff = 0; l3_w_files = l3_w_hits = 0; }
/* sound thread (src/aica/aica_sd.c, before a transfer to [off, off + len)): every slot overlapping the range is given
 * back once its last read / filing transfer completed (G2 IRQ). A transfer queued later on the same FIFO cannot reach a
 * freed slot: dead slots are never picked, and a read in flight on a slot being refiled finishes first (FIFO order). */
void dc_cold_l3_release_range(uint32_t off, uint32_t len) {
    for (uint32_t s = 0; s < L3_MAX; s++) {
        int old = irq_disable();
        uint32_t o = l3_off[s];
        if (!o || l3_dead[s] || o >= off + len || o + DC_VM_FRAME <= off) { irq_restore(old); continue; }
        if (l3_page[s] != 0xFFFF) l3_of[l3_page[s]] = 0;
        l3_page[s] = 0xFFFF; l3_dead[s] = 1;          /* no new read or filing picks it; l3_grow does not reuse it */
        irq_restore(old);
        /* the caller runs at a higher KOS priority than the pager's threads (SNDFI prio 8/9): sleep, never thd_pass, while
         * a read / filing on the slot is being queued (microseconds); then its last transfer completes from the G2 IRQ */
        while (l3_busy[s]) thd_sleep(1);
        if (l3_tk[s] && dc_dma_done && !dc_dma_done(DMA_AICA, l3_tk[s])) dc_dma_wait(DMA_AICA, l3_tk[s]);
        if (dc_aica_ram_free) dc_aica_ram_free(o);
        old = irq_disable();
        l3_off[s] = 0; l3_tk[s] = 0; l3_dead[s] = 0; l3_n--; l3_lost++;
        irq_restore(old);
    }
}
/* the frame dst is about to be refilled: its page (clean code) goes to a victim slot unless L2 has it */
static void l2_victim(void *dst) {
    if (!ftag) return;
    uint32_t k = (uint32_t)((uint8_t *)dst - fpool) / DC_VM_FRAME;
    if (k >= nfpool) return;
    if (ftk) l3_frame_wait(k);
    uint32_t pg = ftag[k];
    ftag[k] = 0xFFFF;
    if (pg == 0xFFFF || pg >= sizeof l2_of) return;
    int old = irq_disable();
    uint32_t s = ~0u, best = ~0u;
    if (!l2_of[pg]) for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {   /* empty slot, else the least recently used */
        if (!l2s[i] || l2_busy[i]) continue;
        if (l2_page[i] == 0xFFFF) { s = i; break; }
        if (l2_use[i] < best) { best = l2_use[i]; s = i; }
    }
    if (s == ~0u) { irq_restore(old); return; }
    if (l2_page[s] != 0xFFFF) l2_of[l2_page[s]] = 0;
    l2_page[s] = 0xFFFF; l2_busy[s]++;
    irq_restore(old);
    uint64_t t0 = timer_ns_gettime64();
    vram_copy(l2s[s], dst, DC_VM_FRAME, 0);
    old = irq_disable();
    l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1); l2_use[s] = ++l2_clock; l2_fl[s] = l2_flip; l2_busy[s]--;
    irq_restore(old);
    l2_victims++; l2_vict_ns += timer_ns_gettime64() - t0;
}
/* L2 hit: copy page pg from its slot into dst (0), or -1 when L2 does not hold it */
static int l2_get(uint32_t pg, void *dst) {
    if (pg >= sizeof l2_of) return -1;
    int old = irq_disable();
    uint32_t s = l2_of[pg];
    if (!s) { irq_restore(old); return -1; }   /* l2_of holds slot+1: test before the decrement (slot 0 hit was a miss + a leaked busy count) */
    l2_busy[--s]++;
    irq_restore(old);
    uint64_t t0 = timer_ns_gettime64();
    vram_copy(dst, l2s[s], DC_VM_FRAME, 1);
    old = irq_disable();
    if (s >= L2_HEAD) { l2_use[s] = ++l2_clock; l2_fl[s] = l2_flip; }
    l2_busy[s]--;
    irq_restore(old);
    l2_hits++; l2_hit_ns += timer_ns_gettime64() - t0;
    return 0;
}
/* Pages of another PAGED region sharing the frame pool (code overlays, src/platform/dc_overlay.c), keyed above the
 * .cold pages (key < 512). get: the frame's page leaves to an L2 victim slot (as on a .cold refill, else the frame's
 * stale tag would later file the new contents in L2 as that page), then L2 copies page `key` in (0: tagged, no disc
 * read) or -1 (untagged: the caller reads it). put: the caller's verified read of `key` is in the frame. A tagged frame
 * is filed in L2 when it is taken again, so overlay code cycles through VRAM like .cold code. */
int dc_cold_frame_get(void *dst, uint32_t key) {
    l2_victim(dst);
    if (!ftag || key < (cold_hi - cold_lo) / DC_VM_FRAME || key >= sizeof l2_of || (l2_get(key, dst) && l3_get(key, dst))) return -1;
    ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)key;
    return 0;
}
void dc_cold_frame_put(void *dst, uint32_t key) {
    if (ftag && key >= (cold_hi - cold_lo) / DC_VM_FRAME && key < sizeof l2_of) { ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)key; l3_file(key, dst); }
}
/* texture backend thread (owner of pvr_mem_*), once per flip: victim slots from the VRAM above L2_KEEP */
unsigned dc_cold_l2_grow(uint32_t vram_free) {
    unsigned n = 0;
    l2_flip++;                                            /* the idle clock of dc_cold_l2_release_idle */
    if (!l2s[0]) return 0;                                /* no L2 (no .cold or no head block) */
    for (uint32_t s = L2_HEAD; s < L2_MAX && vram_free >= L2_KEEP + L2_BLK; s++) {
        if (l2s[s]) continue;
        pvr_ptr_t p = pvr_mem_malloc(DC_VM_FRAME);
        if (!p) break;
        int old = irq_disable();
        l2_page[s] = 0xFFFF; l2_use[s] = 0; l2_fl[s] = l2_flip; l2s[s] = (uint8_t *)p; l2_nv++;
        irq_restore(old);
        vram_free -= L2_BLK; n++;
    }
    l2_grown += n; l2_count();
    return n;
}
/* free victim slots until `bytes` were released; returns the bytes released. Highest address first within a class
 * (they coalesce with each other and the top of the VRAM heap). mode 0 (dc_cold_l2_release, the movie player): any
 * slot. mode 1 (dc_cold_l2_release_idle, the texture backend before it evicts textures): slots that cost nothing --
 * empty, then a page some frame also holds (filed in L2 again when its frame is refilled). mode 2
 * (dc_cold_l2_release_keep, after the textures of retired frames and the VRAM-held ANON pages: a texture comes back
 * from RAM, a code page that left L2 from the disc, 40-200 ms): any slot, in the order empty, held by a frame, unused
 * for L2_IDLE_FLIPS flips, the rest; slots with a page no frame holds only while more than L2_FLOOR of them stay
 * (g62 DR: fragmentation retries ran before the texture evictions and drained L2 to 0 slots -> 28 page-ins in 2 s). */
static uint32_t l2_release(uint32_t bytes, int mode) {
    uint32_t got = 0;
    uint8_t inf[sizeof l2_of / 8];                        /* pages a frame holds now (racy: a stale bit costs a page-in) */
    memset(inf, 0, sizeof inf);
    if (mode && ftag) for (uint32_t k = 0; k < nfpool; k++) { uint32_t pg = ftag[k]; if (pg < sizeof l2_of) inf[pg >> 3] |= (uint8_t)(1u << (pg & 7)); }
    while (got < bytes) {
        int old = irq_disable();
        uint32_t s = ~0u, sc = 0, uniq = 0;
        for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
            if (!l2s[i]) continue;
            if (l2_busy[i]) { uniq++; continue; }
            uint32_t pg = l2_page[i], c;                  /* class: 4 empty, 3 a frame holds the page, 2 idle, 1 in use */
            if (pg == 0xFFFF) c = 4;
            else if (inf[pg >> 3] >> (pg & 7) & 1) c = 3;
            else { uniq++; c = mode == 1 ? 0 : l2_flip - l2_fl[i] >= L2_IDLE_FLIPS ? 2 : 1; }
            if (!mode) c = 1;                             /* any: address order alone */
            if (c && (c > sc || (c == sc && l2s[i] > l2s[s]))) { s = i; sc = c; }
        }
        if (s != ~0u && mode == 2 && sc <= 2 && uniq <= L2_FLOOR) { s = ~0u; l2_floor_hits++; }
        if (s == ~0u) { irq_restore(old); break; }
        uint8_t *p = l2s[s];
        if (l2_page[s] != 0xFFFF) l2_of[l2_page[s]] = 0;
        l2_page[s] = 0xFFFF; l2s[s] = NULL; l2_nv--;
        irq_restore(old);
        pvr_mem_free(p);
        got += DC_VM_FRAME; l2_released++;
        if (mode == 2 && sc == 2) l2_released_idle++;
        if (mode && sc == 3) l2_released_dup++;
    }
    l2_count();
    return got;
}
uint32_t dc_cold_l2_release(uint32_t bytes) { return l2_release(bytes, 0); }
uint32_t dc_cold_l2_release_idle(uint32_t bytes) { return l2_release(bytes, 1); }
uint32_t dc_cold_l2_release_keep(uint32_t bytes) { return l2_release(bytes, 2); }
/* dc_cold_init, before the region is added (no page mapped, the pool is free): head pages -> VRAM, read straight into
 * the pool (as many pages per disc command as the pool holds) and copied to VRAM; then the victim slots */
static void l2_init(void *pool, unsigned nframes) {
    for (uint32_t i = 0; i < L2_MAX; i++) l2_page[i] = 0xFFFF;
    if (!(ftag = malloc(nframes * sizeof *ftag))) return;
    ftk = calloc(nframes, sizeof *ftk);              /* L3 filing tickets (no L3 without it) */
    for (unsigned i = 0; i < nframes; i++) ftag[i] = 0xFFFF;
    fpool = pool; nfpool = nframes;
    uint32_t size = cold_hi - cold_lo, np = (size + DC_VM_FRAME - 1) / DC_VM_FRAME;
    uint32_t head = L2_HEAD < np ? L2_HEAD : np, pg = 0, avail = pvr_mem_available();
    pvr_ptr_t p = head ? pvr_mem_malloc(head * DC_VM_FRAME) : NULL;
    if (!p) { printf("cold: l2: no VRAM for %lu KiB (free %lu KiB)\n", (unsigned long)(head * 64), (unsigned long)(avail >> 10)); return; }
    uint64_t t0 = timer_ms_gettime64();
    while (pg < head) {
        uint32_t q = head - pg < nframes ? head - pg : nframes, off = pg * DC_VM_FRAME;
        uint32_t n = size - off < q * DC_VM_FRAME ? size - off : q * DC_VM_FRAME;
        if (dc_disc_read(&cold_file, off / 2048, (n + 2047) / 2048, pool) != 0) { printf("cold: l2: read failed\n"); break; }
        if (n < q * DC_VM_FRAME) memset((uint8_t *)pool + n, 0, q * DC_VM_FRAME - n);
        for (uint32_t i = 0; i < q; i++, pg++) {
            l2s[pg] = (uint8_t *)p + pg * DC_VM_FRAME;
            vram_copy(l2s[pg], (uint8_t *)pool + i * DC_VM_FRAME, DC_VM_FRAME, 0);
            l2_page[pg] = (uint16_t)pg; l2_of[pg] = (uint8_t)(pg + 1);
        }
    }
    l2_head = pg;
    if (!pg) { pvr_mem_free(p); return; }
    l2_fill_ms = (uint32_t)(timer_ms_gettime64() - t0);
    dc_cold_l2_grow(pvr_mem_available());
    printf("cold: l2 head %lu KiB VRAM at %p (free before %lu KiB): pages 0..%lu read in %lu ms; %lu victim slots (adaptive, keep %lu KiB free)\n",
           (unsigned long)(l2_head * 64), p, (unsigned long)(avail >> 10), (unsigned long)l2_head - 1, (unsigned long)l2_fill_ms,
           (unsigned long)l2_nv, (unsigned long)(L2_KEEP >> 10));
}

static int cold_fill(void *dst, uint32_t va, uint32_t len, void *arg) {
    (void)arg;
    uint32_t off = va - cold_lo, pg = off / DC_VM_FRAME, nsct, avail;
    int rc;
    l2_victim(dst);
    if (len == DC_VM_FRAME && l2_get(pg, dst) == 0) {   /* L2 hit */
        if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)pg;
#ifdef DC_VM_FAULTLOG
        { extern volatile uint32_t dc_vm_fault_va; printf("cold: pi %lu %08lx l2\n", (unsigned long)pg, (unsigned long)dc_vm_fault_va); }
#endif
        count_thread();
        return 0;
    }
    if (len == DC_VM_FRAME && l3_get(pg, dst) == 0) {   /* L3 hit: sound RAM -> frame */
        if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)pg;
        { extern volatile uint32_t dc_vm_fault_va; printf("cold: pi %lu %08lx l3\n", (unsigned long)pg, (unsigned long)dc_vm_fault_va); }
        count_thread();
        return 0;
    }
    /* COLD.BIN = the plain .cold image (coldpack.py): the page is read straight into the frame */
    if (off >= cold_file.size) return -1;
    avail = cold_file.size - off;
    if (avail > len) avail = len;
    nsct = (avail + 2047) / 2048;
    uint64_t t0 = timer_ns_gettime64();
    rc = cold_read(off / 2048, nsct, dst);
    fill_ns += timer_ns_gettime64() - t0; fill_sct += nsct;
#ifdef DC_COLD_DEBUG
    printf("cold: fill done rc %d first word %08lx\n", rc, (unsigned long)*(volatile uint32_t *)dst);
#endif
    if (rc != 0) { reads_failed++; return -1; }
    if (nsct * 2048 < len) memset((char *)dst + nsct * 2048, 0, len - nsct * 2048);
    pageins++;
    if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)(off / DC_VM_FRAME);
    if (len == DC_VM_FRAME) l3_file(pg, dst);         /* asynchronous: G2 DMA frame -> sound RAM */
    /* every page-in that is not an L2 hit (<= ~20/s: the disc rate) names its faulting address: gate serials then give the
     * exact code that pages from the disc (tests/mem/covphase.py --faults), not only the sampled code (profphase.py) */
    { extern volatile uint32_t dc_vm_fault_va; printf("cold: pi %lu %08lx disc\n", (unsigned long)(off / DC_VM_FRAME), (unsigned long)dc_vm_fault_va); }
#ifdef DC_VM_FAULTLOG
    {   /* test builds: page-ins per faulting address (the cold function entered, or a return / literal inside one) */
        extern volatile uint32_t dc_vm_fault_va;
        uint32_t a = dc_vm_fault_va, h = (a * 2654435761u) >> 22, k;
        for (k = 0; k < 16; k++, h = (h + 1) & 1023) {
            if (flog[h].va == a) { flog[h].n++; break; }
            if (!flog[h].n) { flog[h].va = a; flog[h].n = 1; break; }
        }
    }
#endif
    {   uint32_t pg = off / DC_VM_FRAME;   /* distinct pages ever loaded = cold working set beyond the hot list */
        if (pg < sizeof seen * 8 && !(seen[pg >> 3] & (1u << (pg & 7)))) { seen[pg >> 3] |= (uint8_t)(1u << (pg & 7)); distinct++; }
#ifdef DC_COLD_REPORT
        if (pg < sizeof seen * 8 && pin_temp[pg] < 0xFFFFu) pin_temp[pg]++;
#endif
    }
    count_thread();
    return 0;
}

#ifdef DC_COLD_REPORT   /* test builds: print the counters every DC_COLD_REPORT seconds while page-ins happen */
/* Heap touch census (test builds only; docs/MEMORY_FIT.md section 11): 64 KiB pages of the game heap block (base/size
 * at gp-0x52F4/-0x52F0, 12 descriptors at 0x00877280) holding any non-zero word. Lower bound of the RAM that a
 * demand-zero backing of the PS2 heap layout would have allocated so far (pages keep their content, like PS2). */
#define HC_W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
static uint32_t heap_hw, heap_last;
static void heap_census(int force) {
    uint32_t base = HC_W32(0x00872C7Cu), size = HC_W32(0x00872C80u);
    if (!base || !size || size > 0x4000000u) return;
    uint32_t lo = base & ~0xFFFFu, hi = (base + size + 0xFFFFu) & ~0xFFFFu, n = 0;
    static uint8_t nz[1024], ever[1024];   /* ever: page non-zero at any sample (union = pages a demand-backed heap needs) */
    uint32_t ne = 0;
    for (uint32_t p = lo, k = 0; p < hi && k < sizeof nz; p += 0x10000, k++) {
        unsigned any = 0;
        for (uint32_t q = p; q < p + 0x10000 && !any; q += 0x1000) {   /* ANON pages: read the backed ones from P1 only */
            uint32_t pa = 0; int b = dc_vm_anon_peek(q, &pa);
            if (!b) continue;
            const volatile uint32_t *w = (const volatile uint32_t *)(uintptr_t)(b < 0 ? q : pa | 0x80000000u); unsigned i = 0;
            while (i < 0x400 && !w[i]) i++;
            any = i < 0x400;
        }
        nz[k] = any; n += nz[k]; ever[k] |= nz[k]; ne += ever[k];
    }
    if (n > heap_hw) heap_hw = n;
    if (!force && n == heap_last) return;
    heap_last = n;
    printf("heapscan: block %08lx+%06lx: %lu of %lu pages non-zero (%lu KiB), high water %lu KiB, ever %lu KiB |",
           (unsigned long)base, (unsigned long)size, (unsigned long)n, (unsigned long)((hi - lo) >> 16),
           (unsigned long)(n * 64), (unsigned long)(heap_hw * 64), (unsigned long)(ne * 64));
    for (int h = 0; h < 12; h++) {   /* heap h: pages non-zero now / ever / spanned, in the CURRENT layout */
        uint32_t b = HC_W32(0x00877280u + h * 0x30), s = HC_W32(0x00877280u + h * 0x30 + 4), c = 0, e = 0, t = 0;
        for (uint32_t p = b & ~0xFFFFu; p < b + s && p >= lo && p < hi; p += 0x10000) {
            t++; c += nz[(p - lo) >> 16]; e += ever[(p - lo) >> 16];
        }
        printf(" %d:%lu/%lu/%lu", h, (unsigned long)c, (unsigned long)e, (unsigned long)t);
    }
    printf("\n");
    dc_vm_anon_report();   /* ANON (demand-backed PS2 memory): pages backed, zero-fill time, misses */
    extern void dc_heaprel_report(void) __attribute__((weak));
    if (dc_heaprel_report) dc_heaprel_report();   /* game heap -> ANON frame release (src/mem/dc_heaprel.c) */
}
static void *reporter(void *a) {
    (void)a;
    uint32_t last = 0;
    for (;;) {
        thd_sleep(DC_COLD_REPORT * 1000);
        if (pageins != last) { last = pageins; dc_cold_stats(); }
        heap_census(0);
    }
    return NULL;
}
#endif

uint32_t dc_cold_pageins(void) { return pageins; }   /* dc_hud: page-ins since boot */

/* Always on: one line every 2 s while page-ins happen ("cold: rate 3.5 pi/s (7 in 2.0 s, total 412, fill 21934 ms)"), so
 * every serial log shows the paging rate of each phase (steady phases should print nothing). */
/* Gameplay cluster (memory plan item 6, i12: the whole cluster [__cold_tier_play, __cold_tier_menu), core first, up to the pin
 * limit; with 32 frames 20 pin, so stage play runs without frame thrash). Gameplay core: .cold tiers fixed at build time (coldsplit.py symbols __cold_tier_NAME from the
 * "#tier" lines of src/mem/cold_order.txt, tests/mem/coldtiers.py). [__cold_tier_play, __cold_tier_night) = code run in
 * at least half of the steady day-stage gameplay windows, [__cold_tier_night, __cold_tier_pt) = the same for night
 * (Werehog) stages, not already in the day core (__cold_tier_pt starts the gameplay code the menus share, which is not
 * core: without a pt tier the night core ends at __cold_tier_play2). Both lie in the L2 head (VRAM, read at boot), as do the rest of the
 * gameplay cluster, the menu loops and the stage-load code: pinning reads no disc. When gameplay starts (mode word
 * 0x0087099C = 4 = MActionSonic after another mode, boot also starts at 4, and the action mode's state word
 * [0x00872CAC]+0x1C = 8 = play), this thread copies the core of that stage type into frames and pins them (dc_vm_pin;
 * night: its own core first, then the day core, which holds the shared engine code), up to the pin limit; anything
 * else (load states 1-7, a restart, any other mode) unpins them, so the stage load keeps every frame for the load
 * code. Stage type: the stage record's night flag (0x0087F7C4, 1 = night), the same for every stage. */
extern char __cold_tier_play[] __asm__("__cold_tier_play") __attribute__((weak));
extern char __cold_tier_night[] __asm__("__cold_tier_night") __attribute__((weak));
extern char __cold_tier_play2[] __asm__("__cold_tier_play2") __attribute__((weak));
extern char __cold_tier_pt[] __asm__("__cold_tier_pt") __attribute__((weak));
extern char __cold_tier_menu[] __asm__("__cold_tier_menu") __attribute__((weak));
extern unsigned dc_overlay_hot_pages(uint32_t *va, unsigned max) __attribute__((weak));   /* src/platform/dc_overlay.c */
#define MODE_VA     0x0087099Cu
#define MODE_ACTION 4u
#define NIGHT_VA    0x0087F7C4u
#define MS_PTR_VA   0x00872CACu                               /* action mode object; +0x1C = its state word */
#define MS_PLAY     8u
static uint32_t core_pinned, core_pages, core_night;
static uint32_t game_word(uint32_t va, int *ok) {             /* a PS2 data-window word without backing a page */
    uint32_t m = 0;
    int k = dc_vm_peek(va, &m, 4);
    *ok = 1;
    if (k == 1 || (k < 0 && dc_vm_owns(va))) m = *(volatile uint32_t *)(uintptr_t)va;
    else if (k) *ok = 0;
    return m;
}
#define PW_MAX 24u   /* pages listed at stage entry: core first, then the rest of the gameplay cluster (pinned up to the
                      * pin limit, frames - DC_VM_PIN_SPARE; past it they are only copied in and the clock keeps them) */
static void play_watch(void) {
    static uint32_t other, next, tries, active, pg[PW_MAX];
    if (!__cold_tier_play || !__cold_tier_night || !__cold_tier_play2 || !cold_lo) return;
    int ok;
    uint32_t m = game_word(MODE_VA, &ok);
    if (!ok) return;
    uint32_t d0 = (uint32_t)(uintptr_t)__cold_tier_play & ~(DC_VM_FRAME - 1), d1 = (uint32_t)(uintptr_t)__cold_tier_night;
    uint32_t n0 = d1 & ~(DC_VM_FRAME - 1), n1 = (uint32_t)(uintptr_t)(__cold_tier_pt ? __cold_tier_pt : __cold_tier_play2);
    uint32_t e = __cold_tier_menu ? ((uint32_t)(uintptr_t)__cold_tier_menu + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1) : n1;   /* cluster end */
    if (e < n1) e = n1;
    uint32_t ms = 0, mp = m == MODE_ACTION ? game_word(MS_PTR_VA, &ok) : 0;
    if (mp && ok) ms = game_word(mp + 0x1C, &ok);
    if (m != MODE_ACTION || !ok || ms != MS_PLAY) {           /* not in gameplay: release the core */
        if (m && m != MODE_ACTION) other = 1;
        if (core_pinned) {
            dc_vm_pin(d0, e - d0, 0);
            for (uint32_t k = 0; k < core_pages; k++) if (pg[k] < d0 || pg[k] >= e) dc_vm_pin(pg[k], 1, 0);   /* overlay hot pages */
        }
        if (active) { printf("cold: play end\n"); l3_adapt_reset(); }   /* tests/mem/faultphase.py: stage play spans */
        core_pinned = 0; active = 0;
        return;
    }
    if (!other) return;
    if (!active) {                                            /* stage entry: the page list of this stage type */
        active = 1; next = 0; tries = 0; core_pages = 0;
        core_night = game_word(NIGHT_VA, &ok) == 1 && ok;
        printf("cold: play start%s\n", core_night ? " (night)" : "");
        l3_adapt_reset();
        /* the resident overlays' hot blocks first (ENM_NIGH at night: ovl_fill refilled its hot page at every eviction) */
        if (dc_overlay_hot_pages) core_pages = dc_overlay_hot_pages(pg, PW_MAX / 4);
        if (core_night)
            for (uint32_t va = n0; va < n1 && core_pages < PW_MAX; va += DC_VM_FRAME) pg[core_pages++] = va;
        for (uint32_t va = d0; va < e && core_pages < PW_MAX; va += DC_VM_FRAME) {   /* day core, then pt + play2 */
            uint32_t k = 0;
            while (k < core_pages && pg[k] != va) k++;
            if (k == core_pages) pg[core_pages++] = va;   /* not listed yet (the night pages, n0 shared with the core) */
        }
    }
    while (next < core_pages && tries < 64) {                /* copy in (L2 head) and pin, one page at a time */
        uint32_t va = pg[next];
        (void)*(volatile uint32_t *)(uintptr_t)va;
        tries++;
        if (dc_vm_pin(va, 1, 1)) { core_pinned++; next++; }
        else if (dc_vm_resident(va)) next++;                  /* resident, not pinnable (pin limit): the clock keeps it */
    }
}
static void *rate_reporter(void *a) {
    (void)a;
    uint32_t last = 0, last_h = 0, last_l3 = 0, tick = 0;
    uint64_t t0 = timer_ms_gettime64();
    for (;;) {
        thd_sleep(250);
        play_watch();
        if (++tick & 7) continue;
        l3_grow();
        l3_adapt();
        uint32_t n = pageins, h = l2_hits + l3_hits; uint64_t t1 = timer_ms_gettime64();
        if (n != last || h != last_h) {
            last_h = h;
            uint32_t d = n - last, ms = (uint32_t)(t1 - t0);
            printf("cold: rate %lu.%lu pi/s (%lu in %lu ms, total %lu, fill %lu ms, %lu us each) | l2 hits %lu (%lu us each) victims %lu (%lu us each) slots %lu+%lu (min %lu max %lu, grown %lu released %lu, idle %lu, dup %lu, floor %lu) core %lu/%lu pinned%s\n",
                   (unsigned long)(d * 1000 / ms), (unsigned long)(d * 10000 / ms % 10), (unsigned long)d, (unsigned long)ms,
                   (unsigned long)n, (unsigned long)(fill_ns / 1000000), (unsigned long)(n ? fill_ns / 1000 / n : 0), (unsigned long)l2_hits,
                   (unsigned long)(l2_hits ? l2_hit_ns / 1000 / l2_hits : 0), (unsigned long)l2_victims,
                   (unsigned long)(l2_victims ? l2_vict_ns / 1000 / l2_victims : 0), (unsigned long)l2_head, (unsigned long)l2_nv,
                   (unsigned long)(l2_nv_min == ~0u ? 0 : l2_nv_min), (unsigned long)l2_nv_max, (unsigned long)l2_grown, (unsigned long)l2_released,
                   (unsigned long)l2_released_idle, (unsigned long)l2_released_dup, (unsigned long)l2_floor_hits, (unsigned long)core_pinned, (unsigned long)core_pages, core_night ? " (night)" : "");
            if (l3_n || l3_hits || l3_files || l3_bad) printf("cold: l3 %lu.%lu hits/s (%lu in %lu ms, total %lu, %lu us each) files %lu (skipped %lu, queue full; %lu paused%s) slots %lu "
                   "(grown %lu, released %lu)%s\n", (unsigned long)((l3_hits - last_l3) * 1000 / ms), (unsigned long)((l3_hits - last_l3) * 10000 / ms % 10),
                   (unsigned long)(l3_hits - last_l3), (unsigned long)ms, (unsigned long)l3_hits,
                   (unsigned long)(l3_hits ? l3_hit_ns / 1000 / l3_hits : 0), (unsigned long)l3_files, (unsigned long)l3_skips,
                   (unsigned long)l3_paused, l3_pause ? ", no hits: filing off" : "",
                   (unsigned long)l3_n, (unsigned long)l3_grown, (unsigned long)l3_lost,
                   l3_bad ? " OFF (read-back mismatch)" : "");
            last_l3 = l3_hits;
            l2_nv_min = l2_nv_max = l2_nv;
            last = n;
        }
        t0 = t1;
    }
    return NULL;
}

/* dc_psmem sizes the PS2 heap from the free KOS heap: it calls this first (weak ref), so the frame pool is taken
 * before the heap and the KOS reserve stays intact (a pool allocated after the heap fails on 16 MiB: the heap's
 * 1 MiB alignment slack and the free-list fragments are counted as free but cannot hold a 1 MiB pool). */
static void *pre_pool;
static unsigned pre_n;
int dc_cold_prealloc(unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    if (!pre_pool && (pre_pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME))) pre_n = nframes;
    return pre_pool ? 0 : -1;
}

int dc_cold_contains(uint32_t addr) { return addr - cold_lo < cold_hi - cold_lo; }

int dc_cold_init(const char *path, unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    cold_lo = (uint32_t)(uintptr_t)__cold_start;
    cold_hi = (uint32_t)(uintptr_t)__cold_end;
    if (dc_disc_open(path, &cold_file) != 0) { printf("cold: %s missing\n", path); return -1; }
    if (cold_file.size != cold_hi - cold_lo) {          /* COLD.BIN = the plain .cold image of this ELF (coldpack.py) */
        printf("cold: %s is %lu bytes, .cold %lu (stale COLD.BIN?)\n", path, (unsigned long)cold_file.size,
               (unsigned long)(cold_hi - cold_lo));
        return -1;
    }
    void *pool = pre_pool && pre_n == nframes ? pre_pool : NULL;
    if (!pool) { free(pre_pool); pre_pool = NULL; pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME); }
    if (!pool) { printf("cold: no memory for %u frames\n", nframes); return -1; }
    if (dc_vm_init(pool, nframes) != 0) return -1;
    l2_init(pool, nframes);
    dc_vm_noblock_thread("gdrom");                       /* dc_disc reader: a page-in there would wait for itself */
    uint32_t size = (cold_hi - cold_lo + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1);
    if (dc_vm_add_paged(cold_lo, size, NULL, cold_fill, NULL) != 0) { printf("cold: add_paged failed\n"); return -1; }
    /* Stacks: a rate line (printf) plus play_watch's page touches (a cold-code or dropped-page fault runs the pager on
     * this stack, ~3 KiB) need far less than the KOS default 32 KiB: 12 KiB (cold-rate 8 KiB: g57 high water 908 B), canary-guarded (docs/MEMORY_FIT.md 21,
     * i14; PROF builds print the high water as "stk: cold-rate"). */
#ifdef DC_COLD_REPORT
    { static const kthread_attr_t at = { .create_detached = true, .stack_size = 12288, .prio = PRIO_DEFAULT, .label = "cold-report" };
      dc_thd_create(&at, reporter, NULL); }
#endif
    { static const kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = PRIO_DEFAULT, .label = "cold-rate" };
      dc_thd_create(&at, rate_reporter, NULL); }
    printf("cold: .cold %#lx..%#lx (%lu KiB) paged from %s (plain image), %u x 64 KiB frames\n", (unsigned long)cold_lo,
           (unsigned long)cold_hi, (unsigned long)((cold_hi - cold_lo) >> 10), path, nframes);
    return 0;
}

void dc_cold_stats(void) {
    printf("cold: pageins %lu (distinct pages %lu = %lu KiB, fill %lu us total), evictions %lu, resident TLB reloads %lu, read errors %lu, fatal %lu\n",
           (unsigned long)pageins, (unsigned long)distinct, (unsigned long)(distinct * 64),
           (unsigned long)(dc_vm_stats.thread_fill_ns / 1000), (unsigned long)dc_vm_stats.evictions,
           (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)reads_failed, (unsigned long)dc_vm_stats.fatal);
    for (int i = 0; i < 8 && by_thread[i].label; i++) printf("cold: pageins on thread '%s': %lu\n", by_thread[i].label, (unsigned long)by_thread[i].n);
#ifdef DC_COLD_REPORT
    {   uint32_t np = (uint32_t)((cold_hi - cold_lo + DC_VM_FRAME - 1) / DC_VM_FRAME);
        if (np > sizeof seen * 8) np = sizeof seen * 8;
        for (uint32_t i = 0; i < np; i += 16) {            /* "cold: temp FIRST: c c c ..." (16 pages per row) */
            char line[16 * 6 + 24];
            int k = snprintf(line, sizeof line, "cold: temp %lu:", (unsigned long)i);
            for (uint32_t j = i; j < np && j < i + 16; j++) k += snprintf(line + k, sizeof line - (size_t)k, " %u", pin_temp[j]);
            printf("%s\n", line);
        }
    }
#endif
#ifdef DC_VM_FAULTLOG
    {   char line[200]; int k = 0;
        for (int i = 0; i < 1024; i++) if (flog[i].n) {
            if (!k) k = snprintf(line, sizeof line, "cold: faults");
            k += snprintf(line + k, sizeof line - (size_t)k, " %lx:%lu", (unsigned long)flog[i].va, (unsigned long)flog[i].n);
            if (k > 160) { printf("%s\n", line); k = 0; }
        }
        if (k) printf("%s\n", line);
    }
#endif
    if (pageins)
        printf("cold: disc pageins %lu: sectors %lu, fill %lu us = %lu us per page-in | l2 hits %lu, victims %lu, slots %lu head + %lu victims\n",
               (unsigned long)pageins, (unsigned long)fill_sct, (unsigned long)(fill_ns / 1000), (unsigned long)(fill_ns / 1000 / pageins),
               (unsigned long)l2_hits, (unsigned long)l2_victims, (unsigned long)l2_head, (unsigned long)l2_nv);
#ifdef DC_COLD_REPORT
    heap_census(1);
#endif
}
