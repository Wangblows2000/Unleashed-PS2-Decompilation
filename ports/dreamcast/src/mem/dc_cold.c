/* dc_cold: disc-backed demand paging of cold translated code (see dc_cold.h, docs/MEMORY_FIT.md). */
#include "dc_cold.h"
#include "../platform/dc_crumb.h"
#include "../pvr/dc_stats.h"
#include "dc_vmem.h"
#include "../platform/dc_disc.h"
#include "dc_fileorder.h"
#include "../platform/dc_hwwatch.h"
#include "dc_lzp.h"
#include "dc_vramrd.h"   /* VRAM -> RAM in cache-line bursts */
#include "dc_pvrmem.h"   /* VRAM: L2 blocks from the top (DC_PVRMEM_TOP) */
#include "../platform/dc_overlay.h"   /* window VA / L2 keys of overlay pages (play_hot) */
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <kos/thread.h>
#include <kos/sem.h>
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
/* page pg into the frame: its CLZ1 sectors (or the plain image's) at the front of the dc_disc queue, decoded in place
 * (src/mem/dc_lzp.c); sectors read or -1 */
extern uint32_t dc_overlay_packed(uint32_t key) __attribute__((weak));   /* src/platform/dc_overlay.c */
extern int dc_overlay_unpack(uint32_t key, void *dst) __attribute__((weak));
extern volatile uint32_t dc_vm_ahead_stop;               /* src/mem/dc_vmem.c */
static volatile uint32_t play_on;                        /* below */
static int cold_read(uint32_t pg, void *buf) {
#ifdef DC_COLD_DEBUG
    printf("cold: read page %lu buf %p\n", (unsigned long)pg, buf);
#endif
    if (play_on) dc_vm_ahead_stop = 1;                    /* a run of read-aheads (dc_vmem.c ra_pass) does not go on behind it with another seek */
    return dc_lzp_read_page(&cold_file, pg, buf, 1);
}
/* ---- L2: spare PVR texture RAM as a second-level page cache (docs/MEMORY_FIT.md sections 18, 19) ----
 * On hardware every disc page-in is a GD-ROM seek (70-200 ms): a working set larger than the frame pool must not
 * cycle through the disc. L2 = 64 KiB page images in VRAM:
 *  - head (slots 0..L2_HEAD-1 = .cold pages 0..L2_HEAD-1, one pvr_mem block): the co-access order
 *    (src/mem/cold_order.txt) puts the code of the steady phases there (title, attract, file select, stage gameplay
 *    core). Read once at dc_cold_init through the still unused frame pool, never replaced;
 *  - victims (the other slots, one 64 KiB pvr_mem block each): a page >= L2_HEAD whose frame is taken by the clock
 *    is copied into a victim slot if it is due back sooner than that slot's page (admission below), so pages cycle
 *    through VRAM, not the disc (level-agnostic).
 *    ADAPTIVE: the victims take the free VRAM above a margin (dc_cold_l2_grow, called by the texture backend once per
 *    flip, the only thread that calls pvr_mem_*). Texture pressure (src/pvr/gs_pvr.c vram_alloc) takes slots back in
 *    cost order: slots that hold nothing unique first (empty, or a page some frame also holds:
 *    dc_cold_l2_release_idle), then re-creatable textures and VRAM-held ANON pages, then code pages, those unused for
 *    L2_IDLE_FLIPS flips first (dc_cold_l2_release_keep); never below L2_FLOOR victim slots (empty ones count: they
 *    take the pages the frame clock evicts). The victims do not regrow into VRAM the textures need again the next frame
 *    (ws-page night 0x42, p5n42: 1225 grown / 1217 released in one window, the slots at 0, 185 of 235 disc page-ins
 *    re-reads): the grow margin is L2_KEEP plus what everything else held at its peak in the last L2_WIN..2 * L2_WIN flips beyond
 *    what it holds now (dc_pvrmem_other_peak: measured). Until hw-thrash the margin was the sum of all bytes texture
 *    pressure had taken, up to 2 MiB, also those that stayed allocated (counted twice), and fell only after 256 flips
 *    without pressure, one slot per 16: at 1-3 updates a second the cache stood at its floor for minutes beside free VRAM
 *    while the pages of every update came from the disc, which kept the stage at 1-3 updates a second (night 0x54, 0x4E). The movie player takes any slot
 *    (dc_cold_l2_release, src/movie/dc_movie.c).
 * A page-in of a page held in L2 is a VRAM -> frame copy: no disc access. VRAM is written and read in 32-byte cache-line
 * bursts (dc_vramrd.h; no store queues, so no interplay with TA submission), interrupts masked per 256-byte block while
 * FPSCR.SZ = 1. Slot bookkeeping is done with interrupts masked (page-ins come from several threads, the release from
 * the texture backend); a slot being copied is busy and is neither reused nor freed. */
#define L2_HEAD  22u                         /* pinned head pages: the gameplay tiers, menu loops and stage loads (i15: 21, the
                                              * g67 fault functions; i16: 22, the g75 L2-hit functions + DR PROF set) */
#define L2_MAX   128u                        /* slot table (8 MiB: never the limit) */
#define L2_KEEP  (256u << 10)                /* least free VRAM the victims leave to the texture allocators */
#define L2_WIN    8u                         /* a bucket of the demand peak (two are kept): at least this many flips ... */
#define L2_WIN_MS 1000u                      /* ... and this long, or four times as long. A need that comes back later costs some slots given back once
                                              * per bucket. (8 flips alone were 19 s in the boss of mission 103: 8 slots, pages from the disc, beside 1.5 MiB free) */
#define L2_BLK   (DC_VM_FRAME + 64u)         /* VRAM taken per victim slot, with the pvr_mem chunk overhead */
static uint8_t *l2s[L2_MAX];                 /* slot -> VRAM (NULL = no block); [0, l2_head) = head block */
static uint32_t l2_head, l2_nv;              /* head slots filled, victim slots held */
#define FK_BASE  512u                        /* L2 keys: .cold pages, overlay pages (DC_OVL_L2KEY), then file pages (dc_cold_file_*) */
#define FK_N     96u                         /* file pages known at a time (more than the victim slots: a key without a slot is reusable) */
static uint8_t l2_of[FK_BASE + FK_N];        /* key -> slot + 1 (0 = not in L2); .cold <= 512 pages (seen[]) */
static uint16_t l2_page[L2_MAX];             /* slot -> page (0xFFFF = empty) */
static uint32_t l2_use[L2_MAX], l2_clock;    /* victim LRU stamps */
static uint32_t l2_fl[L2_MAX], l2_flip;     /* last use of a victim slot (filed or copied into a frame), in flips */
#define L2_IDLE_FLIPS 64u                    /* dc_cold_l2_release_keep: code pages unused for this many flips go first
                                              * (game frames, not wall time: the old 2 s were 2-20 frames at the current
                                              * frame rates, so pages of the stage loop looked idle and went before textures) */
#define L2_FLOOR 8u                          /* victim slots texture pressure always leaves (modes 1/2, spans): a code page
                                              * the clock evicts with no slot to take it comes back from the disc */
static uint8_t l2_busy[L2_MAX];              /* copies in progress */
static uint16_t *ftag;                       /* frame -> page it holds (0xFFFF = none) */
static uint8_t *fpool;                       /* the frame pool (ftag index = (dst - fpool) / DC_VM_FRAME) */
static uint32_t nfpool;
static uint32_t l2_span;                     /* slots freed as runs (dc_cold_l2_release_span) */
static uint32_t l2_hits, l2_victims, l2_fill_ms, l2_grown, l2_released, l2_released_idle, l2_released_dup, l2_floor_hits, l2_nv_min = ~0u, l2_nv_max;
static uint64_t l2_hit_ns, l2_vict_ns;
/* Victim admission (i15, scan resistant): LRU victims kept ~0 hits on a cyclic working set slightly larger than the
 * unpinned frames + victim slots (g62 late night, per 6 s: 119 disc page-ins, 66 L2 hits, 131 victim copies): every
 * slot was refiled before its page came back. Now a frame's page takes a slot only if it is expected back sooner than
 * the page in that slot. Per page: the fault clock (page-ins, .cold and overlays) at its last page-in and the page-ins
 * between its last two (its period); its next page-in is expected at last + period. The slot offered is an empty one,
 * else the one whose page is expected latest: no period or overdue by half a period (its cycle stopped: a phase
 * change frees the slots within one period) first, ties least recently used. A page seen once has no period: it takes
 * only empty or expendable slots (insert on the second eviction: one-shot load / scan pages do not flush the set).
 * A cycle of W pages through F frames and C slots then keeps hitting the C slots instead of none (tests/mem/l2sim.py:
 * W 50, F 17, C 24: 72% L2 hits, LRU 0%; W 40: 99%, LRU 50%). */
static uint32_t l2_fc;                       /* fault clock: page-ins (.cold + overlays) */
static uint16_t l2_last[FK_BASE + FK_N];                /* low 16 bits of the fault clock at the page's last page-in (0 = none) */
static uint16_t l2_per[FK_BASE + FK_N];                 /* page-ins between its last two page-ins (0 = unknown) */
static volatile uint32_t l2_short;            /* in play a code page found no slot, or took one from code that is more than a guess (the event tier): dc_cold_l2_grow looks for a block.
                                              * Not only from pages that ran: replayed, 0x24's two parts then read 12 pages again instead of 24 (49 without more slots) */
static uint32_t l2_want;                     /* .. and the compressed store had none: the raw tier is to give one (dc_cold_l2_spare) */
static uint32_t l2_refused;                  /* evictions not filed: the slots hold pages due sooner */
static uint8_t fk_gen[FK_N], fk_now;         /* stage / scene load (warm_load) a file page was last filed or asked for in */
static uint8_t fk_pl[FK_N];                  /* the game's asks since the play start: 1 = one, no slot held it (it may never come back); 2 = a hit or a second one */
#define FK_MANY 4u                           /* so many different pages asked for in a play: this stage does come back for the file pages of its load */
static struct { uint32_t sa, eo; } fk_ask[FK_MANY];   /* the first of them (by name: a key can be given away and come back) */
static uint32_t fk_npl;                      /* entries of fk_ask */
static uint8_t fk_ls[FK_N];                  /* in the stage's list of pages a play asks for (dc_fileorder.h) */
static uint8_t fk_ah[FK_N];                  /* read ahead, the game has not asked for it: its slot counts as free (l2_held) */
static uint8_t cd_gen[FK_BASE];              /* the same of a .cold / overlay page's last page-in */
static void l2_note(uint32_t pg) {           /* a page-in of pg (fills are serialised: pager) */
    uint32_t c = ++l2_fc;
    if (pg >= sizeof l2_of) return;
    if (pg < sizeof cd_gen) cd_gen[pg] = fk_now;
    if (l2_last[pg]) { uint32_t d = (uint16_t)(c - l2_last[pg]); l2_per[pg] = (uint16_t)(d ? d : 0xFFFFu); }
    l2_last[pg] = (uint16_t)c ? (uint16_t)c : 1u;
}
static uint8_t fk_in[FK_N];                  /* 1: an ANON frame holds the page too (dc_cold_file_held): its slot is a spare copy */
static uint32_t l2_dupt;                     /* slots taken from a page some frame holds too (l2_file) */
static uint32_t warm_pg, warm_n, vu_pg, vu_n;   /* .cold pages of the next and warm tiers and of the gameplay VU1 microcode (tiers_init) */
static uint32_t ovl_k0, ovl_n;                /* L2 keys of the resident enemy overlay's pages, while a play sweeps (next_keep) */
static uint32_t next_pg, next_n;             /* pages of the next tier past the head: stage play code outside the pinned tiers (next_keep) */
static uint32_t l2_ceded[FK_BASE / 32];       /* code pages whose slot went to the data pages in this play: the sweep reads them again only into a spare one */
static uint32_t ev_pg, ev_n;                 /* pages of the event tier: play code that runs only when something happens (next_keep) */
static uint32_t vm_pg, vm_n;                 /* pages behind the plays' microcode: ranked programs that some stages and bosses run (tier load); with the event tier, before it */
static inline int ev_has(uint32_t pg) { return pg - ev_pg < ev_n || pg - vm_pg < vm_n; }
static uint8_t play_pi[FK_BASE];             /* page-ins in play since the load (play_count; a miss does not end the count) */
static volatile uint32_t play_on;
static volatile uint32_t left;                /* a stage was played and nothing is loaded since (its heaps are about to be freed) */
static volatile uint32_t miss;                /* out of play by a fall or a death (state 10): back in the same play without a load. The ranks and sets of the play stay */
static inline uint32_t in_play(void) { return play_on | miss; }
/* a load or a play begins: the periods measured so far say nothing about it (load code comes back once a stage: a period of ~300 page-ins, and the
 * clock hardly moves in play, so it held its slot for the whole play in front of the file pages) */
static void l2_phase(void) { memset(l2_last, 0, sizeof l2_last); memset(l2_per, 0, sizeof l2_per); }
static void pk_play(void);
static void l2_play_start(void) {
    static uint32_t gen = ~0u;
    memset(fk_pl, 0, sizeof fk_pl); fk_npl = 0; pk_play(); memset(l2_ceded, 0, sizeof l2_ceded);
    if (gen == fk_now) return;                                /* after a miss: back in play without a load. The stage's periods are still right, and it runs the same code:
                                                               * forgotten here and in the fade, pages the play had run came from the disc again (0x24: 12 of them after two restarts) */
    gen = fk_now; l2_phase(); memset(play_pi, 0, sizeof play_pi);
}
/* page-ins until pg's expected next page-in; ~0 = unknown or overdue. The pages without a period, first the one whose loss costs most:
 * a page of the stage's list (dc_fileorder.h) the play has not asked for yet: in the load before all others, so that it is still in VRAM when
 * the play asks, in play after the code paged in since it began (one read ahead in play: after the next tier); a file page dropped since this load (its return is 2-3 drive commands, a code page's one), in play only if this play hit it or asked twice (night
 * 0x4E: 13-52 hits a play; other stages 0-3, of 30 pages filed in the load); in play, code paged in in play since the load (play_pi; a page in use that never left its
 * frame does not count until it comes back once); the next tier (in the load
 * too: its last update runs some of it); in play, the other file pages of the load; then the head, the microcode and what ran since this load began (a stage's own objects: their constructors run in the load,
 * the rest of their class is on the same pages of the rare tier). Once a play has asked for FK_MANY file pages, the ones it has not asked for go before the next
 * tier: no stage is known to do both. A period counts within a load or a play only (l2_phase). The warm tier is the code of loads and talk scenes, but also what
 * builds the objects of the next part of a stage: outside play with those, in play (a miss is part of it) with the next tier (behind the file pages it went first, and
 * came back one seek a page when the play moved on). Between a stage and the next load the enemy overlay's pages keep their rank: most stage changes load the
 * same overlay again. In play the event tier is only a guess, read ahead when the drive has nothing else: it goes before all of these but the file pages not
 * asked for, and the raw tier of the data pages takes its slots at once (dc_cold_l2_give). */
enum { DUE_LIST_LOAD = 0x7FF7, DUE_FILE, DUE_RAN, DUE_LIST, DUE_NEXT, DUE_AHEAD, DUE_EVENT, DUE_FILE_IDLE, DUE_LAST };   /* ranks of pages without a period, first the one whose loss costs most */
static uint32_t l2_due(uint32_t pg) {
    const uint32_t in = in_play();
    uint32_t per = l2_per[pg], age = (uint16_t)(l2_fc - l2_last[pg]);   /* 16 bits: ~30 min of page-ins at night rates */
    if (!per || per == 0xFFFFu || age > per + per / 2 + 8) {
        if (pg >= FK_BASE) { const uint32_t k = pg - FK_BASE; return fk_gen[k] != fk_now ? ~0u : fk_ls[k] && !fk_pl[k] ? (!in ? DUE_LIST_LOAD : fk_ah[k] ? DUE_AHEAD : DUE_LIST) : fk_ah[k] ? ~0u : !in || fk_pl[k] > 1 ? DUE_FILE : !fk_pl[k] && fk_npl >= FK_MANY ? DUE_LIST : DUE_FILE_IDLE; }
        if (left && pg - vu_pg < vu_n) return 0;          /* the play's microcode after a play: a restart wants it at once (3 disc reads in its first updates, 0.13 s) */
        if (in && play_pi[pg]) return DUE_RAN;
        if (pg - next_pg < next_n || (in && (pg - warm_pg < warm_n || pg - vu_pg < vu_n))) return DUE_NEXT;
        if (pg < L2_HEAD || pg - vu_pg < vu_n || pg - warm_pg < warm_n) return DUE_LAST;
        if (in && ev_has(pg)) return DUE_EVENT;
        if (in && pg - ovl_k0 < ovl_n) return DUE_AHEAD;   /* enemies that did not appear yet: in one update up to three of these pages came from the disc */
        return (in || (left && pg >= DC_OVL_L2KEY)) && cd_gen[pg] == fk_now ? DUE_LAST : ~0u;
    }
    return per > age ? per - age : 0;
}
/* Stage play page-ins per page, every source (pinning copies, L2 head and victim hits, disc), since "cold: play start":
 * printed every 16 s of play and at play end ("cold: play pages N: PAGE:COUNT ..."), so a gate serial names the whole
 * play set, head hits included (the "cold: pi" lines name only the disc and victim page-ins). 8-bit saturating. */
/* L2 page-ins by (page, faulting address), printed as "cold: pl PAGE:VA:N ..." lines with each 2 s rate line and at
 * stage play start / end (F1: one serial line per L2 page-in cost ~27 us of emulated serial each, g88 night ~20/s;
 * the disc page-ins keep their own "cold: pi PAGE VA disc" line). A full table falls back to the per-line format; in the TLB-miss
 * exception (cold_part) the entry is lost: a print there would wait for good for a thread that holds the stdout lock. */
#define PL_N 128u
static struct { uint32_t va; uint16_t pg, n; } pl[PL_N];
static uint32_t pl_used;
static void pl_add(uint32_t pg, uint32_t va) {
    int old = irq_disable();
    uint32_t h = ((va >> 1) * 2654435761u) >> 25, k;
    for (k = 0; k < 8; k++, h = (h + 1) & (PL_N - 1)) {
        if (pl[h].n && pl[h].va == va && pl[h].pg == pg && pl[h].n < 0xFFFFu) { pl[h].n++; break; }
        if (!pl[h].n) { pl[h].va = va; pl[h].pg = (uint16_t)pg; pl[h].n = 1; pl_used++; break; }
    }
    irq_restore(old);
    if (k == 8 && !irq_inside_int()) printf("%s: pi %lu %08lx l2\n", pg >= DC_OVL_L2KEY ? "ovl" : "cold", (unsigned long)pg, (unsigned long)va);
}
static void pl_flush(void) {   /* reporter thread */
    static struct { uint32_t va; uint16_t pg, n; } t[PL_N];
    int old = irq_disable();
    uint32_t m = pl_used;
    if (m) { memcpy(t, pl, sizeof pl); memset(pl, 0, sizeof pl); pl_used = 0; }
    irq_restore(old);
    if (!m) return;
    char line[176];
    for (uint32_t ov = 0; ov < 2; ov++) {                /* pages of the overlays apart, "ovl: pl", for tools/overlays.py's hot list */
    const char *tag = ov ? "ovl: pl" : "cold: pl";
    int k = snprintf(line, sizeof line, "%s", tag);
    for (uint32_t i = 0; i < PL_N; i++) {
        if (!t[i].n || (t[i].pg >= DC_OVL_L2KEY) != ov) continue;
        k += snprintf(line + k, sizeof line - (size_t)k, " %u:%08lx:%u", (unsigned)t[i].pg, (unsigned long)t[i].va, (unsigned)t[i].n);
        if (k > 150) { printf("%s\n", line); k = snprintf(line, sizeof line, "%s", tag); }
    }
    if (k > 8) printf("%s\n", line);
    }
}
#ifndef DC_NOSTATS
/* "fp: STAGE SECTOR:OFFSET ..": the file pages the game waited for the disc for, in order, from "cold: play start" on (countdown too; repeats
 * stay): start sector of the AFS entry, offset of the page in its unpacked bytes. Input of coldall.py --files. Decimal, stage as 0xNN. */
#define FP_N 32u
static struct { uint32_t sa, eo; } fp_q[FP_N];
static uint32_t fp_n, fp_lost, fp_stage;
void dc_cold_file_missed(uint32_t sa, uint32_t eo) {     /* dc_vmem.c, before the read */
    if (!play_on) return;
    int old = irq_disable();
    if (fp_n < FP_N) { fp_q[fp_n].sa = sa; fp_q[fp_n].eo = eo; fp_n++; } else fp_lost++;
    irq_restore(old);
}
static void fp_flush(void) {   /* reporter thread */
    static uint32_t t[FP_N][2];
    if (!fp_n) return;
    int old = irq_disable();
    const uint32_t n = fp_n, lost = fp_lost;
    memcpy(t, fp_q, n * sizeof t[0]); fp_n = fp_lost = 0;
    irq_restore(old);
    char line[176];
    int k = 0;
    for (uint32_t i = 0; i < n; i++) {
        if (!k) k = snprintf(line, sizeof line, "fp: 0x%02lx", (unsigned long)fp_stage);
        k += snprintf(line + k, sizeof line - (size_t)k, " %lu:%lu", (unsigned long)t[i][0], (unsigned long)t[i][1]);
        if (k > 150 || i == n - 1) { printf("%s\n", line); k = 0; }
    }
    if (lost) printf("cold: fp 0x%02lx lost %lu\n", (unsigned long)fp_stage, (unsigned long)lost);
}
#else
static inline void fp_flush(void) { }
#endif
static uint8_t play_win[512];                /* the same, since play_hot last looked (2 s) */
int dc_cold_in_play(void) { return play_on || left; }
int dc_cold_playing(void) { return (int)play_on; }
static uint8_t quit;                                     /* the stage was left on purpose (__wrap_func_000E7DC0) */
int dc_cold_restarting(void) { return left && !play_on && !quit; }   /* after a death, until the next play start */
#define PS_MIN 16u                           /* page-ins within 2 * EP_FLIPS flips from which play_storm runs */
static uint32_t ps_ok, ps_n, ps_gen;                /* the stage list is pinned; their count, and dc_vm_tlb_gen() at its start */
#define EP_FLIPS 4u
static uint32_t ep_gen[2];                   /* dc_vm_tlb_gen() at the start of this and of the last EP_FLIPS flips */
static semaphore_t ps_wake = SEM_INITIALIZER(0);
static void play_count(uint32_t pg) {
    if (!play_on || pg >= sizeof play_pi) return;
    if (play_pi[pg] < 255) play_pi[pg]++;
    if (play_win[pg] < 255) play_win[pg]++;
    if (!(++ps_n % PS_MIN)) sem_signal(&ps_wake);         /* pages cycle: the pins are looked at now, not at the next 2 s (play_storm) */
}
static void play_pages(void) {
    char line[176];
    uint32_t np = 0;
    for (uint32_t i = 0; i < sizeof play_pi; i++) np += play_pi[i] != 0;
    int k = snprintf(line, sizeof line, "cold: play pages %lu:", (unsigned long)np);
    for (uint32_t i = 0; i < sizeof play_pi; i++) {
        if (!play_pi[i]) continue;
        k += snprintf(line + k, sizeof line - (size_t)k, " %lu:%u", (unsigned long)i, (unsigned)play_pi[i]);
        if (k > 150) { printf("%s\n", line); k = snprintf(line, sizeof line, "cold: play pages +"); }
    }
    printf("%s\n", line);
}

/* Page copies VRAM <-> frame, 64 KiB, both 32-aligned, in 256-byte blocks with interrupts masked (FPSCR.SZ = 1 inside).
 * Both ways one 32-byte burst per line (dc_vramrd.h). */
_Static_assert(DC_VM_FRAME % 256 == 0, "L2 page copies: whole 256-byte blocks");
static uint32_t l2_sum[L2_MAX];               /* checksum of each slot's page as written (verified on every read back) */
static uint32_t l2_bad_r, pg_bad, pg_nsum;   /* pg_nsum: pages with sums, 0 = no COLDSUM.BIN */
static uint16_t *pg_sum;                      /* COLDSUM.BIN: expected sum of every 4 KiB part, 16 a page */
#include "dc_coldsum.h"                       /* sum64k, sum_part */
_Static_assert(DC_COLDSUM_PART == DC_VM_PART, "one sum per part of a frame");
static uint32_t page_sum(uint32_t pg) {       /* sum64k of .cold page pg as linked (pg < pg_nsum) */
    uint32_t s = 0;
    for (uint32_t k = 0; k < 16; k++) s = sum_join(s, pg_sum[pg * 16 + k]);
    return s;
}
static void vram_put(void *dst, const void *src);
static uint32_t vram_move(void *dst, const void *src);
/* page pg into slot s. No VRAM read-back (b189: 64 KiB of slow VRAM reads per slot write): the read side checks every
 * copy out of the slot against l2_sum. A .cold page's sum is its COLDSUM.BIN sum: the frame was checked against it when
 * the page came in (disc: cold_fill; L2: l2_get against a slot sum that is this same value), so hashing the frame again
 * here bought nothing (one 64 KiB pass per victim write, slot take-back and boot head page) and a frame damaged in RAM
 * since its page-in would have been filed with a matching sum; now its read back fails and the page comes from the disc.
 * Overlay keys (>= the .cold pages) and builds without COLDSUM.BIN keep the sum of the frame.
 * An overlay page also keeps the sums of its 16 parts, so that it is copied out a part at a time like a .cold page (0x18 area C: 20-47 whole
 * overlay pages a second through the few free frames). A row per page of the two enemy overlays, which share theirs, and of a boss one. */
static uint16_t ov_sum[DC_OVL_MAXPG + 8][16], ov_key[DC_OVL_MAXPG + 8];   /* ov_key: whose sums they are, 0 = nobody's */
static uint32_t ov_row(uint32_t pg) { const uint32_t k = pg - DC_OVL_L2KEY; return k < 2 * DC_OVL_MAXPG ? k % DC_OVL_MAXPG : DC_OVL_MAXPG + k % 8; }
static const uint16_t *part_sums(uint32_t pg) {          /* NULL: whole copies only */
    if (pg < pg_nsum) return &pg_sum[pg * 16];
    return pg >= DC_OVL_L2KEY && pg < FK_BASE && ov_key[ov_row(pg)] == pg ? ov_sum[ov_row(pg)] : NULL;
}
static uint32_t key_va(uint32_t pg) { return pg < DC_OVL_L2KEY ? cold_lo + pg * DC_VM_FRAME : DC_OVL_VA + (pg - DC_OVL_L2KEY) * DC_VM_FRAME; }
static uint32_t ov_note(uint32_t pg, const void *src) {   /* its sum64k; the page's slot is not in l2_of yet, or holds these same bytes */
    const uint32_t r = ov_row(pg);
    uint32_t s = 0;
    if (ov_key[r] != pg) { const int old = irq_disable(); ov_key[r] = 0; irq_restore(old); }
    for (uint32_t k = 0; k < 16; k++) s = sum_join(s, ov_sum[r][k] = (uint16_t)sum_part((const uint8_t *)src + k * DC_VM_PART));
    const int old = irq_disable(); ov_key[r] = (uint16_t)pg; irq_restore(old);
    return s;
}
static void l2_write(uint32_t s, uint32_t pg, const void *src) {
    vram_put(l2s[s], src);
    l2_sum[s] = pg < pg_nsum ? page_sum(pg) : pg >= DC_OVL_L2KEY && pg < FK_BASE ? ov_note(pg, src) : sum64k(src);
}
/* L2 hit: VRAM slot -> frame, a 4 KiB part, returning sum_part of the copy (dc_coldsum.h, the same function). The sum is taken per 256-byte block right after that block's copy:
 * movca.l has just allocated the block's 8 lines in the operand cache, so the hash reads the cache, not a second pass
 * over the 64 KiB frame in RAM after the copy (2,048 line fills per hit on hardware; the emulator models no cache).
 * VRAM read: 32-byte cache-line bursts through P1 (src/mem/dc_vramrd.h), 2,048 bus transactions per page, not the
 * 8,192 single 64-bit reads through P2. */
static uint32_t l2_copy_part(void *dst, const void *src) {
    uint8_t *d = dst; const uint8_t *s = src;
    uint32_t a = 0, b = 0;
    for (uint32_t n = DC_VM_PART / 256; n; n--, d += 256, s += 256) {
        const uint32_t *w = (const uint32_t *)d;
        int old = irq_disable();
        dc_vram_rd_lines(d, s, 256 / 32);
        irq_restore(old);
#pragma GCC unroll 8
        for (uint32_t i = 0; i < 256 / 8; i++) { uint32_t x = w[2 * i], y = w[2 * i + 1]; a = (a << 1 | a >> 31) + x; b = (b << 3 | b >> 29) ^ y; }
    }
    return sum_fold(a, b);
}
static uint32_t l2_copy_sum(void *dst, const void *src) {   /* the whole page: sum64k of the copy */
    uint32_t s = 0;
    for (uint32_t o = 0; o < DC_VM_FRAME; o += DC_VM_PART) s = sum_join(s, l2_copy_part((uint8_t *)dst + o, (const uint8_t *)src + o));
    return s;
}
static void vram_put_n(uint8_t *d, const uint8_t *s, uint32_t n) {   /* n x 256 bytes */
    for (; n; n--, d += 256, s += 256) {
        int old = irq_disable();
        dc_vram_wr_lines(d, s, 256 / 32);
        irq_restore(old);
    }
}
static void vram_put(void *dst, const void *src) { vram_put_n(dst, src, DC_VM_FRAME / 256); }
static uint32_t vram_move(void *dst, const void *src) {   /* slot -> slot, through 256 bytes of cache; the sum of what was read */
    uint8_t b[256] __attribute__((aligned(32)));
    uint32_t x = 0, y = 0, s = 0;
    for (uint32_t o = 0; o < DC_VM_FRAME; o += 256) {
        int old = irq_disable();
        dc_vram_rd_lines(b, (const uint8_t *)src + o, 256 / 32);
        irq_restore(old);
        sum_run(&x, &y, b, 256);
        vram_put_n((uint8_t *)dst + o, b, 1);
        if ((o + 256) % DC_VM_PART == 0) { s = sum_join(s, sum_fold(x, y)); x = y = 0; }
    }
    return s;
}
#include "dc_coldpk.h"
void dc_cold_packed_bad(uint32_t key) { pk_lose(key); }   /* its bytes came damaged from the disc */
static void l2_count(void) { if (l2_nv < l2_nv_min) l2_nv_min = l2_nv; if (l2_nv > l2_nv_max) l2_nv_max = l2_nv; }
#define FT_PART 0x8000u                       /* ftag: the frame holds only parts of its page (dc_vm_whole fills it up) */
static int l2_partly(uint32_t s) {            /* slot s has what a frame still lacks of its page */
    const uint32_t pg = l2_page[s];
    if (ftag && pg < FT_PART) for (uint32_t k = 0; k < nfpool; k++) if (ftag[k] == (pg | FT_PART)) return 1;
    return 0;
}
/* the frame with parts of slot s's page gets the others (at most 15 x 0.1 ms, IRQs let in between: who drops a slot calls this before it masks
 * them, the call in l2_drop is for a page that came in since). A page no frame maps yet: the pager asks again (cold_part, no frame) */
static void l2_whole(uint32_t s) { if (l2_partly(s)) dc_vm_whole(key_va(l2_page[s])); }
/* slot s loses its page (IRQs masked). A page can have two slots for a while (l2_done): only the slot l2_of names clears
 * l2_of, or dropping the spare copy would lose the good one. A frame with parts of the page takes the rest first: the slot rules below count a
 * page in a frame as held, whole or not. */
static inline void l2_drop(uint32_t s) {
    uint32_t pg = l2_page[s];
    if (pg != 0xFFFF && l2_of[pg] == s + 1) { l2_whole(s); l2_of[pg] = 0; }
    l2_page[s] = 0xFFFF;
}
/* Slot s gave wrong bytes twice over (IRQs masked, its page dropped, the caller's busy count given back). The second page it spoils is its last: it
 * stays busy for good, so nobody takes, moves or frees it, and the memory behind it is not handed to a texture either. It no longer counts as held, so
 * L2 takes another block for it. L2_OUT slots at most: more than that is not bad memory but somebody writing there. (Before, it was an empty slot, the first one taken for the next page: a disc read of 200 ms each time.) */
#define L2_OUT 4u
static uint8_t l2_hurt[L2_MAX];
static uint32_t l2_nout;
static void l2_bad(uint32_t s) {
    l2_bad_r++;
    if (s < L2_HEAD || ++l2_hurt[s] < 2) return;
    if (l2_nout >= L2_OUT || l2_busy[s] || !l2s[s] || l2_page[s] != 0xFFFF) { l2_hurt[s] = 1; return; }   /* another copy runs: next time */
    l2_busy[s] = 1; l2_nv--; l2_nout++;
}
/* the copy of pg into slot s (busy, empty) is written (IRQs masked). l2_of is read again: it can have changed while the
 * copy ran with IRQs on. Another slot holds pg: the own slot of a head page wins and the other is emptied (a head slot
 * that keeps its page without l2_of naming it would be neither used, lent nor refilled again); a victim slot stays empty. */
static void l2_done(uint32_t s, uint32_t pg) {
    const uint32_t cur = l2_of[pg];
    l2_busy[s]--;
    if (cur && cur != s + 1) {
        if (s >= L2_HEAD) return;
        if (!l2_busy[cur - 1]) l2_page[cur - 1] = 0xFFFF;    /* not l2_drop: s has the page, a partly filled frame goes on from there */
    }
    l2_page[s] = (uint16_t)pg; l2_of[pg] = (uint8_t)(s + 1);
}
/* Lent head slots (plan item A): during stage play the head slots of the code pages the stage list pinned in frames hold
 * copies nothing can use until the pins go (g84 DR and night: core 21/21 pinned, 'cold: play pages' only 11 and 16).
 * Once the stage list is pinned (PH_LEND) they join the compressed ANON store as VRAM zframes (src/mem/dc_vmem.c dc_vm_zr_lend; texture
 * pressure never takes them: the head block is not texture VRAM) and RAM zframes move into them (dc_vm_zr_migrate), so
 * their pool frames go back to ANON. Out of play they come back when the store has room (dc_vm_zr_reclaim, no compress:
 * a pause does not force a storm). A lent page stays pinned (held_pg) until its slot is back and its frame copied into
 * it, so a head page always has a copy (was: unpinned at play end with 11-14 slots still lent, and an evicted page with
 * no victim slot came back from the disc; docs/MEMORY_FIT.md 20.5). l2_lent changes with IRQs masked, with l2_of /
 * l2_page, so l2_victim never files into a lent slot; l2s[] keeps every head address (dc_cold_l2_grow tests l2s[0]). */
static uint32_t l2_lent, lend_pg;            /* head slots lent (bit = slot = page); head pages the stage list pinned */
static uint32_t held_pg;                     /* out of play: pinned head pages whose slot is still lent (play_watch) */
static void l2_lend(void) {
    unsigned n = 0;
    for (uint32_t p = 0; p < l2_head && p < 32; p++) {
        if (!(lend_pg >> p & 1u) || (l2_lent >> p & 1u)) continue;
        int old = irq_disable(), ok = !l2_busy[p] && l2_page[p] == p && l2_of[p] == p + 1;
        if (ok) { l2_of[p] = 0; l2_page[p] = 0xFFFF; l2_lent |= 1u << p; }
        irq_restore(old);
        if (!ok) continue;
        if (dc_vm_zr_lend((uint32_t)(uintptr_t)l2s[p])) { n++; continue; }
        old = irq_disable();                              /* no zframe slot left: the slot holds its page again */
        l2_lent &= ~(1u << p); l2_page[p] = (uint16_t)p; l2_of[p] = (uint8_t)(p + 1);
        irq_restore(old);
        break;
    }
    if (n) printf("cold: l2 lent %u head slots to zram (%u KiB)\n", n, n * 64u);
}
/* head slot p out of the compressed store (0: no room there now, nothing changed); copy: page p is pinned in a frame and
 * goes back into the slot, else the slot stays empty (l2_victim refiles the page there) */
static int l2_unlend(uint32_t p, int copy) {
    if (!dc_vm_zr_reclaim((uint32_t)(uintptr_t)l2s[p])) return 0;
    int old = irq_disable();
    l2_lent &= ~(1u << p);
    if (copy) l2_busy[p]++;                               /* l2_victim leaves a busy slot alone */
    irq_restore(old);
    if (!copy) return 1;
    l2_write(p, p, (const void *)(uintptr_t)(cold_lo + p * DC_VM_FRAME));   /* the pinned page */
    old = irq_disable();
    l2_done(p, p);                                        /* (a victim copy of an earlier trade goes) */
    irq_restore(old);
    return 1;
}
static void l2_reclaim(int pinned) {          /* pinned: lend_pg pages are still pinned (copy them back) */
    unsigned n = 0;
    for (uint32_t p = 0; l2_lent && p < 32; p++) {
        if (!(l2_lent >> p & 1u)) continue;
        if (!l2_unlend(p, pinned && (lend_pg >> p & 1u))) break;   /* no room now: the next tick */
        n++;
    }
    if (n) printf("cold: l2 took back %u head slots from zram (%u still lent)%s\n", n, (unsigned)__builtin_popcount(l2_lent), pinned ? "" : " (refiled on eviction)");
}
static int l2_file(uint32_t pg, const void *src);
#define L2_BIT(m, i) ((m)[(i) >> 3] >> ((i) & 7) & 1)
/* pages whose slots cost nothing: a frame holds them now (racy: a stale bit costs a page-in), or read ahead, not of the stage's list and not asked for: whoever needs a
 * slot takes those before any page that was asked for */
static void l2_held(uint8_t inf[sizeof l2_of / 8]) {
    memset(inf, 0, sizeof l2_of / 8);
    for (uint32_t k = 0; k < FK_N; k++) if (fk_ah[k] && !(fk_ls[k] && !fk_pl[k] && fk_gen[k] == fk_now)) inf[(FK_BASE + k) >> 3] |= (uint8_t)(1u << ((FK_BASE + k) & 7));
    if (ftag) for (uint32_t k = 0; k < nfpool; k++) { const uint32_t pg = ftag[k] & ~FT_PART; if (pg < sizeof l2_of) inf[pg >> 3] |= (uint8_t)(1u << (pg & 7)); }
    if (pk_n) for (uint32_t k = 0; k < PK_PG; k++) if (pk_e[k].n && !pk_e[k].dead && pk_e[k].hits < PK_HOT) inf[pk_e[k].pg >> 3] |= (uint8_t)(1u << (pk_e[k].pg & 7));   /* packed too */
}
/* the victim slot whose loss costs least (IRQs masked; ~0 = none): empty, a spare copy (a frame holds the page too), else the page
 * expected latest, LRU among equals. Not a busy slot, not one of `skip` (a bit per slot). *far: when its page is due (~0 a spare copy) */
static uint32_t l2_cheapest(const uint8_t *inf, const uint8_t *skip, uint32_t *far, int *dup) {
    uint32_t s = ~0u;
    *far = 0; *dup = 0;
    for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
        if (!l2s[i] || l2_busy[i] || (skip && L2_BIT(skip, i))) continue;
        if (l2_page[i] == 0xFFFF) { *far = ~0u; *dup = 0; return i; }
        const uint32_t q = l2_page[i];
        const int in = L2_BIT(inf, q) || (q >= FK_BASE && fk_in[q - FK_BASE]);
        uint32_t d = in ? ~0u : l2_due(q);
        if (!in && d == ~0u) d--;                         /* an only copy nothing is known about: after the spare ones */
        if (s == ~0u || d > *far || (d == *far && l2_use[i] < l2_use[s])) { *far = d; s = i; *dup = in; }
    }
    return s;
}
/* slot s is about to be given back to the textures, which take slots by their address: its page, if it is an only copy, moves into the
 * slot of a page that is worth less (1 ms; its return from the disc costs the game 100-200 ms). 1 = moved, s is empty */
static uint32_t l2_moved;
/* the slots with the only copy of a page of the head or the microcode (IRQs masked): no other page takes them by a move or a read ahead */
static void l2_only(const uint8_t *inf, uint8_t skip[L2_MAX / 8]) {
    for (uint32_t p = 0; p < L2_HEAD + vu_n; p++) {
        const uint32_t q = p < L2_HEAD ? p : vu_pg + p - L2_HEAD, s = l2_of[q];
        if (s && !L2_BIT(inf, q)) skip[(s - 1) >> 3] |= (uint8_t)(1u << ((s - 1) & 7));
    }
}
static int l2_move(uint32_t s, const uint8_t *skip0) {
    uint8_t inf[sizeof l2_of / 8], skip[L2_MAX / 8];
    uint32_t far; int dup, ok;
    if (skip0) memcpy(skip, skip0, sizeof skip); else memset(skip, 0, sizeof skip);
    int again = 0, old;
pick:
    l2_held(inf);
    old = irq_disable();
    l2_only(inf, skip);
    const uint32_t pg = l2_page[s];
    uint32_t t = ~0u;
    if (l2s[s] && !l2_busy[s] && pg != 0xFFFF && !L2_BIT(inf, pg) && !(pg >= FK_BASE && fk_in[pg - FK_BASE])) t = l2_cheapest(inf, skip, &far, &dup);
    const uint32_t due = t != ~0u ? l2_due(pg) : 0;
    if (t == ~0u || t == s || due > far || (due == far && l2_use[t] >= l2_use[s])) { irq_restore(old); return 0; }   /* equal: the older one goes */
    if (!again++ && l2_partly(t)) { irq_restore(old); l2_whole(t); goto pick; }
    l2_drop(t); l2_busy[s]++; l2_busy[t]++;
    irq_restore(old);
    uint32_t got = vram_move(l2s[t], l2s[s]);
    if (got != l2_sum[s]) {                               /* misread, or the slot is damaged (as l2_get) */
        got = vram_move(l2s[t], l2s[s]);
        dc_perf_vf[got == l2_sum[s] ? DCV_L2RD : DCV_L2]++;
    }
    old = irq_disable();
    l2_busy[s]--; l2_busy[t]--;
    ok = l2_page[s] == pg && l2_of[pg] == s + 1;          /* not dropped meanwhile (l2_get: a bad copy) */
    if (ok && got != l2_sum[s]) { l2_drop(s); l2_bad(s); ok = 0; }   /* damaged: the page comes from the disc */
    else if (ok) {
        l2_page[s] = 0xFFFF; l2_page[t] = (uint16_t)pg; l2_of[pg] = (uint8_t)(t + 1);
        l2_sum[t] = l2_sum[s]; l2_use[t] = l2_use[s]; l2_fl[t] = l2_fl[s]; l2_moved++;
    }
    irq_restore(old);
    return ok;
}
/* the frame dst is about to be refilled: its page (clean code) goes to a victim slot unless L2 has it */
static void l2_victim(void *dst) {
    if (!ftag) return;
    uint32_t k = (uint32_t)((uint8_t *)dst - fpool) / DC_VM_FRAME;
    if (k >= nfpool) return;
    uint32_t pg = ftag[k];
    ftag[k] = 0xFFFF;
    if ((pg & FT_PART) || pg >= sizeof l2_of) return;    /* none, or only parts of it: its slot still holds it */
    l2_file(pg, dst);
}
/* the slots of this stage's pages read ahead, and l2_only (IRQs masked): not for the next one, the game wants the first of them first */
static void l2_ahead(const uint8_t *inf, uint8_t skip[L2_MAX / 8]) {
    memset(skip, 0, L2_MAX / 8);
    for (uint32_t k = 0; k < FK_N; k++) {
        const uint32_t s = l2_of[FK_BASE + k];
        if (s && fk_ah[k] && fk_gen[k] == fk_now) skip[(s - 1) >> 3] |= (uint8_t)(1u << ((s - 1) & 7));
    }
    l2_only(inf, skip);
}
/* page `pg` (its bytes at src) into an L2 slot unless L2 has it or every slot's page is due sooner: 1 = in L2 now */
static int l2_file(uint32_t pg, const void *src) {
    uint8_t skip[L2_MAX / 8];
    const int ah = pg >= FK_BASE && fk_ah[pg - FK_BASE];
    uint8_t inf[sizeof l2_of / 8];                        /* pages some frame holds now: their slots are spare copies, taken before
                                                           * any only copy (their next eviction files them again, 0.4 ms; a page
                                                           * refused here comes back from the disc, 130-370 ms) */
    int again = 0, old, dup;
pick:
    old = irq_disable(); dup = 0;
    l2_held(inf);
    uint32_t s = ~0u, far = 0;
    const uint32_t was = l2_of[pg];                       /* slot + 1 that holds it now */
    if (pg < l2_head && l2_page[pg] == 0xFFFF && !l2_busy[pg] && !(pg < 32 && (l2_lent >> pg & 1u)) && !(was && l2_busy[was - 1])) s = pg;
                                                         /* a head page back to its own slot (taken back from zram empty: l2_reclaim),
                                                          * also out of a victim slot (ph_trade), which texture pressure may free */
    else if (was) { irq_restore(old); return 1; }
    else {
        if (ah) l2_ahead(inf, skip);
        s = l2_cheapest(inf, ah ? skip : NULL, &far, &dup);
        uint32_t d = l2_due(pg);                          /* nothing known: it ran a moment ago, so before those but the file pages */
        if (ah) d = fk_ls[pg - FK_BASE] && !fk_pl[pg - FK_BASE] ? DUE_AHEAD : ~0u - 1u;   /* read ahead: an empty slot or a spare copy's, else none; a page of
                                                           * the stage's list: also that of a page behind the next tier (l2_ahead) */
        else if (pk_cold(pg)) d = ~0u - 1u;               /* the packed copy stays: an empty slot or a spare copy's */
        else if (d > DUE_FILE_IDLE) d = DUE_FILE_IDLE;
        /* a file page the play drops now: rather than none, the slot of the file page unused longest that the play has not come back for either (nor one of
         * its list). Refused, it came back from the disc within seconds (0x18 late: 300-600 ms each) beside 18 pages of the load nobody had asked for */
        if (pg >= FK_BASE && !ah && play_on && fk_pl[pg - FK_BASE] < 2 && s != ~0u && l2_page[s] != 0xFFFF && d >= far) {
            uint32_t o = ~0u;
            for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
                const uint32_t k = (uint32_t)l2_page[i] - FK_BASE;
                if (!l2s[i] || l2_busy[i] || k >= FK_N || fk_gen[k] != fk_now || fk_pl[k] > 1 || fk_ah[k] || (fk_ls[k] && !fk_pl[k])) continue;
                if (o == ~0u || l2_use[i] < l2_use[o]) o = i;
            }
            if (o != ~0u) { s = o; far = ~0u; }
        }
        if (s != ~0u && l2_page[s] != 0xFFFF && d >= far) { s = ~0u; l2_refused++; }   /* not sooner */
        else if (s != ~0u && l2_page[s] != 0xFFFF && dup) l2_dupt++;
        if (play_on && pg < FK_BASE && !(s != ~0u && (dup || l2_page[s] == 0xFFFF || l2_page[s] >= FK_BASE || (ev_has(l2_page[s]) && !play_pi[l2_page[s]])))) l2_short = 1;
    }
    if (s == ~0u) { irq_restore(old); return 0; }
    if (!again++ && l2_partly(s)) { irq_restore(old); l2_whole(s); goto pick; }
    l2_drop(s); l2_busy[s]++;
    irq_restore(old);
    uint64_t t0 = DC_STAT_NS();
    l2_write(s, pg, src);
    old = irq_disable();
    l2_use[s] = ++l2_clock; l2_fl[s] = l2_flip;
    l2_done(s, pg);
    irq_restore(old);
    l2_victims++; l2_vict_ns += DC_STAT_NS() - t0;
    return 1;
}
#ifndef DC_NOSTATS
volatile uint32_t dc_l2_poke;                 /* test pads: the next L2 hit finds 1 a damaged slot, 2 a misread */
#endif
/* part k (4 KiB) of code page pg from its slot into dst: 0, or -1 when L2 does not hold the page (any context) */
static int l2_part(uint32_t pg, uint32_t k, void *dst) {
    int old = irq_disable();
    const uint16_t *sums = part_sums(pg);
    const uint32_t want = sums ? sums[k] : 0;             /* now: ov_note may give the row to another overlay's page */
    uint32_t s = sums ? l2_of[pg] : 0;
    if (s) l2_busy[s - 1]++;
    irq_restore(old);
    if (!s--) return -1;
    uint64_t t0 = DC_STAT_NS();
    const void *src = l2s[s] + k * DC_VM_PART;
    uint32_t got = l2_copy_part(dst, src);
#ifndef DC_NOSTATS
    if (dc_l2_poke) { if (dc_l2_poke == 1) *(volatile uint32_t *)src ^= 0x100u; got ^= 1u; dc_l2_poke = 0; }
#endif
    if (got != want) {                           /* as l2_get */
        got = l2_copy_part(dst, src);
        dc_perf_vf[got == want ? DCV_L2RD : DCV_L2]++;
    }
    old = irq_disable();
    l2_busy[s]--;
    if (got == want) { if (s >= L2_HEAD) { l2_use[s] = ++l2_clock; l2_fl[s] = l2_flip; } }
    else {                                       /* damaged slot: not l2_drop, no part can be taken from it */
        if (l2_page[s] == pg) { if (l2_of[pg] == s + 1) l2_of[pg] = 0; l2_page[s] = 0xFFFF; }
        l2_bad(s); DC_CRUMB(CR_L2R, 0x10000000u | s << 16 | pg, l2_bad_r);
    }
    irq_restore(old);
    l2_hit_ns += DC_STAT_NS() - t0;
    return got == want ? 0 : -1;
}
/* dc_vm_set_part: a further part of a page that is in a frame (IRQs masked; the TLB-miss exception, dc_vm_pin, l2_drop). No frame: does L2 still
 * hold the page (the slot can go between the copy of the first part and the frame's entry in pt); last 1: and may its parts go into mixed frames */
static int l2_away(uint32_t pg) { return pg < l2_head && pg < 32 && l2_of[pg] != pg + 1 && !(l2_lent >> pg & 1u); }   /* a head page out of its own slot: l2_page_in */
static uint32_t l2_parts;
static int cold_part(void *frame, uint32_t va, int last) {
    const uint32_t pg = va - DC_OVL_VA < DC_OVL_VSIZE ? DC_OVL_L2KEY + (va - DC_OVL_VA) / DC_VM_FRAME : (va - cold_lo) / DC_VM_FRAME, off = va % DC_VM_FRAME, pt0 = (uint32_t)timer_us_gettime64();
    if (!frame) return pg < sizeof l2_of && l2_of[pg] && part_sums(pg) && !(last && l2_away(pg)) ? 0 : -1;
    const int rc = l2_part(pg, off / DC_VM_PART, (uint8_t *)frame + off);
    dc_perf_add(DCP_COLD, (uint32_t)timer_us_gettime64() - pt0);
    if (rc) return rc;
    if (last == 1) ftag[((uint8_t *)frame - fpool) / DC_VM_FRAME] = (uint16_t)pg;
    if (last == 2) { l2_note(pg); play_count(pg); l2_hits++; pl_add(pg, va); }   /* a page-in, as cold_fill_ */
    else l2_parts++;
    return 0;
}
/* L2 hit: copy page pg from its slot into dst (0), or -1 when L2 does not hold it. Overlay pages, and all without COLDSUM.BIN */
static int l2_get(uint32_t pg, void *dst) {
    if (pg >= sizeof l2_of) return -1;
    int old = irq_disable();
    uint32_t s = l2_of[pg];
    if (!s) { irq_restore(old); return -1; }   /* l2_of holds slot+1: test before the decrement (slot 0 hit was a miss + a leaked busy count) */
    l2_busy[--s]++;
    irq_restore(old);
    uint64_t t0 = DC_STAT_NS();
    uint32_t got = l2_copy_sum(dst, l2s[s]);
#ifndef DC_NOSTATS
    if (dc_l2_poke) { if (dc_l2_poke == 1) *(volatile uint32_t *)l2s[s] ^= 0x100u; got ^= 1u; dc_l2_poke = 0; }
#endif
    if (got != l2_sum[s]) {                      /* wrong copy: read again. Right now: only the read failed; else the slot is damaged */
        got = l2_copy_sum(dst, l2s[s]);
        dc_perf_vf[got == l2_sum[s] ? DCV_L2RD : DCV_L2]++;
    }
    if (got != l2_sum[s]) {                      /* damaged slot (row F): drop it, the page comes from the disc */
        old = irq_disable();
        l2_drop(s); l2_busy[s]--; l2_bad(s);
        DC_CRUMB(CR_L2R, 0x10000000u | s << 16 | pg, l2_bad_r);
        irq_restore(old);
        return -1;
    }
    old = irq_disable();
    if (s >= L2_HEAD) { l2_use[s] = ++l2_clock; l2_fl[s] = l2_flip; }
    l2_busy[s]--;
    irq_restore(old);
    l2_hits++; l2_hit_ns += DC_STAT_NS() - t0;
    return 0;
}
/* a .cold page-in from L2, foff = the byte that faulted: DC_VM_FILL_PART = its 4 KiB are in dst, 0 = the page is, -1 = not in L2. Whole for a
 * head page away from its own slot (l2_file puts it back at its eviction, out of a whole frame) */
static int l2_page_in(uint32_t pg, uint32_t foff, void *dst) {
    if (ftag && foff < DC_VM_FRAME && !l2_away(pg) && l2_part(pg, foff / DC_VM_PART, (uint8_t *)dst + (foff & ~(DC_VM_PART - 1))) == 0) {
        ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)(pg | FT_PART);
        l2_hits++;
        return DC_VM_FILL_PART;
    }
    if (l2_get(pg, dst)) return -1;
    if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)pg;
    return 0;
}
/* Pages of another PAGED region sharing the frame pool (code overlays, src/platform/dc_overlay.c), keyed above the
 * .cold pages (key < 512). get: the frame's page leaves to an L2 victim slot (as on a .cold refill, else the frame's
 * stale tag would later file the new contents in L2 as that page), then L2 copies page `key` in (0, or
 * DC_VM_FILL_PART = the 4 KiB that faulted: tagged, no disc read) or -1 (untagged: the caller reads it). put: the caller's verified read of `key` is in the frame. A tagged frame
 * is filed in L2 when it is taken again, so overlay code cycles through VRAM like .cold code. */
int dc_cold_frame_get(void *dst, uint32_t key, uint32_t foff) {   /* foff: the byte that faulted */
    l2_victim(dst);
    if (!ftag || key < (cold_hi - cold_lo) / DC_VM_FRAME || key >= sizeof l2_of) return -1;
    l2_note(key); play_count(key);
    int rc = l2_page_in(key, foff, dst);
    if (rc < 0 && pk_get(key, dst) == 0) { dc_cold_frame_put(dst, key); rc = 0; }   /* packed in VRAM */
    if (rc >= 0) pl_add(key, key_va(key) + foff);
    return rc;
}
void dc_cold_frame_put(void *dst, uint32_t key) {
    if (ftag && key >= (cold_hi - cold_lo) / DC_VM_FRAME && key < sizeof l2_of) { ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)key; }
}
/* ---- Dropped file pages in L2 (hw-page 2026-12-22; docs/GDROM.md "Stage play without the disc") ----
 * dc_vmem.c drops an ANON page whose bytes are still those of the disc file it was read from; its next touch re-read the
 * AFS entry's 64 KiB segment on the faulting thread (Dragon Road play: 1.5-2 drive commands/s, ~170 ms each with the seek,
 * 519 ms worst). The bytes are a function of (entry sector, offset in the entry) alone and the disc never changes, so a
 * copy in a victim slot is right for as long as it is held, whatever happens to the page: no invalidation. Same slots,
 * admission (l2_due), release order and per-read checksum as code pages.
 * put: at the drop (any context, interrupts may be off) and after a re-read from the disc; get: before the disc.
 * An odd offset names a page the game has changed, as it was at its last drop: dc_vmem.c checks its hash.
 * A key's identity changes only while no slot holds it and no copy of it is running (fk_busy). */
static struct { uint32_t sa, eo; } fkey[FK_N];
static uint8_t fk_busy[FK_N];
static uint32_t fk_hand, fk_hits, fk_miss, fk_puts, fk_ref, fk_nah, fk_uah, fk_nan, fk_uan;   /* .. read ahead, of these asked for later; the same of pages not in the stage's list */
/* keys by hash: chain heads and links are index + 1, 0 = the end; in it: the keys fk_key gave out. (All 96 were compared, 146 times a reclaim pass, 700 instructions each) */
#define FK_H 64u
static uint8_t fk_head[FK_H], fk_next[FK_N];
static inline uint8_t *fk_chain(uint32_t sa, uint32_t eo) { const uint32_t h = sa ^ eo ^ eo >> 6 ^ eo >> 12; return &fk_head[(h ^ h >> 16) % FK_H]; }
static uint32_t fk_find(uint32_t sa, uint32_t eo) {      /* key index or FK_N; IRQs off */
    uint32_t k = *fk_chain(sa, eo);
    while (k && !(fkey[k - 1].sa == sa && fkey[k - 1].eo == eo)) k = fk_next[k - 1];
    return k ? k - 1 : FK_N;
}
static void fk_name(uint32_t k, uint32_t sa, uint32_t eo) {   /* key k names this page from now on; IRQs off */
    uint8_t *p = fk_chain(fkey[k].sa, fkey[k].eo);
    while (*p && *p != k + 1) p = &fk_next[*p - 1];
    if (*p) *p = fk_next[k];                             /* (else its first name) */
    p = fk_chain(sa, eo);
    fkey[k].sa = sa; fkey[k].eo = eo;
    fk_next[k] = *p; *p = (uint8_t)(k + 1);
}
static uint32_t fk_key(uint32_t sa, uint32_t eo) {        /* the page's key, else one no slot holds, oldest first (<= L2_MAX - L2_HEAD are held); IRQs off */
    uint32_t k = fk_find(sa, eo);
    for (uint32_t n = 0; k == FK_N && n < FK_N; n++) {
        uint32_t c = fk_hand; fk_hand = fk_hand + 1 == FK_N ? 0 : fk_hand + 1;
        if (l2_of[FK_BASE + c] || fk_busy[c]) continue;
        k = c; fk_name(k, sa, eo); fk_pl[k] = fk_ah[k] = 0; fk_ls[k] = fo_find(sa, eo) >= 0; l2_last[FK_BASE + k] = l2_per[FK_BASE + k] = 0;
    }
    return k;
}
/* game: 1 = the game touched the page, 0 = dc_vmem.c wants its bytes (the base of a delta) */
int dc_cold_file_get(uint32_t sa, uint32_t eo, void *dst, int game) {
    if (!l2s[0] || !sa) return -1;
    int old = irq_disable();
    uint32_t k = game && play_on ? fk_key(sa, eo) : fk_find(sa, eo), rc = 1;   /* asked for in play: known from its first miss on */
    if (k < FK_N) { fk_busy[k]++; fk_gen[k] = fk_now; }
    if (game && play_on) {
        uint32_t a = 0;
        if (k < FK_N) {
            const int ah = fk_ah[k] && l2_of[FK_BASE + k];
            fk_pl[k] = fk_pl[k] || (l2_of[FK_BASE + k] && !ah) ? 2 : 1;   /* read ahead: this is the first ask, as if from the disc */
            fk_ah[k] = 0; fk_uah += (uint32_t)ah; fk_uan += ah && !fk_ls[k];
        }
        while (a < fk_npl && !(fk_ask[a].sa == sa && fk_ask[a].eo == eo)) a++;
        if (a == fk_npl && a < FK_MANY) { fk_ask[a].sa = sa; fk_ask[a].eo = eo; fk_npl++; }
    }
    irq_restore(old);
    if (k < FK_N) {
        l2_note(FK_BASE + k);
        rc = l2_get(FK_BASE + k, dst) != 0;
        old = irq_disable(); fk_busy[k]--; irq_restore(old);
    }
    if (rc) fk_miss++; else fk_hits++;
    return rc ? -1 : 0;
}
static int l2_room(uint32_t pg, int spare);
void dc_cold_file_put(uint32_t sa, uint32_t eo, const void *src) {
    if (!l2s[0] || !sa) return;
    int old = irq_disable();
    uint32_t k = fk_key(sa, eo);
    if (k < FK_N) fk_in[k] = fk_ah[k] = 0;                /* dropped (or read as the base of a delta): the slot is the only copy */
    if (k == FK_N || fk_busy[k]) { irq_restore(old); return; }   /* busy: the interrupted thread is copying this page */
    if ((eo & 1u) && l2_of[FK_BASE + k] && !l2_busy[l2_of[FK_BASE + k] - 1u]) l2_drop(l2_of[FK_BASE + k] - 1u);   /* a changed page (dc_vmem.c own_held): not the bytes of last time */
    fk_busy[k]++; fk_gen[k] = fk_now;
    irq_restore(old);
    if (l2_file(FK_BASE + k, src)) fk_puts++; else fk_ref++;
    old = irq_disable(); fk_busy[k]--; irq_restore(old);
}
/* In play (and until the next load) a clean file page that is dropped now comes back from the disc (0.2 s; as a compressed page 1 ms) unless a slot takes it.
 * far: how late the page of the cheapest slot is due, ~0 = any page finds a slot, or not in play; keep: 1 = no slot holds this page and none is worth less.
 * Not asked: l2_file's second choice, the slot of another file page nobody came back for: that only changes which of the two is read again */
uint32_t dc_cold_file_far(void) {
    uint8_t inf[sizeof l2_of / 8];
    uint32_t far; int dup;
    if (!l2s[0] || !(play_on || left)) return ~0u;
    l2_held(inf);
    const int old = irq_disable();
    const uint32_t s = l2_cheapest(inf, NULL, &far, &dup);
    if (s == ~0u) far = 0;
    else if (l2_page[s] == 0xFFFF) far = ~0u;
    irq_restore(old);
    return far;
}
int dc_cold_file_keep(uint32_t sa, uint32_t eo, uint32_t far) {
    if (far == ~0u || !sa) return 0;
    const int old = irq_disable();
    const uint32_t k = fk_find(sa, eo);
    const int in = k < FK_N && l2_of[FK_BASE + k];
    uint32_t d = k < FK_N && fk_gen[k] == fk_now ? l2_due(FK_BASE + k) : fo_find(sa, eo) >= 0 ? (play_on ? DUE_LIST : DUE_LIST_LOAD) : DUE_FILE_IDLE;   /* as l2_file will rank it */
    if (d > DUE_FILE_IDLE) d = DUE_FILE_IDLE;
    irq_restore(old);
    return !in && d >= far;
}
/* a page nobody asked for yet (dc_vmem.c ra_pass). src NULL: is it worth a read, 1 = not held, and a slot that costs nothing (for a page of the stage's list: or little) is there. Else its bytes: 1 = filed */
int dc_cold_file_ahead(uint32_t sa, uint32_t eo, const void *src) {
    if (!l2s[0] || !sa || !l2_room(0, fo_find(sa, eo) >= 0 ? 3 : 2)) return 0;
    int old = irq_disable();
    uint32_t k = src ? fk_key(sa, eo) : fk_find(sa, eo);
    if (!src) { const int r = k == FK_N || !l2_of[FK_BASE + k]; irq_restore(old); return r; }
    if (k == FK_N || fk_busy[k] || l2_of[FK_BASE + k]) { irq_restore(old); return 0; }
    fk_busy[k]++; fk_gen[k] = fk_now; fk_in[k] = 0; fk_ah[k] = 1;
    irq_restore(old);
    const int ok = l2_file(FK_BASE + k, src);
    old = irq_disable(); fk_busy[k]--; if (!ok) fk_ah[k] = 0; irq_restore(old);
    fk_nah += (uint32_t)ok; fk_nan += ok && !fk_ls[k];
    return ok;
}
/* does a slot hold the file page (1), so that its return needs no disc? in: 1 = an ANON frame holds its bytes now, 0 = none
 * does, 2 = none does and it was in use (it went because every page was): the game wants it back at once, so its slot counts as one asked for
 * twice and no code page read ahead takes it; -1 = no news (only asked) */
int dc_cold_file_held(uint32_t sa, uint32_t eo, int in) {
    if (!l2s[0] || !sa) return 0;
    int old = irq_disable();
    uint32_t k = fk_find(sa, eo);
    int r = k < FK_N && l2_of[FK_BASE + k];
    if (k < FK_N && in >= 0) fk_in[k] = in == 1;
    if (k < FK_N && in == 2 && play_on) { fk_pl[k] = 2; fk_ah[k] = 0; fk_gen[k] = fk_now; }   /* (a page that goes with a delta over a slot it had: no put) */
    irq_restore(old);
    return r;
}
/* texture backend thread (owner of pvr_mem_*), once per flip: victim slots from the VRAM above L2_KEEP */
/* Slots come from the top of VRAM (src/mem/dc_pvrmem.h: the tenants stack down from it, textures up from the bottom).
 * A missed slot (free VRAM above the margin but no 64 KiB hole) is asked for again only when the free VRAM rose by a
 * slot or after 64 flips (under KOS's dlmalloc each miss was an "out of PVR memory" line: g75 DR 188 in the run) */
static uint32_t l2_gfail_free, l2_gfail_flip;
static uint32_t l2_keep = L2_KEEP, l2_keep_max;           /* grow margin now, its highest value since the last rate line */
static uint32_t l2_pk[2], l2_cap[2] = { ~0u, ~0u }, l2_win_flip, l2_win_ms;   /* this and the last L2_WIN flips: peak of the other VRAM users, slots after a release */
static void l2_pressed(uint32_t got) {                    /* texture pressure took `got` bytes of victim slots: no more slots than are left
                                                           * for a window (a peak in bytes does not show a need for one large hole) */
    if (got && l2_nv + pk_n < l2_cap[0]) l2_cap[0] = l2_nv + pk_n;
}
static uint32_t l2_window(void) {                         /* once per flip: sets l2_keep, returns the slot cap */
    uint32_t now = 0, pk = dc_pvrmem_other_peak ? dc_pvrmem_other_peak(&now) : 0;
    if (pk > l2_pk[0]) l2_pk[0] = pk;
    pk = l2_pk[0] > l2_pk[1] ? l2_pk[0] : l2_pk[1];
    l2_keep = L2_KEEP + (pk > now ? pk - now : 0);
    if (l2_keep > l2_keep_max) l2_keep_max = l2_keep;
    const uint32_t cap = l2_cap[0] < l2_cap[1] ? l2_cap[0] : l2_cap[1];
    const uint32_t ms = (uint32_t)timer_ms_gettime64();
    if ((l2_flip - l2_win_flip >= L2_WIN && ms - l2_win_ms >= L2_WIN_MS) || ms - l2_win_ms >= 4 * L2_WIN_MS) {
        l2_pk[1] = l2_pk[0]; l2_pk[0] = now; l2_cap[1] = l2_cap[0]; l2_cap[0] = ~0u; l2_win_flip = l2_flip; l2_win_ms = ms;
    }
    return cap;
}
/* A 64 KiB block of another tenant becomes an empty victim slot (texture backend thread): what everything else holds sinks by as much, so neither the margin
 * for the textures nor the cap has a say (they kept 0x24's second part at 22-29 slots for 35 pages in use, beside 780 KiB empty in the compressed store).
 * 1 = taken, 0 = no entry free: the caller's still */
int dc_cold_l2_take(uint32_t a) {
    uint32_t s = L2_HEAD;
    while (s < L2_MAX && l2s[s]) s++;
    if (!a || !l2s[0] || s == L2_MAX) return 0;
    if (dc_pvrmem_is_code) dc_pvrmem_is_code((void *)(uintptr_t)a);
    const int old = irq_disable();
    l2_page[s] = 0xFFFF; l2_use[s] = 0; l2_fl[s] = l2_flip; l2s[s] = (uint8_t *)(uintptr_t)a; l2_nv++; l2_hurt[s] = 0;
    irq_restore(old);
    l2_want = 0; l2_grown++; l2_count();
    return 1;
}
extern uint32_t dc_zvram_give(void) __attribute__((weak));   /* src/mem/dc_zvram.c */
extern unsigned dc_zvram_trim(void) __attribute__((weak));   /* src/mem/dc_zvram.c */
/* one victim slot becomes a block of packed pages: at most as many blocks as slots, and only for a page that costs little. The highest one: the
 * slots below keep their run to the textures (dc_cold_l2_release_span) */
static void pk_grow(void) {
    uint8_t inf[sizeof l2_of / 8], skip[L2_MAX / 8] = { 0 };
    uint32_t far, s = ~0u; int dup;
    pk_short = 0;
    if (pk_n >= PK_BLK || pk_n + 2 > l2_nv || l2_nv <= L2_FLOOR) return;
    l2_held(inf);
    int old = irq_disable();
    const uint32_t t = l2_cheapest(inf, NULL, &far, &dup);
    for (uint32_t i = L2_HEAD; i < L2_MAX; i++) if (l2s[i] && !l2_busy[i] && (s == ~0u || l2s[i] > l2s[s])) s = i;
    const uint32_t pg = s != ~0u ? l2_page[s] : 0xFFFF;
    irq_restore(old);
    if (t == ~0u || s == ~0u || far < DUE_EVENT) return;
    const int costs = s != t && pg != 0xFFFF && !L2_BIT(inf, pg) && !(pg >= FK_BASE && fk_in[pg - FK_BASE]);
    skip[s >> 3] = (uint8_t)(1u << (s & 7));
    if (costs && !l2_move(s, skip)) return;
    if (!costs) l2_whole(s);
    old = irq_disable();
    uint8_t *p = NULL;
    if (l2s[s] && !l2_busy[s] && (l2_page[s] == 0xFFFF || (!costs && l2_page[s] == pg))) { p = l2s[s]; l2_drop(s); l2s[s] = NULL; l2_nv--; }
    irq_restore(old);
    if (p) pk_add(p);
    l2_count();
}
static uint32_t pk_release(uint32_t lo, uint32_t hi) {       /* a block back to the textures: bytes */
    uint8_t *p = pk_n ? pk_shrink(lo, hi) : NULL;
    if (!p) return 0;
    pvr_mem_free(p); l2_released++;
    return DC_VM_FRAME;
}
unsigned dc_cold_l2_grow(uint32_t vram_free) {
    unsigned n = 0;
    l2_flip++;                                            /* the idle clock of dc_cold_l2_release_idle */
    if (play_on && !(l2_flip % EP_FLIPS)) {               /* in a quiet scene nothing else flushes: one refill of the UTLB per EP_FLIPS flips */
        ep_gen[1] = ep_gen[0];
        if (dc_vm_tlb_gen() == ep_gen[0]) dc_vm_flush();
        ep_gen[0] = dc_vm_tlb_gen();
        if (!(l2_flip % (2 * EP_FLIPS))) { ps_n = 0; ps_gen = ep_gen[0]; }   /* a few page-ins an update are no storm */
    }
    if (!l2s[0]) return 0;                                /* no L2 (no .cold or no head block) */
    const uint32_t cap = l2_window();
    if (l2_short) {                                       /* one a flip, while pages in use find no slot: an idle frame of the store, else (l2_want) one of the raw tier */
        l2_short = 0;
        const uint32_t a = play_on && dc_zvram_give && l2_nv < L2_MAX - L2_HEAD ? dc_zvram_give() : 0;
        if (a && !dc_cold_l2_take(a)) pvr_mem_free((void *)(uintptr_t)a);
        if (!a) l2_want = play_on;
    }
    if (pk_short && !(l2_flip & 3)) pk_grow();
    if (l2_gfail_flip && vram_free < l2_gfail_free + L2_BLK && l2_flip - l2_gfail_flip < 64) return 0;
    l2_gfail_flip = 0;
    for (uint32_t s = L2_HEAD; s < L2_MAX && l2_nv + pk_n < cap && vram_free >= l2_keep + L2_BLK; s++) {
        if (l2s[s]) continue;
        pvr_ptr_t p = DC_PVRMEM_CODE(DC_VM_FRAME);
        if (!p) { l2_gfail_free = vram_free; l2_gfail_flip = l2_flip; break; }
        int old = irq_disable();
        l2_page[s] = 0xFFFF; l2_use[s] = 0; l2_fl[s] = l2_flip; l2s[s] = (uint8_t *)p; l2_nv++; l2_hurt[s] = 0;
        irq_restore(old);
        vram_free -= L2_BLK; n++;
    }
    if (!n && l2_nv + pk_n < cap && l2_nv < L2_MAX - L2_HEAD && vram_free >= l2_keep && vram_free < l2_keep + L2_BLK && dc_zvram_trim) {   /* one block short: an empty one of the store */
        uint32_t e = L2_HEAD;
        while (e < L2_MAX && !(l2s[e] && l2_page[e] == 0xFFFF && !l2_busy[e])) e++;
        if (e == L2_MAX && dc_zvram_trim()) return 1;     /* the next flip takes it */
    }
    l2_grown += n; l2_count();
    return n;
}
/* free victim slots until `bytes` were released; returns the bytes released. Lowest address first within a class
 * (the tenants stack down from the top of VRAM: the lowest slot borders the free gap above the textures, so each one
 * widens that hole; src/mem/dc_pvrmem.h). mode 0 (dc_cold_l2_release, the movie player): any
 * slot. mode 1 (dc_cold_l2_release_idle, the texture backend before it evicts textures): slots that cost nothing --
 * empty, then a page some frame also holds (filed in L2 again when its frame is refilled). mode 2
 * (dc_cold_l2_release_keep, after the textures of retired frames and the VRAM-held ANON pages: a texture comes back
 * from RAM, a code page that left L2 from the disc, 40-200 ms): any slot, in the order empty, held by a frame, unused
 * for L2_IDLE_FLIPS flips, the rest. Modes 1 and 2 (texture pressure) leave L2_FLOOR victim slots, empty ones
 * included, and cap the slots for a window (l2_pressed; g62 DR: L2 drained to 0 slots -> 28 page-ins in 2 s; p5n42
 * night: the floor counted only unique pages, so empty slots went to 0 each frame and were regrown each flip). */
static uint32_t l2_release(uint32_t bytes, int mode) {
    uint32_t got = 0, whole = ~0u;
    uint8_t inf[sizeof l2_of / 8];
    l2_held(inf);
    while (got < bytes) {
        /* packed pages: a movie takes their blocks first, textures keep half of what is left packed */
        if (mode != 1 && (!mode || pk_n + 2 > l2_nv || l2_nv <= L2_FLOOR)) { const uint32_t g = pk_release(0, ~0u); if (g) { got += g; l2_held(inf); continue; } }
        int old = irq_disable();
        uint32_t s = ~0u, sc = 0;
        for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
            if (!l2s[i]) continue;
            if (l2_busy[i]) continue;
            uint32_t pg = l2_page[i], c;                  /* class: 4 empty, 3 a frame holds the page, 2 idle, 1 in use */
            if (pg == 0xFFFF) c = 4;
            else if (inf[pg >> 3] >> (pg & 7) & 1) c = 3;
            else c = mode == 1 ? 0 : l2_flip - l2_fl[i] >= L2_IDLE_FLIPS ? 2 : 1;
            if (!mode) c = 1;                             /* any: address order alone */
            if (c && (c > sc || (c == sc && l2s[i] < l2s[s]))) { s = i; sc = c; }
        }
        if (s != ~0u && mode && l2_nv <= L2_FLOOR) { s = ~0u; l2_floor_hits++; }
        if (s == ~0u) { irq_restore(old); break; }
        if (s != whole && l2_partly(s)) { whole = s; irq_restore(old); l2_whole(s); continue; }
        if (mode == 2 && sc <= 2) {
            uint8_t skip[L2_MAX / 8] = { 0 };
            const uint32_t pg = l2_page[s];
            skip[s >> 3] = (uint8_t)(1u << (s & 7));
            irq_restore(old);
            if (l2_move(s, skip)) continue;               /* s is empty now: taken next */
            old = irq_disable();
            if (l2_busy[s] || l2_page[s] != pg) { irq_restore(old); continue; }   /* another thread got between */
        }
        uint8_t *p = l2s[s];
        l2_drop(s); l2s[s] = NULL; l2_nv--;
        irq_restore(old);
        pvr_mem_free(p);
        got += DC_VM_FRAME; l2_released++;
        if (mode == 2 && sc == 2) l2_released_idle++;
        if (mode && sc == 3) l2_released_dup++;
    }
    if (mode) l2_pressed(got);
    l2_count();
    return got;
}
uint32_t dc_cold_l2_release(uint32_t bytes) { return l2_release(bytes, 0); }
uint32_t dc_cold_l2_release_idle(uint32_t bytes) { return l2_release(bytes, 1); }
uint32_t dc_cold_l2_release_keep(uint32_t bytes) { return l2_release(bytes, 2); }
/* A contiguous run of victim slots freed at once (the texture allocator: a request larger than one slot that pvr_mem
 * refuses while the free VRAM is in 64 KiB pieces between slots; releasing slots one by one by class freed scattered
 * pieces -- title, first frame: 35 -> 8 slots for one 131 KiB texture).  dc_pvrmem_span finds the run: free holes between the slots
 * count, so slots freed one by one just before do not break it (they did until hw-l2all: boss of mission 103, one 600 KiB screen
 * capture took 34 slots, 2.1 MiB). It takes the run with the fewest pages that are nowhere else, then the least recently used one,
 * without busy slots, unless that would leave fewer than L2_FLOOR victim slots (l2_release's rule).  code 0: only runs whose slots hold
 * nothing unique (asked before the texture evictions); code 1: runs with code pages too (after them: textures go before code
 * pages).  1 = freed (at least bytes contiguous; caps the slots as l2_release does); 0 = no such run, nothing changed. */
int dc_cold_l2_release_span(uint32_t bytes, int code) {
    uint8_t idx[L2_MAX]; uint32_t n = 0;
    if (!bytes || !l2s[0] || !dc_pvrmem_span) return 0;
    for (uint32_t i = L2_HEAD; i < L2_MAX; i++) if (l2s[i]) idx[n++] = (uint8_t)i;
    for (uint32_t i = 1; i < n; i++) {                    /* by address (the table changes only under the pager / here) */
        const uint8_t v = idx[i]; uint32_t j = i;
        for (; j && l2s[idx[j - 1]] > l2s[v]; j--) idx[j] = idx[j - 1];
        idx[j] = v;
    }
    uint8_t inf[sizeof l2_of / 8];
    uint32_t at[L2_MAX], use[L2_MAX]; unsigned best = 0;
    l2_held(inf);
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t sl = idx[i], pg = l2_page[sl], uniq = pg != 0xFFFF && !L2_BIT(inf, pg) && !(pg >= FK_BASE && fk_in[pg - FK_BASE]);
        at[i] = (uint32_t)(uintptr_t)l2s[sl];
        use[i] = l2_busy[sl] || (uniq && !code) ? ~0u : !uniq ? 0 : l2_use[sl] ? l2_use[sl] : 1;
    }
    const uint32_t need = dc_pvrmem_span(bytes, DC_VM_FRAME, at, use, n, &best);
    if ((!need || n - need < L2_FLOOR) && code) {         /* the packed blocks lie between the slots, or hold what the floor misses: all of them go, then once more */
        uint32_t g = 0, one;
        while ((one = pk_release(0, ~0u)) != 0) g += one;
        if (g) { l2_pressed(g); return dc_cold_l2_release_span(bytes, code); }
    }
    if (!need) return 0;
    if (n - need < L2_FLOOR) { l2_floor_hits++; return 0; }
    uint8_t skip[L2_MAX / 8] = { 0 };
    for (uint32_t k = 0; k < need; k++) skip[idx[best + k] >> 3] |= (uint8_t)(1u << (idx[best + k] & 7));
    for (uint32_t k = 0; k < need; k++) if (!l2_move(idx[best + k], skip)) l2_whole(idx[best + k]);
    uint8_t *blk[L2_MAX]; uint32_t nb = 0;
    int old = irq_disable();
    for (uint32_t k = 0; k < need; k++) if (l2_busy[idx[best + k]] || !l2s[idx[best + k]]) { irq_restore(old); return 0; }   /* a copy started */
    for (uint32_t k = 0; k < need; k++) {
        const uint32_t sl = idx[best + k];
        l2_drop(sl);
        blk[nb++] = l2s[sl]; l2s[sl] = NULL; l2_nv--;
    }
    irq_restore(old);
    for (uint32_t k = 0; k < nb; k++) pvr_mem_free(blk[k]);
    l2_released += nb; l2_span += nb;
    l2_pressed(nb * DC_VM_FRAME);
    l2_count();
    return 1;
}
/* would page pg, not in L2, get a slot, and not that of a page worth as much; spare: only an empty slot (a spare copy's goes back to its page at the next
 * eviction: page 26 was read four times a play), 2 and 3 also a spare copy's (2: nor that of a page
 * read ahead; 3: for a page of the stage's list, as l2_file takes one) */
static int l2_room(uint32_t pg, int spare) {
    uint8_t inf[sizeof l2_of / 8], skip[L2_MAX / 8];
    uint32_t far; int dup;
    l2_held(inf);
    int old = irq_disable();
    if (spare >= 2) l2_ahead(inf, skip);
    const uint32_t s = l2_cheapest(inf, spare >= 2 ? skip : NULL, &far, &dup);
    const int ok = s != ~0u && (spare == 3 ? far > DUE_AHEAD : spare ? far == ~0u && (spare == 2 || !dup) : l2_due(pg) < far);
    irq_restore(old);
    return ok;
}
/* the ANON pool's last resort (dc_vmem.c rt_last, any context): one victim slot leaves L2 for good and its 64 KiB VRAM
 * block goes to the caller (the owner of the block from now on: freed with pvr_mem_free). Empty, else the page expected
 * latest; every slot holds a copy of disc data, so nothing is lost but a later read. 0 = no slot (or all being copied) */
uint32_t dc_cold_l2_yield(void) {
    int old = irq_disable();
    uint32_t s = ~0u, far = 0;
    for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
        if (!l2s[i] || l2_busy[i]) continue;
        if (l2_page[i] == 0xFFFF) { s = i; break; }
        const uint32_t d = l2_partly(i) ? 0 : l2_due(l2_page[i]);   /* partly in a frame: last, the drop would copy with IRQs masked */
        if (s == ~0u || d > far || (d == far && l2_use[i] < l2_use[s])) { far = d; s = i; }
    }
    uint32_t a = 0;
    if (s != ~0u) { a = (uint32_t)(uintptr_t)l2s[s]; l2_drop(s); l2s[s] = NULL; l2_nv--; l2_released++; l2_count(); }
    irq_restore(old);
    if (a && dc_pvrmem_not_code) dc_pvrmem_not_code((void *)(uintptr_t)a);
    return a;
}
/* Slots the play leaves over: the victim slots less one for every page past the head and every file page out of RAM that it has asked for, less
 * L2_SPARE for pages it asks for next.  The raw tier lives on these alone and gives the others back (dc_vm_vraw_grow): a slot saves a refused page its
 * frame, some 5 ms when another page has to go and come, a code page without one is a disc read of 200 ms.  0x07 day: 19 slots with 16 pages, 6 of
 * them ever asked for again, beside 17 code slots for 30 pages: 11 updates over 200 ms instead of 3.  < 0: that many are to come back. */
#define L2_SPARE 8
int dc_cold_l2_spare(uint32_t vram_free) {
    int n = (int)l2_nv - L2_SPARE;
    if (!l2s[0]) return 0x7FFF;
    for (uint32_t pg = l2_head; pg < FK_BASE; pg++) n -= play_pi[pg] != 0;
    const int old = irq_disable();
    for (uint32_t k = 0; k < PK_PG; k++) n += pk_e[k].n && !pk_e[k].dead && pk_e[k].hits < PK_HOT && play_pi[pk_e[k].pg];   /* packed: needs no slot */
    for (uint32_t k = 0; k < FK_N; k++) n -= fk_pl[k] && !fk_in[k] && fk_gen[k] == fk_now;
    irq_restore(old);
    (void)vram_free;
    if (n < 0 && !l2_want) n = 0;                         /* the count alone moves nothing (pages that ran once count for the whole play): a page has to have missed its slot, and the store none to give */
    return n;
}
/* The compressed ANON store wants a VRAM zframe back and code slots stand where it was (dc_zvram_grow: they grow into it as soon as a
 * texture pressure is over, the store waits 2 s): one victim slot with its block in [lo, hi) leaves L2, the block goes to the caller.
 * L2 pays with its cheapest page (l2_cheapest), and only with one that costs little: an empty slot, a spare copy, a page unused for
 * L2_IDLE_FLIPS flips or of the event tier, never one read ahead for this stage; the page that stands in the range moves there. 0 = no such slot.
 * hi ~0 = any slot, for the raw tier (dc_vmem.c rt_demand): then no file page of this load and nothing the play has asked for either.
 * Texture backend thread. */
uint32_t dc_cold_l2_give(uint32_t lo, uint32_t hi) {
    uint8_t inf[sizeof l2_of / 8], skip[L2_MAX / 8];
    uint32_t s = ~0u, su = 0, far, a = 0; int dup;
    if (!l2s[0]) return 0;
    if (pk_n && hi != ~0u) {                              /* a block of packed pages stands in the store's range: with units to spare elsewhere, or for the event tier */
        const int o = irq_disable();
        uint32_t d; const uint32_t f = pk_free(); const pk_ent *w = pk_worst(&d);
        irq_restore(o);
        uint8_t *p = f >= PK_UPB || (w && d >= DUE_EVENT) ? pk_shrink(lo, hi) : NULL;
        if (p) { l2_released++; if (dc_pvrmem_not_code) dc_pvrmem_not_code(p); return (uint32_t)(uintptr_t)p; }
    }
    if (l2_nv <= L2_FLOOR) return 0;
    l2_held(inf);
    int old = irq_disable();
    const int raw = hi == ~0u;
    l2_ahead(inf, skip);
    if (raw) for (uint32_t k = 0; k < FK_N; k++) {
        const uint32_t q = l2_of[FK_BASE + k];
        if (q && !fk_in[k] && fk_gen[k] == fk_now) skip[(q - 1) >> 3] |= (uint8_t)(1u << ((q - 1) & 7));
    }
    const uint32_t t = l2_cheapest(inf, skip, &far, &dup);
    if (t != ~0u && (!raw || far >= DUE_NEXT) && (far == ~0u || far == DUE_EVENT || l2_flip - l2_fl[t] >= L2_IDLE_FLIPS))
        for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
            const uint32_t at = (uint32_t)(uintptr_t)l2s[i];
            if (!at || at < lo || at >= hi) continue;
            if (!l2_busy[i] && !L2_BIT(skip, i)) {
                const uint32_t u = i == t || l2_page[i] == 0xFFFF ? 0 : l2_use[i] ? l2_use[i] : 1;
                if (s == ~0u || u < su) { s = i; su = u; }
            }
            skip[i >> 3] |= (uint8_t)(1u << (i & 7));    /* no page moves to a slot of the range */
        }
    const uint32_t pg = s != ~0u ? l2_page[s] : 0xFFFF;
    irq_restore(old);
    if (s == ~0u) return 0;
    const int moved = s != t && l2_move(s, skip);
    if (!moved) l2_whole(s);
    old = irq_disable();
    const int costs = pg != 0xFFFF && l2_page[s] == pg && !L2_BIT(inf, pg) && !(pg >= FK_BASE && fk_in[pg - FK_BASE]) && l2_flip - l2_fl[s] < L2_IDLE_FLIPS && l2_due(pg) != DUE_EVENT;
    if (l2s[s] && !l2_busy[s] && (l2_page[s] == pg || l2_page[s] == 0xFFFF) && !(costs && !moved)) {   /* an only copy in use stays */
        a = (uint32_t)(uintptr_t)l2s[s];
        if (raw && pg < FK_BASE) l2_ceded[pg >> 5] |= 1u << (pg & 31);
        l2_drop(s); l2s[s] = NULL; l2_nv--; l2_released++; l2_count();
    }
    irq_restore(old);
    if (a && dc_pvrmem_not_code) dc_pvrmem_not_code((void *)(uintptr_t)a);
    return a;
}
/* dc_cold_init, before the region is added (no page mapped, the pool is free): head pages -> VRAM, read straight into
 * the pool (as many pages per disc command as the pool holds) and copied to VRAM; then the victim slots */
static pvr_ptr_t l2_head_vram;
static void l2_head_put(uint32_t pg, const uint8_t *data, void *u) {
    (void)u;
    l2s[pg] = (uint8_t *)l2_head_vram + pg * DC_VM_FRAME;
    if (pg < pg_nsum && sum64k(data) != page_sum(pg)) {   /* corrupt decode at init (row F): slot left empty */
        pg_bad++; DC_CRUMB(CR_L2R, 0x30000000u | pg, sum64k(data));
        l2_page[pg] = 0xFFFF; l2_of[pg] = 0;
        return;
    }
    l2_write(pg, pg, data);
    l2_page[pg] = (uint16_t)pg; l2_of[pg] = (uint8_t)(pg + 1);
}
static void l2_init(void *pool, unsigned nframes) {
    for (uint32_t i = 0; i < L2_MAX; i++) l2_page[i] = 0xFFFF;
    if (!(ftag = malloc(nframes * sizeof *ftag))) return;
    for (unsigned i = 0; i < nframes; i++) ftag[i] = 0xFFFF;
    fpool = pool; nfpool = nframes;
    uint32_t size = cold_hi - cold_lo, np = (size + DC_VM_FRAME - 1) / DC_VM_FRAME;
    uint32_t head = L2_HEAD < np ? L2_HEAD : np, pg = 0, avail = pvr_mem_available();
    pvr_ptr_t p = head ? DC_PVRMEM_TOP(head * DC_VM_FRAME) : NULL;   /* permanent: top of VRAM */
    if (!p) { printf("cold: l2: no VRAM for %lu KiB (free %lu KiB)\n", (unsigned long)(head * 64), (unsigned long)(avail >> 10)); return; }
    uint64_t t0 = timer_ms_gettime64();
    /* the head's sectors in as few reads as fit in frames 1.., each page decoded into frame 0 (dc_lzp.c) */
    l2_head_vram = p;
    if (nframes > 1) pg = dc_lzp_read_pages(&cold_file, 0, head, (uint8_t *)pool + DC_VM_FRAME, (nframes - 1) * DC_VM_FRAME,
                                            pool, l2_head_put, NULL);
    if (pg < head) printf("cold: l2: read failed at page %lu\n", (unsigned long)pg);
    l2_head = pg;
    if (!pg) { pvr_mem_free(p); return; }
    l2_fill_ms = (uint32_t)(timer_ms_gettime64() - t0);
    dc_cold_l2_grow(pvr_mem_available());
    printf("cold: l2 head %lu KiB VRAM at %p (free before %lu KiB): pages 0..%lu read in %lu ms; %lu victim slots (adaptive, keep %lu KiB free)\n",
           (unsigned long)(l2_head * 64), p, (unsigned long)(avail >> 10), (unsigned long)l2_head - 1, (unsigned long)l2_fill_ms,
           (unsigned long)l2_nv, (unsigned long)(L2_KEEP >> 10));
}

static int cold_fill_(void *dst, uint32_t va, uint32_t len, void *arg);
static int fill_from_l2;                        /* the last cold_fill_ was an L2 hit (verified in l2_get) */
/* every page-in checked against COLDSUM.BIN: a page that is wrong or does not decode is read again from the disc. One that stays wrong is not
 * run: the fault ends on the hang screen (dc_vmem.c "thread fill failed"). */
#define COLD_TRIES 6
static int cold_fill(void *dst, uint32_t va, uint32_t len, void *arg) {
    uint32_t pg = (va - cold_lo) / DC_VM_FRAME;
    fill_from_l2 = 0;
    uint32_t pt0 = (uint32_t)timer_us_gettime64();
    int rc = cold_fill_(dst, va, len, arg);
    /* an L2 hit was already checked against its slot sum (itself from a checked page): one hash per page-in */
    for (int t = 0; !fill_from_l2 && pg < pg_nsum && rc <= 0; t++) {
        const uint32_t got = rc ? 0 : sum64k(dst);
        if (!rc && got == page_sum(pg)) break;
        pg_bad++; dc_perf_gd[2]++; DC_CRUMB(CR_L2R, (uint32_t)(0x20000000u + ((uint32_t)t << 24)) | pg, got);
        printf("cold: page %lu %s (sum %08lx, want %08lx), read %d\n", (unsigned long)pg, rc ? "does not decode" : "wrong", (unsigned long)got,
               (unsigned long)page_sum(pg), t + 1);
        if (t + 1 == COLD_TRIES) { rc = -1; break; }
        if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = 0xFFFF;   /* not filed in L2 */
        int old = irq_disable();
        uint32_t s = l2_of[pg];
        if (s && !l2_busy[s - 1]) { l2_of[pg] = 0; l2_page[s - 1] = 0xFFFF; }   /* the slot's copy is bad too */
        irq_restore(old);
        pk_lose(pg);
        rc = cold_read(pg, dst) < 0 ? -1 : 0;
    }
    dc_perf_add(DCP_COLD, (uint32_t)timer_us_gettime64() - pt0);   /* perf line (src/prof/dc_hud.c) */
    return rc;
}
static int cold_fill_(void *dst, uint32_t va, uint32_t len, void *arg) {
    (void)arg;
    uint32_t off = va - cold_lo, pg = off / DC_VM_FRAME, nsct;
    int rc;
    l2_note(pg); play_count(pg);
    l2_victim(dst);
    extern volatile uint32_t dc_vm_fault_va;
    if (len == DC_VM_FRAME && (rc = l2_page_in(pg, dc_vm_fault_va - va, dst)) >= 0) {   /* L2 hit: the 4 KiB that faulted (docs/MEMORY_FIT.md 20.12) */
        fill_from_l2 = 1;
#ifndef DC_VM_FAULTLOG
        if (pg >= L2_HEAD || play_on)                   /* victim hits, and head hits during stage play (g84 night: head
                                                         * pages 18-21 = 500 hits / 29 s from code outside the cluster) */
#endif
        pl_add(pg, dc_vm_fault_va);
        count_thread();
        return rc;
    }
    /* COLD.BIN (coldlz.c CLZ1 pages, or the plain image): the page's sectors into the frame, decoded in place */
    if (off >= cold_hi - cold_lo || len != DC_VM_FRAME) return -1;
    if (pg < pg_nsum && pk_get(pg, dst) == 0) {              /* packed in VRAM: decoded; cold_fill checks the sum as after the disc */
        if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)pg;
        pl_add(pg, dc_vm_fault_va);
        count_thread();
        return 0;
    }
    uint64_t t0 = timer_ns_gettime64();
    rc = cold_read(pg, dst);
    nsct = rc > 0 ? (uint32_t)rc : 0;
    fill_ns += timer_ns_gettime64() - t0; fill_sct += nsct;
#ifdef DC_COLD_DEBUG
    printf("cold: fill done rc %d first word %08lx\n", rc, (unsigned long)*(volatile uint32_t *)dst);
#endif
    if (rc < 0) { reads_failed++; return -1; }
    pageins++;
    if (ftag) ftag[((uint8_t *)dst - fpool) / DC_VM_FRAME] = (uint16_t)(off / DC_VM_FRAME);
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


/* Always on: one line every 2 s while page-ins happen ("cold: rate 3.5 pi/s (7 in 2.0 s, total 412, fill 21934 ms)"), so
 * every serial log shows the paging rate of each phase (steady phases should print nothing). */
/* Gameplay cluster (memory plan item 6, i12: the whole cluster [__cold_tier_play, __cold_tier_menu), core first, up to the pin
 * limit; with 32 frames 20 pin, so stage play runs without frame thrash). Gameplay core: .cold tiers fixed at build time (coldsplit.py symbols __cold_tier_NAME from the
 * "#tier" lines of src/mem/cold_order.txt, tests/mem/coldtiers.py). [__cold_tier_play, __cold_tier_day) = code run in
 * every update of day and night stages, [__cold_tier_day, __cold_tier_night) = of day stages only, [__cold_tier_night,
 * __cold_tier_pt) = of night (Werehog) stages only; pt = gameplay code the menus share, play2 = code run in some updates (first), then
 * the rest (tests/mem/coldexec.py, from the functions the cache simulator saw run). All lie in the L2 head (VRAM, read at boot), as do the rest of the
 * gameplay cluster, the menu loops and the stage-load code: pinning reads no disc. When gameplay starts (mode word
 * 0x0087099C = 4 = MActionSonic after another mode, boot also starts at 4, and the action mode's state word
 * [0x00872CAC]+0x1C = 8 = play), this thread copies the core of that stage type into frames and pins them (dc_vm_pin;
 * night: its own core first, then the day core, which holds the shared engine code), up to the pin limit; anything
 * else (load states 1-7, a restart, any other mode) unpins them, so the stage load keeps every frame for the load
 * code. Stage type: the stage record's night flag (0x0087F7C4, 1 = night), the same for every stage. */
extern char __cold_tier_play[] __asm__("__cold_tier_play") __attribute__((weak));
extern char __cold_tier_day[] __asm__("__cold_tier_day") __attribute__((weak));
extern char __cold_tier_night[] __asm__("__cold_tier_night") __attribute__((weak));
extern char __cold_tier_play2[] __asm__("__cold_tier_play2") __attribute__((weak));
extern char __cold_tier_pt[] __asm__("__cold_tier_pt") __attribute__((weak));
extern char __cold_tier_menu[] __asm__("__cold_tier_menu") __attribute__((weak));
extern char __cold_vu1_play[] __asm__("__cold_vu1_play") __attribute__((weak));          /* coldsplit.py: the VU1 */
extern char __cold_vu1_play_end[] __asm__("__cold_vu1_play_end") __attribute__((weak));  /* microcode of the gameplay tiers */
extern char __cold_vu1_more_end[] __asm__("__cold_vu1_more_end") __attribute__((weak));  /* end of the ranked programs behind them */
extern unsigned dc_overlay_hot_pages(uint32_t *va, unsigned max) __attribute__((weak));   /* src/platform/dc_overlay.c */
extern int dc_overlay_contains(uint32_t a) __attribute__((weak));
extern unsigned dc_overlay_pages(uint32_t *key) __attribute__((weak));
extern int dc_overlay_page_submit(uint32_t key, void *dst, dc_disc_req *q) __attribute__((weak));
extern int dc_overlay_page_ok(uint32_t key, void *dst) __attribute__((weak));
#define MODE_VA     0x0087099Cu
#define MODE_ACTION 4u
#define STAGE_VA    0x0087F7B0u
#define NIGHT_VA    0x0087F7C4u
#define MS_PTR_VA   0x00872CACu                               /* action mode object; +0x1C = its state word */
#define MS_PLAY     8u
#define MS_INIT     7u                         /* the last load state; its step word (+0x20) is 7 while the stage is set up (~2 s, code of all kinds goes round),
                                              * 8 from then to the play (0.4-1.2 s) */
#define MS_MISS   10u
#define MS_RESULT 9u                         /* the result screen (func_000EE6E0); 10 = miss or game over, 11 = leave */
static uint32_t core_pinned, core_pages, core_night;
/* Stage play pages the stage list does not name but that keep paging (g84 night: ENM_NIGH window pages 34 / 37, past
 * the overlay's hot prefix, ~12 L2 copies/s at 0.29 ms each; code a relayout has not placed yet) are pinned: every 2 s
 * of play the (up to PH_ROUND) pages with the most page-ins in those 2 s, if >= PH_MIN (2/s), at most PH_MAX.
 * Frame budget of stage play (b190): the stage list alone reaches the pin limit (core 21 + VU1 + overlay hot pages =
 * nframes - DC_VM_PIN_SPARE), so these pins never happened and the hot unlisted pages cycled through the 6 free frames
 * (run_l132 DR: ~15 pages, ~80 L2 copies/s; vram_copy 3.2 ms per picture in b189). At the limit a hot page now takes
 * the pin of the listed page used least: its code ran in none of the window's 8 samples (dc_vm_pin_sample: a UTLB load
 * since the last two flushes; ~25 flushes/s while pages cycle), or in 1-2 of them when the hot page comes in 6 / 24
 * times a second. Until hw-page only a page with no load at all for 2 s was given up: at night 23 pins held secondary
 * code run about once a second while 8 per-frame pages cycled through the 6 free frames (45-110 L2 copies/s, no trade
 * in 34 s). Only a head page (or idle VU1 microcode, ph_trade) is given up, and its head slot holds it afterwards: its
 * eviction files nothing and it returns with one VRAM copy, never from the disc.
 *  - slot not lent: the pin moves, and the page leaves lend_pg (l2_lend / l2_reclaim treat it as unpinned);
 *  - slot lent to the compressed ANON store (l2_lend, from PH_LEND: nearly every pinned head page): the page is copied
 *    into a victim slot (l2_file); only when every victim page is due sooner the head slot is taken back first and the
 *    page copied into it (l2_unlend). ANON-pressure guard: dc_vm_zr_reclaim refuses when the
 *    store cannot take the slot's contents without compressing or without the evictor's frame reserve (then no trade,
 *    "noroom" on the pin line), and at most PH_UNLEND slots are taken back per stage (each is 64 KiB of store that
 *    kept about one ANON frame free; the code frames gained are the same number). */
#define PH_MAX    12u
#define PH_ROUND  6u
#define PH_HOT    12u        /* page-ins in 2 s from which a page takes the pin of one used in 1 of 8 samples (4 x: 2 of 8) */
#define PH_MIN    4u
#define PH_UNLEND PH_MAX
/* reporter ticks (250 ms) of play after the stage list is pinned before its head slots are lent (l2_lend). Was 16 (4 s):
 * every stage start then ran its ANON burst without them (p5 DR / 0x0C / 0x12 / 0x2E / 0x3C: 46-79 stores/s, 250-700 ms/s
 * of ANON CPU in the first 2-4 s of play, near 0 from the window after the lend). A head page is pinned in a frame before
 * its slot is lent (lend_pg), so the slot's copy is unused from the pin on. */
#define PH_LEND   1u
#define PH_OLD    0x100u     /* `cool` of ph_idle / ph_trade: not "used in few samples" but "not used since ph_old", longest unused first */
#define PH_KEEP   8u         /* flips: a page that got its pin or lost it less than that ago neither loses nor gets one */
#define PH_VA     32u        /* pages gained in play that can hold a pin at once: more than the pin limit (19), so a storm is never cut short */
static uint32_t ph_va[PH_VA], ph_fl[PH_VA], ph_n, ph_tot, ph_swaps, ph_unlent, ph_noroom, ph_old;
static struct { uint32_t va, fl; } ph_gone[PH_VA];            /* the last pages that lost their pin, and when (l2_flip) */
static uint32_t ph_gn;
static uint32_t ph_key(uint32_t va) {                         /* L2 key of a .cold or overlay page */
    return va - cold_lo < cold_hi - cold_lo ? (va - cold_lo) / DC_VM_FRAME : DC_OVL_L2KEY + (va - DC_OVL_VA) / DC_VM_FRAME;
}
static int ph_new(uint32_t va) {
    for (uint32_t k = 0; k < ph_n; k++) if (ph_va[k] == va && l2_flip - ph_fl[k] < PH_KEEP) return 1;
    return 0;
}
static int ph_lost(uint32_t va) {
    for (uint32_t k = 0; k < PH_VA; k++) if (ph_gone[k].va == va && l2_flip - ph_gone[k].fl < PH_KEEP) return 1;
    return 0;
}
/* a pinned page to give up, 0 = none. lent 0: a head page whose own slot holds it; 1: a head page whose slot is lent; 2: VU1 microcode, in a
 * storm any other page (overlay, one play_hot pinned): it needs a victim slot */
static uint32_t ph_idle(int lent, unsigned cool) {
    for (unsigned skip = 0; skip < 64; skip++) {
        uint32_t v = cool == PH_OLD ? dc_vm_pin_old(ph_old, skip) : dc_vm_pin_cool(cool, skip);   /* used least in this window, in at most `cool` of its 8 samples */
        if (!v) return 0;
        if (ph_new(v)) continue;
        uint32_t pg = ph_key(v);
        const int head = pg < l2_head && pg < 32, own = head && l2_of[pg] == pg + 1 && !(l2_lent >> pg & 1u), le = head && (l2_lent >> pg & 1u) && (lend_pg >> pg & 1u);
        if (lent == 2 ? !own && !le && (cool == PH_OLD || pg - vu_pg < vu_n) : lent ? le && !l2_busy[pg] : own) return v;
    }
    return 0;
}
static int ph_trade(uint32_t va, uint32_t n, int old) {       /* at the pin limit: 1 = va (n page-ins) holds the pin of a page used less */
    unsigned cool = old ? PH_OLD : n >= 4 * PH_HOT ? 2 : n >= PH_HOT ? 1 : 0;
    int lent = 0;
    uint32_t idle = ph_idle(0, cool);
    /* then a page without a head slot that this stage does not run (microcode: of the 2-3 pages a stage runs 0-2; the enemy overlay's hot block in
     * a boss fight), in none of the 8 samples: with 1-2 of 8 it is needed and comes back at once (rg_g6 mission 98: 5 copies in 2 s). Filed in a
     * victim slot first */
    if (!idle && (idle = ph_idle(2, old ? PH_OLD : 0)) != 0) { if (l2_file(ph_key(idle), (const void *)(uintptr_t)idle)) lent = 2; else idle = 0; }
    if (!idle && (idle = ph_idle(1, cool)) != 0) lent = 1;
    if (!idle || idle == va) return 0;
    uint32_t pg = ph_key(idle);
    if (lent == 1 && !l2_file(pg, (const void *)(uintptr_t)idle)) {   /* still pinned, the frame is the only copy: into a victim slot, */
        if (ph_unlent >= PH_UNLEND || !l2_unlend(pg, 1)) { ph_noroom++; return 0; }   /* else its own slot back from the store */
        ph_unlent++;
    }
    if (pg < 32) lend_pg &= ~(1u << pg);                      /* not lent later, not copied back as a pinned page */
    dc_vm_pin(idle, 1, 0);
    if (dc_vm_pin(va, 1, 1)) {
        for (uint32_t k = 0; k < ph_n; k++) if (ph_va[k] == idle) { ph_n--; ph_va[k] = ph_va[ph_n]; ph_fl[k] = ph_fl[ph_n]; break; }
        ph_gone[ph_gn].va = idle; ph_gone[ph_gn].fl = l2_flip; ph_gn = (ph_gn + 1) % PH_VA;
        ph_swaps++;
        return 1;
    }
    if (dc_vm_pin(idle, 1, 1) && !lent) lend_pg |= 1u << pg;  /* va left meanwhile: as before (a slot taken back stays) */
    return 0;
}
static void play_hot(int storm) {                             /* the pages with the most page-ins of the window */
    const uint32_t min = storm ? 2 : PH_MIN;
    for (uint32_t round = 0; round < PH_ROUND && ph_n < PH_VA; round++) {
        uint32_t best = 0, bn = min - 1;
        for (uint32_t i = 0; i < sizeof play_win; i++) if (play_win[i] > bn) { bn = play_win[i]; best = i; }
        if (bn < min) break;
        play_win[best] = 0;
        uint32_t va;
        if (best < (cold_hi - cold_lo) / DC_VM_FRAME) va = cold_lo + best * DC_VM_FRAME;
        else if (best >= DC_OVL_L2KEY && best < (storm ? FK_BASE : DC_OVL_L2KEY + 2 * DC_OVL_MAXPG) && dc_overlay_contains) {   /* the boss overlays lie past the two windows */
            va = DC_OVL_VA + (best - DC_OVL_L2KEY) * DC_VM_FRAME;
            if (!dc_overlay_contains(va)) continue;           /* no resident overlay code there now */
        } else continue;
        if (ph_lost(va)) continue;
        if (!storm && ph_tot >= PH_MAX) break;                /* the 2 s look: so many pins a play */
        (void)*(volatile uint32_t *)(uintptr_t)va;           /* in (L2 or disc), then pin */
        int swap = 0;
        if (!dc_vm_pin(va, 1, 1) && !(swap = ph_trade(va, bn, storm))) { if (storm) play_win[best] = (uint8_t)bn; break; }   /* the 2 s look has other rules */
        ph_fl[ph_n] = l2_flip; ph_va[ph_n++] = va; ph_tot += !storm;
        if (ph_swaps <= 2 * PH_MAX) printf("cold: play pin %lu (%lu page-ins in %s%s; swaps %lu, slots taken back %lu, noroom %lu)\n", (unsigned long)best, (unsigned long)bn,
               storm ? "a storm" : "2 s", swap ? ", swap" : "", (unsigned long)ph_swaps, (unsigned long)ph_unlent, (unsigned long)ph_noroom);
    }
    ps_n = 0; ps_gen = dc_vm_tlb_gen();
    if (storm) return;                                        /* the counts go on to the 2 s look */
    memset(play_win, 0, sizeof play_win);
    dc_vm_pin_window();
}
/* A scene that runs other code than the pinned pages (a boss's next phase: mission 102, 23 pages in every update, 5 of 19 pins on pages that
 * never ran) sent its pages round the 6 free frames, 300 copies of 2 ms an update, until the 2 s were over. PS_MIN page-ins in a few updates wake this thread
 * instead, and the pinned page unused for the longest goes. What tells: fr[].ld, the flush count at the page's last UTLB load, written by every
 * refill anyway; each eviction of a page in use flushes the UTLB, so a page that runs is loaded again. Only a page without a load since the
 * storm began and for the last EP_FLIPS updates or more is given up: what runs once per update keeps its pin. dc_cold_l2_grow sees to one
 * flush per EP_FLIPS flips, or in a quiet scene every page would look equally old (tests/mem/pins_host.c). */
static void play_storm(void) {
    ph_old = ps_gen < ep_gen[1] ? ps_gen : ep_gen[1];
    play_hot(1);
}
/* Next and warm tiers ("#tier next", "#tier warm" of src/mem/cold_order.txt, tests/mem/coldnext.py): next = every function outside the
 * pinned tiers that a log or a fault line ever saw run in stage play, warm = the code of stage loads, talk scenes and hubs. Read once per
 * stage load / scene entry on this thread, in disc order: one seek, then consecutive sectors, while the loading screen is up, so first
 * uses do not each cost a seek (~160 ms on the faulting game thread). A page already in a frame or in L2 is skipped; its later evictions
 * go to L2 (l2_due). Never while a
 * movie owns the drive (its modes are not in the list). The next tier starts inside the VRAM head when the head has room. */
extern char __cold_tier_next[] __asm__("__cold_tier_next") __attribute__((weak));
extern char __cold_tier_warm[] __asm__("__cold_tier_warm") __attribute__((weak));
extern char __cold_tier_event[] __asm__("__cold_tier_event") __attribute__((weak));
extern char __cold_tier_rare[] __asm__("__cold_tier_rare") __attribute__((weak));
static int warm_touch(uint32_t pg) {                          /* 1 = read from the disc */
    uint32_t va = cold_lo + pg * DC_VM_FRAME, n = pageins;
    if (va >= cold_hi || l2_of[pg] || pk_has(pg) || dc_vm_resident(va)) return 0;
    (void)*(volatile uint32_t *)(uintptr_t)va;
    return pageins != n;
}
static uint32_t game_word(uint32_t va, int *ok) {             /* a PS2 data-window word without backing a page */
    uint32_t m = 0;
    int k = dc_vm_peek(va, &m, 4);
    *ok = 1;
    if (k == 1 || (k < 0 && dc_vm_owns(va))) m = *(volatile uint32_t *)(uintptr_t)va;
    else if (k) *ok = 0;
    return m;
}
/* the load the warm tier was started for is still going on: same mode, in action mode a load state (1..MS_PLAY-1). Else
 * a movie or the stage play may own the drive next. */
static int warm_still(uint32_t m) {
    int ok;
    if (game_word(MODE_VA, &ok) != m || !ok) return 0;
    if (m != MODE_ACTION) return 1;
    uint32_t mp = game_word(MS_PTR_VA, &ok), ms = mp && ok ? game_word(mp + 0x1C, &ok) : 0;
    return ok && ms && ms < MS_PLAY;
}
static uint32_t fo_id = ~0u;                              /* the stage whose list is in place */
static void list_stage(void) {
    int ok;
    const uint32_t id = game_word(STAGE_VA, &ok);
    fo_id = ok ? id : ~0u;
    if (dc_fo_stage) dc_fo_stage(fo_id);
    int old = irq_disable();
    for (uint32_t k = 0; k < FK_N; k++) fk_ls[k] = fo_find(fkey[k].sa, fkey[k].eo) >= 0;
    irq_restore(old);
}
static void warm_load(uint32_t m) {                           /* m: the mode word */
    l2_phase(); fk_now++;                                     /* the file pages of the last stage are ordinary slots now */
    if (m == MODE_ACTION) list_stage();
    unsigned n = 0;
    uint64_t t0 = timer_ms_gettime64();
    for (uint32_t k = 0; k < warm_n && warm_still(m); k++) n += warm_touch(warm_pg + k);
    if (n) printf("cold: warm tier: %u of %lu pages from the disc in %lu ms\n", n, (unsigned long)warm_n, (unsigned long)(timer_ms_gettime64() - t0));
}
static void tier_pages(const char *a, const char *b, uint32_t *pg, uint32_t *n) {   /* pages of [a, b) past the head */
    if (!a || !b || a >= b) return;
    const uint32_t p = ((uint32_t)(uintptr_t)a - cold_lo) / DC_VM_FRAME, e = ((uint32_t)(uintptr_t)b - 1 - cold_lo) / DC_VM_FRAME + 1;
    *pg = p < L2_HEAD ? L2_HEAD : p; *n = e > *pg ? e - *pg : 0;
}
static void tiers_init(void) {
    tier_pages(__cold_tier_next ? __cold_tier_next : __cold_tier_warm, __cold_tier_event ? __cold_tier_event : __cold_tier_rare, &warm_pg, &warm_n);
    tier_pages(__cold_tier_event, __cold_tier_rare, &ev_pg, &ev_n);
    if (ev_n && ev_pg < warm_pg + warm_n) { ev_n -= warm_pg + warm_n - ev_pg; ev_pg = warm_pg + warm_n; }   /* the page both share is warm */
    tier_pages(__cold_tier_next, __cold_tier_warm, &next_pg, &next_n);
    tier_pages(__cold_vu1_play, __cold_vu1_play_end, &vu_pg, &vu_n);
    tier_pages(__cold_vu1_play_end, __cold_vu1_more_end, &vm_pg, &vm_n);
    if (vm_n && vm_pg < vu_pg + vu_n) { vm_n -= vu_pg + vu_n - vm_pg; vm_pg = vu_pg + vu_n; }   /* the page both share is the plays' */
}
/* In play, once the stage list is pinned: a page of the next or warm tier that neither a frame nor L2 holds (the load's own code or its textures
 * took the slot after warm_load) is read again, one at a time in disc order (the next as soon as one is in: one seek for all of them), while L2 has a slot for it that holds nothing worth as much. Nothing waits
 * for a read: it is queued here and filed later (next_poll, every 20 ms while one is under way), so play_watch stays on time. It is not urgent and
 * holds no pager lock: a page-in of the game goes on beside it, its disc read goes first (of the same page too: that is read twice). */
static uint8_t next_try[32 + DC_OVL_MAXPG];                              /* frames taken for a page in this play (after it: left_keep): again only into a spare slot (textures took the
                                                           * slot and gave it back; at night the file pages have it, and keep it), 4 at most */
static uint8_t ev_try[32];                                /* the same for the event tier: a second time only into a spare slot, then never again in this play */
extern int dc_disc_idle(void) __attribute__((weak));       /* dc_disc.c: an event page is not queued behind anybody (music, voices, the game) */
extern int dc_disc_music(void) __attribute__((weak));      /* same file: a stream is being opened, the sweep waits */
#define EV_GAP_MS 500u                                    /* from one read of it to the next: the file read-ahead starts in between */
static dc_disc_req next_rq;
static void *next_f;                                      /* the frame being read into; NULL: no read under way */
static uint32_t next_rd, next_t0;                         /* its page, start (ms) */
static volatile uint8_t next_go, next_due;                /* the play's stage list is in place: the sweep may run; it still has pages to read */
extern int dc_vm_ahead_on(void) __attribute__((weak));    /* dc_vmem.c: a file page is being read ahead */
int dc_cold_code_due(void) { return next_due; }           /* the file read-ahead starts no page meanwhile: the drive stays with one sweep */
static void next_poll(void) {                             /* every tick, in play or not */
    if (!next_f || (next_rq.state != DC_DISC_REQ_OK && next_rq.state != DC_DISC_REQ_ERR)) return;
    const uint32_t pg = next_rd;
    int ok = next_rq.state == DC_DISC_REQ_OK && (pg >= DC_OVL_L2KEY ? dc_overlay_page_ok(pg, next_f)
        : dc_lzp_page_finish(pg, next_f) >= 0 && (pg >= pg_nsum || sum64k(next_f) == page_sum(pg)));
    if (ok) ok = l2_file(pg, next_f) || pk_has(pg);
    else pk_lose(pg);
    dc_vm_frame_give(next_f); next_f = NULL;
    printf("cold: page %lu read ahead in %lu ms%s\n", (unsigned long)pg, (unsigned long)((uint32_t)timer_ms_gettime64() - next_t0), ok ? "" : ", not kept");
}
static int page_away(uint32_t pg) { return !l2_of[pg] && !pk_has(pg) && !dc_vm_resident(key_va(pg)); }
static int any_room(uint32_t pg, int spare) { return pk_room(pg, spare) || l2_room(pg, spare); }
static int next_read(uint32_t pg, int spare) {             /* queue the read of one page (none is under way) if L2 has room for it; 1: a frame was taken for it */
    if (!any_room(pg, spare)) return 0;
    void *f = dc_vm_frame_take(l2_victim);
    if (!f) return -1;
    /* asked again: the page this frame held was filed just now and may have that slot */
    if (!any_room(pg, spare) || (pg >= DC_OVL_L2KEY ? dc_overlay_page_submit(pg, f, &next_rq) : dc_lzp_page_submit(&cold_file, pg, f, &next_rq)) != 0) dc_vm_frame_give(f);
    else { next_rd = pg; next_t0 = (uint32_t)timer_ms_gettime64(); next_f = f; }
    return 1;
}
static void next_keep(void) {
    if (next_f) return;
    uint32_t k0 = 0;
    const uint32_t on = dc_overlay_pages ? dc_overlay_pages(&k0) : 0;
    if (ovl_k0 != k0 || ovl_n != on) { const int old = irq_disable(); ovl_k0 = k0; ovl_n = on; irq_restore(old); }   /* l2_due reads both, in any context */
    for (uint32_t k = 0; k < warm_n + on; k++) {          /* the next tier, the rest of the warm one, then the enemy overlay */
        const uint32_t pg = k < warm_n ? warm_pg + k : k0 + (k - warm_n);
        uint8_t *t = &next_try[k < warm_n ? k & 31 : 32 + ((k - warm_n) & (DC_OVL_MAXPG - 1))];
        if (*t >= 4 || !page_away(pg)) continue;
        const int spare = *t > 0 || (l2_ceded[pg >> 5] >> (pg & 31) & 1u);
        if (!any_room(pg, spare)) continue;
        next_due = 1;                                     /* first the word, then the look: ra_pass does the same, so one of the two waits */
        if (dc_vm_ahead_on && dc_vm_ahead_on()) return;   /* the file page under way first; it is the last one */
        if (dc_disc_music && dc_disc_music()) return;     /* the row of music pieces first; next_due keeps the file read-ahead away, too */
        const int r = next_read(pg, spare);
        if (!r) continue;
        if (r > 0) ++*t;
        next_due = next_f != NULL;
        return;
    }
    next_due = 0;
    for (uint32_t k = 0; k < vm_n + ev_n && k < sizeof ev_try; k++) {   /* then the event tier, the microcode first: gives way to a file page, and holds it back only while its own read runs */
        uint8_t *t = &ev_try[k];
        const uint32_t pg = k < vm_n ? vm_pg + k : ev_pg + (k - vm_n);
        if (*t >= 2 || !page_away(pg)) continue;
        const int spare = *t > 0 || (l2_ceded[pg >> 5] >> (pg & 31) & 1u);
        if (!any_room(pg, spare)) continue;
        if ((uint32_t)timer_ms_gettime64() - next_t0 < EV_GAP_MS || (dc_disc_idle && !dc_disc_idle()) || (dc_disc_music && dc_disc_music())) return;
        next_due = 1;                                     /* as above */
        const int r = dc_vm_ahead_on && dc_vm_ahead_on() ? 0 : next_read(pg, spare);
        if (r > 0) ++*t;
        next_due = next_f != NULL;
        return;
    }
}
#define PW_MAX 24u   /* pages listed at stage entry: core first, then the rest of the gameplay cluster (pinned up to the
                      * pin limit, frames - DC_VM_PIN_SPARE; past it they are only copied in and the clock keeps them) */
/* The stage is left (goal, game over, quit): the update that tears it down also builds the next mode and loads its enemy overlay, in the
 * original too, and ran 10-14 pages of the next and warm tiers, one seek each. Read here first, in disc order: one seek. What has no slot
 * worth less stays away (a page-in as before). play_watch does the same a page per tick while the result screen is up. */
static int page_ahead(uint32_t pg) {                         /* read now, on the calling thread; 1: kept */
    void *f = any_room(pg, 0) ? dc_vm_frame_take(l2_victim) : NULL;
    if (!f) return 0;
    int ok = any_room(pg, 0) && dc_lzp_read_page(&cold_file, pg, f, 1) >= 0 && (pg >= pg_nsum || sum64k(f) == page_sum(pg));
    if (ok) ok = l2_file(pg, f) || pk_has(pg);
    else pk_lose(pg);
    dc_vm_frame_give(f);
    return ok;
}
extern int dc_hw_limit(void) __attribute__((weak));          /* dc_hwwatch.c */
extern uint32_t __real_func_000E7DC0(uint32_t);
uint32_t __wrap_func_000E7DC0(uint32_t self) {               /* MActionSonic_vfunc02 */
    unsigned n = 0;
    uint64_t t0 = timer_ms_gettime64();
    quit = 1; left = 1; miss = 0; play_on = 0;                          /* play_watch unpins at its next tick */
    for (uint32_t pg = warm_pg; pg < warm_pg + warm_n; pg++) if (page_away(pg)) n += page_ahead(pg);
    printf("cold: stage left: %u of %lu pages read ahead in %lu ms, hang report after %d s\n", n, (unsigned long)warm_n, (unsigned long)(timer_ms_gettime64() - t0), dc_hw_limit ? dc_hw_limit() : 0);
    return __real_func_000E7DC0(self);
}
static void left_keep(void) {                                 /* result screen: one page at a time */
    if (next_f) return;
    for (uint32_t pg = warm_pg; pg < warm_pg + warm_n; pg++) {
        uint8_t *t = &next_try[(pg - warm_pg) & 31];
        if (*t >= 2 || !page_away(pg)) continue;
        const int r = next_read(pg, 0);
        if (!r) continue;
        if (r > 0) ++*t;
        return;
    }
}
#ifndef DC_NOSTATS
/* one line a play: victim slots that are empty + hold a spare copy at the play start, at GO (150 updates later, as dc_bench.c) and at their
 * lowest in the first 10 s after it. Only looks; nothing after those 10 s. */
#define SL_UPD_VA 0x00874524u
static struct { uint32_t on, u0, e[3], d[3], n[3]; uint64_t go; } sl;
static void sl_look(uint32_t *e, uint32_t *d, uint32_t *n) {
    uint8_t inf[sizeof l2_of / 8];
    l2_held(inf);
    *e = *d = *n = 0;
    for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
        if (!l2s[i]) continue;
        const uint32_t q = l2_page[i];
        ++*n;
        if (q == 0xFFFF) ++*e; else if (L2_BIT(inf, q) || (q >= FK_BASE && fk_in[q - FK_BASE])) ++*d;
    }
}
/* every 10 s of play: whose pages the victim slots hold (a page some frame holds too counts under "spare" only) */
static void sl_who(void) {
    uint8_t inf[sizeof l2_of / 8];
    uint32_t c[10] = { 0 };
    l2_held(inf);
    for (uint32_t i = L2_HEAD; i < L2_MAX; i++) {
        if (!l2s[i]) continue;
        const uint32_t q = l2_page[i], k = q - FK_BASE;
        ++c[q == 0xFFFF ? 0 : L2_BIT(inf, q) || (q >= FK_BASE && fk_in[k]) ? 1 : q >= FK_BASE ? (fk_pl[k] > 1 ? 8 : 6 + fk_pl[k])
            : q >= DC_OVL_L2KEY ? 5 : q - next_pg < next_n ? 2 : q - warm_pg < warm_n ? 3 : ev_has(q) ? 9 : 4];
    }
    printf("cold: slots of: empty %lu spare %lu | next %lu warm %lu event %lu other code %lu overlay %lu | file pages not asked %lu once %lu more %lu\n", (unsigned long)c[0],
           (unsigned long)c[1], (unsigned long)c[2], (unsigned long)c[3], (unsigned long)c[9], (unsigned long)c[4], (unsigned long)c[5], (unsigned long)c[6], (unsigned long)c[7], (unsigned long)c[8]);
}
static void sl_print(void) {
    if (sl.on == 2) printf("cold: free slots 0x%02lx: play start %lu+%lu of %lu | GO %lu+%lu of %lu | low 10 s %lu+%lu of %lu (empty + spare copy)\n",
        (unsigned long)fp_stage, (unsigned long)sl.e[0], (unsigned long)sl.d[0], (unsigned long)sl.n[0], (unsigned long)sl.e[1], (unsigned long)sl.d[1],
        (unsigned long)sl.n[1], (unsigned long)sl.e[2], (unsigned long)sl.d[2], (unsigned long)sl.n[2]);
    sl.on = 0;
}
static void sl_tick(void) {                              /* reporter thread, in play */
    int ok;
    uint32_t e, d, n;
    if (!sl.on) return;
    if (sl.on == 1) {
        const uint32_t u = game_word(SL_UPD_VA, &ok);
        if (!ok || u - sl.u0 < 150) return;
        sl.on = 2; sl.go = timer_ms_gettime64();
        sl_look(&sl.e[1], &sl.d[1], &sl.n[1]);
        sl.e[2] = sl.e[1]; sl.d[2] = sl.d[1]; sl.n[2] = sl.n[1];
        return;
    }
    sl_look(&e, &d, &n);
    if (e + d < sl.e[2] + sl.d[2]) { sl.e[2] = e; sl.d[2] = d; sl.n[2] = n; }
    if (timer_ms_gettime64() - sl.go >= 10000) sl_print();
}
#endif
/* What every play runs first and no load does: the resident overlays' hot blocks (ENM_NIGH at night: ovl_fill refilled its hot page at every
 * eviction). The gameplay VU1 microcode is only read before the play, not pinned: the programs still in it are those without a native version,
 * which a play runs now and then; its page leaves its frame for a VRAM slot (1 ms back) and has the rank of the next tier there (l2_due). */
static uint32_t first_pages(uint32_t *pg) { return dc_overlay_hot_pages ? dc_overlay_hot_pages(pg, PW_MAX / 4) : 0; }
/* The stage is set up (func_000EBE40, state 7 of the action mode, has asked for state 8, the play): what the play runs first comes now, pinned, on the
 * game's thread, behind the loading screen. The next update is the play's first: the word this waits for stands for one update only, and a look every 250 ms
 * missed it in half of the plays, which then read these pages from the disc in their first updates (0.3-0.6 s). Kept in VRAM through the load they cost the
 * slots of the stage's file pages. */
extern uint32_t __real_func_000EBE40(uint32_t);
uint32_t __wrap_func_000EBE40(uint32_t self) {
    const uint32_t v = __real_func_000EBE40(self);
    uint32_t pg[PW_MAX];
    if (!cold_lo || !__cold_tier_play || *(volatile uint32_t *)(uintptr_t)(self + 0x20) != MS_PLAY) return v;
    const uint32_t t0 = (uint32_t)timer_ms_gettime64(), n = first_pages(pg);
    uint32_t pins = 0;
    for (uint32_t k = 0; k < vu_n; k++) (void)*(volatile uint32_t *)(uintptr_t)(cold_lo + (vu_pg + k) * DC_VM_FRAME);
    for (uint32_t k = 0; k < n; k++) { (void)*(volatile uint32_t *)(uintptr_t)pg[k]; pins += (uint32_t)dc_vm_pin(pg[k], 1, 1); }
    core_pinned += pins;                                      /* play_watch leaves the pins alone from here to the play, and lists them again there */
    printf("cold: before the play: %lu of %lu pages pinned in %lu ms\n", (unsigned long)pins, (unsigned long)n, (unsigned long)((uint32_t)timer_ms_gettime64() - t0));
    return v;
}
static void play_watch(void) {
    static uint32_t other, next, tries, active, hot_tick, lend_tick, pg[PW_MAX];
    static uint32_t warm_key;                                 /* mode (+ stage load) the warm tier was loaded for; 0 in play */
    if (!__cold_tier_play || !__cold_tier_night || !__cold_tier_play2 || !cold_lo) return;
    int ok;
    uint32_t m = game_word(MODE_VA, &ok);
    if (!ok) return;
    uint32_t d0 = (uint32_t)(uintptr_t)__cold_tier_play & ~(DC_VM_FRAME - 1), n1 = (uint32_t)(uintptr_t)(__cold_tier_pt ? __cold_tier_pt : __cold_tier_play2);
    uint32_t e = __cold_tier_menu ? ((uint32_t)(uintptr_t)__cold_tier_menu + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1) : n1;   /* cluster end */
    if (e < n1) e = n1;
    uint32_t ms = 0, mp = m == MODE_ACTION ? game_word(MS_PTR_VA, &ok) : 0;
    if (mp && ok) ms = game_word(mp + 0x1C, &ok);
    if (mp && ok && ms == MS_INIT && other && !active && game_word(mp + 0x20, &ok) == 8u && ok) {
        dc_vm_mix(l2_victim, l2_nv ? 8 : 0);                  /* the pins are made (func_000EBE40, above): fewer where the pins leave no two frames beside them */
        return;
    }
    ok = 1;
    if (m != MODE_ACTION || !ok || ms != MS_PLAY) {           /* not in gameplay: release the core */
        uint32_t key = m == MODE_ACTION ? (ok && ms && ms < MS_PLAY ? 0x100u : 0u) : m == 6 || m == 14 || m == 15 ? m : 0;   /* adventure, world, scenario */
        int warm = key && key != warm_key && (other || m != MODE_ACTION);
        warm_key = key;
        if (m && m != MODE_ACTION) other = 1;
        /* A pinned head page whose slot the compressed store still holds (lend_pg & l2_lent) stays pinned: its frame is
         * its only copy (lap4519dr: 11-14 of 12-18 lent slots still held at play end, 407 later disc page-ins of head
         * pages; docs/MEMORY_FIT.md 20.5). l2_reclaim copies it back into its slot when the store has room (this
         * tick or a later one), then the pin goes. */
        if (l2_lent) l2_reclaim(core_pinned != 0 || held_pg != 0);   /* before the unpins: a pinned frame is resident */
        uint32_t keep = lend_pg & l2_lent;
        if (core_pinned) {
            for (uint32_t va = d0; va < e; va += DC_VM_FRAME) {
                uint32_t p = (va - cold_lo) / DC_VM_FRAME;
                if (!(p < 32 && (keep >> p & 1u))) dc_vm_pin(va, 1, 0);
            }
            for (uint32_t k = 0; k < core_pages; k++) if (pg[k] < d0 || pg[k] >= e) dc_vm_pin(pg[k], 1, 0);   /* overlay hot pages */
        }
        for (uint32_t back = held_pg & ~keep, p = 0; back; p++, back >>= 1)   /* held since an earlier tick, slot back now */
            if (back & 1u) dc_vm_pin(cold_lo + p * DC_VM_FRAME, 1, 0);
        if (keep != held_pg && !core_pinned) printf("cold: l2 held pins %u (slots back: unpinned %u)\n", (unsigned)__builtin_popcount(keep),
                                                    (unsigned)__builtin_popcount(held_pg & ~keep));
        held_pg = keep;
        for (uint32_t k = 0; k < ph_n; k++) dc_vm_pin(ph_va[k], 1, 0);   /* play_hot pins */
        ph_n = 0;
#ifndef DC_NOSTATS
        if (active) { fp_flush(); sl_print(); }               /* play left within the 10 s */
#endif
        if (active) { left = 1; memset(next_try, 0, sizeof next_try); memset(ev_try, 0, sizeof ev_try); pl_flush(); play_pages(); printf("cold: play end (%u pinned head pages held: slots still lent)\n", (unsigned)__builtin_popcount(keep)); }   /* tests/mem/faultphase.py: stage play spans */
        miss = left && !quit && m == MODE_ACTION && ms == MS_MISS;
        core_pinned = 0; core_pages = 0; active = 0; play_on = 0; next_go = next_due = 0; ps_ok = 0; lend_pg = keep; lend_tick = 0;
        /* The update that restarts a stage, a load's and a menu's run 40 pages, about 5 of 16 parts of each, more than there are frames: they went round
         * (0x18, restart after a fall: one update of 2 s, three pages in turn).  So parts here too, in more frames than the play leaves */
        dc_vm_mix(l2_victim, l2_nv ? 8 : 0);                 /* (a movie takes the slots: then all pages come whole, from the disc) */
        if (key || m != MODE_ACTION) left = 0;
        else if (left && ms == MS_RESULT) left_keep();            /* not in state 10: a miss goes back to play without a load */
        if (warm) warm_load(m);
        return;
    }
    if (!other) return;
    if (!active) {                                            /* stage entry: the page list of this stage type */
        active = 1; next = 0; tries = 0; core_pages = 0; warm_key = 0;
        dc_vm_mix(NULL, 0);                                   /* the pins need the frames */
        memset(play_win, 0, sizeof play_win);
        list_stage();                                         /* the load's asks do not count */
        l2_play_start();
#ifndef DC_NOSTATS
        fp_stage = game_word(NIGHT_VA - 0x14, &ok);           /* CGameSetting: the stage id */
        sl.u0 = game_word(SL_UPD_VA, &ok); sl.on = 1;
        sl_look(&sl.e[0], &sl.d[0], &sl.n[0]);
#endif
        ph_n = ph_tot = 0; ps_ok = 0; ps_n = 0; ps_gen = dc_vm_tlb_gen(); play_on = 1; miss = 0; left = 0; quit = 0;
        memset(ph_gone, 0, sizeof ph_gone);
        ph_unlent = 0; memset(next_try, 0, sizeof next_try); memset(ev_try, 0, sizeof ev_try);
        core_night = game_word(NIGHT_VA, &ok) == 1 && ok;
        pl_flush();
        printf("cold: play start%s\n", core_night ? " (night)" : "");
        core_pages = first_pages(pg);                         /* pinned in the load: the flush makes the touches below count as uses in this play */
        dc_vm_flush();
        /* the common core, the core of this stage type, pt + play2, and last the pages only the other type runs */
        uint32_t s1 = (uint32_t)(uintptr_t)(__cold_tier_day ? __cold_tier_day : __cold_tier_night), s2 = (uint32_t)(uintptr_t)__cold_tier_night;
        const uint32_t part[4][2] = { { d0, s1 }, { core_night ? s2 : s1, core_night ? n1 : s2 }, { n1, e }, { d0, e } };
        for (int i = 0; i < 4; i++)
            for (uint32_t va = part[i][0] & ~(DC_VM_FRAME - 1); va < part[i][1] && core_pages < PW_MAX; va += DC_VM_FRAME) {
                uint32_t k = 0;
                while (k < core_pages && pg[k] != va) k++;
                if (k == core_pages) pg[core_pages++] = va;   /* not listed yet (a page two parts share) */
            }
    }
    while (next < core_pages && tries < 64) {                /* copy in (L2 head) and pin, one page at a time */
        uint32_t va = pg[next], hp = va - cold_lo < l2_head * DC_VM_FRAME && l2_head <= 32 ? (va - cold_lo) / DC_VM_FRAME : 32;
        if (hp < 32 && (held_pg >> hp & 1u)) {                /* still pinned since the last play end (slot lent): no unpin gap */
            held_pg &= ~(1u << hp); lend_pg |= 1u << hp; core_pinned++; next++;
            continue;
        }
        (void)*(volatile uint32_t *)(uintptr_t)va;
        tries++;
        if (dc_vm_pin(va, 1, 1)) {
            core_pinned++; next++;
            if (va - cold_lo < l2_head * DC_VM_FRAME && l2_head <= 32) lend_pg |= 1u << ((va - cold_lo) / DC_VM_FRAME);   /* head page */
        }
        else if (dc_vm_resident(va)) next++;                  /* resident, not pinnable (pin limit): the clock keeps it */
    }
    dc_vm_pin_sample();
    ps_ok = next >= core_pages;
    if (ps_ok && play_on) dc_vm_mix(l2_victim, 4);             /* the frames left over: parts of many pages */
    if (next >= core_pages && !(++hot_tick & 7)) play_hot(0); /* list done: every 2 s (8 reporter ticks) */
    if (next >= core_pages && lend_tick < PH_LEND && ++lend_tick == PH_LEND) l2_lend();   /* (a pause does not lend) */
    if (lend_tick >= PH_LEND) { next_go = 1; next_keep(); }
    if (l2_lent) dc_vm_zr_migrate(4);                        /* RAM zframes into the lent VRAM, pool frames to ANON */
}
#ifdef DC_NOSTATS
int dc_cold_raw(uint32_t *v) {   /* for dc_vmem.c raw_line, tools/prof/pgline.py: pages from the disc, time in us, L2 hits, slots now, file pages found in L2, not found, 1 play / 2 after it */
    v[0] = pageins; v[1] = (uint32_t)(fill_ns / 1000u); v[2] = l2_hits; v[3] = l2_head + l2_nv + pk_n; v[4] = fk_hits; v[5] = fk_miss; v[6] = play_on ? 1 : dc_cold_in_play() ? 2 : 0;
    return 0;
}
#endif
#ifndef DC_NOSTATS
extern void dc_maskwatch_report(void);
#endif
static void *rate_reporter(void *a) {
    (void)a;
    uint32_t tick = 0;
    uint64_t due = timer_ms_gettime64() + 250;
#ifndef DC_NOSTATS
    uint32_t last = 0, last_h = 0;
    uint64_t t0 = timer_ms_gettime64();
#endif
    for (;;) {
        const uint64_t now = timer_ms_gettime64();
        if (now < due) {
            const unsigned w = (unsigned)(due - now), sw = (next_f || next_due) && w > 20 ? 20 : w;   /* a page of the sweep is under way, or it waits for a file page: look often */
            if (sem_wait_timed(&ps_wake, sw) == 0) {
                if (ps_ok && ps_n >= PS_MIN) play_storm();     /* ps_n: 0 after a look, so signals left over do nothing */
                continue;
            }
            if (sw < w) {
                next_poll();
                if (!next_f && next_go && play_on) next_keep();
                continue;
            }
        }
        next_poll();
        play_watch();
        due = timer_ms_gettime64() + 250;
#ifndef DC_NOSTATS
        if (play_on) sl_tick();
        if (play_on && !((tick + 1) % 40)) sl_who();
#endif
        if (play_on && !((tick + 1) & 63)) play_pages();   /* every 16 s of stage play */
        if (++tick & 7) continue;
        pl_flush(); fp_flush();
#ifndef DC_NOSTATS
        dc_maskwatch_report();
        uint32_t n = pageins, h = l2_hits; uint64_t t1 = timer_ms_gettime64();
        if (n != last || h != last_h) {
            last_h = h;
            uint32_t d = n - last, ms = (uint32_t)(t1 - t0);
            pk_line();
            printf("cold: rate %lu.%lu pi/s (%lu in %lu ms, total %lu, fill %lu ms, %lu us each) | l2 hits %lu (%lu us each, +%lu parts) victims %lu (%lu us each, refused %lu, over spare copies %lu) slots %lu+%lu (min %lu max %lu, grown %lu released %lu, idle %lu, dup %lu, span %lu, floor %lu, moved %lu, keep %lu KiB max %lu) core %lu/%lu pinned%s | file pages: hit %lu miss %lu filed %lu refused %lu, read ahead %lu used %lu (not of the list %lu used %lu) | sum bad l2 %lu disc %lu\n",
                   (unsigned long)(d * 1000 / ms), (unsigned long)(d * 10000 / ms % 10), (unsigned long)d, (unsigned long)ms,
                   (unsigned long)n, (unsigned long)(fill_ns / 1000000), (unsigned long)(n ? fill_ns / 1000 / n : 0), (unsigned long)l2_hits,
                   (unsigned long)(l2_hits ? l2_hit_ns / 1000 / l2_hits : 0), (unsigned long)l2_parts, (unsigned long)l2_victims,
                   (unsigned long)(l2_victims ? l2_vict_ns / 1000 / l2_victims : 0), (unsigned long)l2_refused, (unsigned long)l2_dupt, (unsigned long)l2_head, (unsigned long)l2_nv,
                   (unsigned long)(l2_nv_min == ~0u ? 0 : l2_nv_min), (unsigned long)l2_nv_max, (unsigned long)l2_grown, (unsigned long)l2_released,
                   (unsigned long)l2_released_idle, (unsigned long)l2_released_dup, (unsigned long)l2_span, (unsigned long)l2_floor_hits, (unsigned long)l2_moved,
                   (unsigned long)(l2_keep >> 10), (unsigned long)(l2_keep_max >> 10), (unsigned long)core_pinned, (unsigned long)core_pages, core_night ? " (night)" : "",
                   (unsigned long)fk_hits, (unsigned long)fk_miss, (unsigned long)fk_puts, (unsigned long)fk_ref, (unsigned long)fk_nah, (unsigned long)fk_uah, (unsigned long)fk_nan, (unsigned long)fk_uan, (unsigned long)l2_bad_r, (unsigned long)pg_bad);
            l2_nv_min = l2_nv_max = l2_nv; l2_keep_max = l2_keep;
            last = n;
        }
        {   /* UTLB-miss split of the same 2 s: resident code-page refills (C handler) vs page-ins (frame fills) vs ANON
             * refills (vector + C) and DIRECT refills; flushes = dc_vm tlb_gen steps (each drops every dynamic entry) */
            extern uint32_t dc_vm_paged_vector_hits(void) __attribute__((weak));   /* dc_vmem.c: refills served in the vector */
            static uint32_t lr, la, ld, lg, lp, lv;
            uint32_t cr = dc_vm_stats.miss_paged_resident, ca = dc_vm_stats.miss_anon, cd = dc_vm_stats.miss_direct, cg = dc_vm_tlb_gen();
            uint32_t cv = dc_vm_paged_vector_hits ? dc_vm_paged_vector_hits() : 0;
            if (cr != lr || cg != lg || n != lp) {
                extern int dc_vm_flush_sites(char *buf, int len) __attribute__((weak));   /* dc_vmem.c: flushes by source line */
                char fs[96] = "";
                if (dc_vm_flush_sites) dc_vm_flush_sites(fs, sizeof fs);
                uint32_t ms = (uint32_t)(t1 - t0) ? (uint32_t)(t1 - t0) : 1;
                printf("cold: tlb %lu ms: code refills %lu (vector %lu), page-ins %lu, anon refills %lu, direct %lu, flushes %lu%s | dc_vmem.c lines%s\n", (unsigned long)ms,
                       (unsigned long)(cr - lr), (unsigned long)(cv - lv), (unsigned long)(n - lp), (unsigned long)(ca - la), (unsigned long)(cd - ld),
                       (unsigned long)(cg - lg), play_on ? " (play)" : "", fs);
                lr = cr; la = ca; ld = cd; lg = cg; lp = n; lv = cv;
            }
        }
#endif
#ifndef DC_NOSTATS
        t0 = t1;
#endif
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

/* Fault report (interrupts off): the paged code that lies in frames now, 4 KiB at a time, against its sums.  One line in b: parts looked at, wrong ones, the
 * first of these with where they lie.  Wrong code and a fault of the game's or the emulator's own look alike in a register dump (0x4E, c25s: a day's search) */
static uint32_t verify_part(uint32_t va, uint32_t pg, uint32_t k, char *b, int n, int *m, uint32_t *bad) {
    const void *const p = dc_vm_code_at(va);
    const uint16_t *const sums = p ? part_sums(pg) : NULL;
    if (!sums) return 0;
    const uint32_t s = sum_part(p);
    if (s != sums[k] && ++*bad <= 6 && *m < n)
        *m += snprintf(b + *m, (size_t)(n - *m), " %08lx@%08lx", (unsigned long)va, (unsigned long)(uintptr_t)p);
    return 1;
}
void dc_cold_verify(char *b, int n) {
    uint32_t seen = 0, bad = 0;
    int m = 0;
    char w[160]; w[0] = 0;
    for (uint32_t pg = 0; pg < pg_nsum; pg++) for (uint32_t k = 0; k < 16; k++) seen += verify_part(cold_lo + pg * DC_VM_FRAME + k * DC_VM_PART, pg, k, w, sizeof w, &m, &bad);
    for (uint32_t o = 0; o < DC_OVL_VSIZE; o += DC_VM_PART) seen += verify_part(DC_OVL_VA + o, DC_OVL_L2KEY + o / DC_VM_FRAME, o / DC_VM_PART & 15u, w, sizeof w, &m, &bad);
    snprintf(b, (size_t)n, "CODESUM: %lu parts in RAM, %lu wrong%s\n", (unsigned long)seen, (unsigned long)bad, w);
}
int dc_cold_contains(uint32_t addr) { return addr - cold_lo < cold_hi - cold_lo; }

int dc_cold_init(const char *path, unsigned nframes) {
    if (!__cold_start || (uintptr_t)__cold_end == (uintptr_t)__cold_start) return 0;
    cold_lo = (uint32_t)(uintptr_t)__cold_start;
    cold_hi = (uint32_t)(uintptr_t)__cold_end;
    if (dc_disc_open(path, &cold_file) != 0) { printf("cold: %s missing\n", path); return -1; }
    {   dc_disc_file sf;                                 /* COLDSUM.BIN: the parts' checksums (tools/coldsum.py), 32 bytes a page */
        const uint32_t np = (cold_hi - cold_lo + DC_VM_FRAME - 1) / DC_VM_FRAME;
        if (dc_disc_open("COLDSUM.BIN", &sf) == 0 && sf.size == np * 32 && (pg_sum = memalign(32, (sf.size + 2047) & ~2047u))) {
            if (dc_disc_read_bytes(&sf, 0, sf.size, pg_sum) == 0) pg_nsum = np; else { free(pg_sum); pg_sum = NULL; }
        }
    }
    if (pg_nsum) dc_lzp_got = pk_put;                      /* unchecked bytes stay out */
    int lz = dc_lzp_open(&cold_file, cold_hi - cold_lo);   /* COLD.BIN = this ELF's .cold image, CLZ1-packed or plain */
    if (lz < 0) {
        printf("cold: %s is %lu bytes, not CLZ1 or the plain .cold of %lu (stale COLD.BIN?)\n", path,
               (unsigned long)cold_file.size, (unsigned long)(cold_hi - cold_lo));
        return -1;
    }
    printf("cold: %s %s, %lu KiB for %lu KiB of .cold\n", path, lz ? "CLZ1 pages (decoded in place)" : "plain image",
           (unsigned long)(cold_file.size >> 10), (unsigned long)((cold_hi - cold_lo) >> 10));
    void *pool = pre_pool && pre_n == nframes ? pre_pool : NULL;
    if (!pool) { free(pre_pool); pre_pool = NULL; pool = memalign(DC_VM_FRAME, nframes * DC_VM_FRAME); }
    if (!pool) { printf("cold: no memory for %u frames\n", nframes); return -1; }
    if (dc_vm_init(pool, nframes) != 0) return -1;
    tiers_init();
    l2_init(pool, nframes);
    dc_vm_noblock_thread("gdrom");                       /* dc_disc reader: a page-in there would wait for itself */
    uint32_t size = (cold_hi - cold_lo + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1);
    if (dc_vm_add_paged(cold_lo, size, NULL, cold_fill, NULL) != 0 || dc_vm_set_part(cold_lo, cold_part) != 0) { printf("cold: add_paged failed\n"); return -1; }
    dc_vm_set_part(DC_OVL_VA, cold_part);                 /* there is none in builds without overlays */
    /* Stacks: a rate line (printf) plus play_watch's page touches (a cold-code or dropped-page fault runs the pager on
     * this stack, ~3 KiB) need far less than the KOS default 32 KiB: 12 KiB (cold-rate 8 KiB: g57 high water 908 B), canary-guarded (docs/MEMORY_FIT.md 21,
     * i14; PROF builds print the high water as "stk: cold-rate"). */
#ifdef DC_COLD_REPORT
    { static const kthread_attr_t at = { .create_detached = true, .stack_size = 12288, .prio = PRIO_DEFAULT, .label = "cold-report" };
      dc_thd_create(&at, reporter, NULL); }
#endif
    { static const kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = PRIO_DEFAULT, .label = "cold-rate" };
      dc_thd_create(&at, rate_reporter, NULL); }
    printf("cold: .cold %#lx..%#lx (%lu KiB) paged from %s, %u x 64 KiB frames\n", (unsigned long)cold_lo,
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
    if (dc_lzp_stats.pages)   /* CLZ1 (boot L2 head included): decode cost and the sectors it saved */
        printf("cold: lzp %lu pages decoded (%lu plain), %lu us each; %lu sectors read for %lu plain\n",
               (unsigned long)dc_lzp_stats.pages, (unsigned long)dc_lzp_stats.raw,
               (unsigned long)(dc_lzp_stats.dec_us / dc_lzp_stats.pages), (unsigned long)dc_lzp_stats.sct,
               (unsigned long)dc_lzp_stats.plain_sct);
#ifdef DC_COLD_REPORT
    heap_census(1);
#endif
}
