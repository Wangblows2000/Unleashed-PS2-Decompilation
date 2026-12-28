/* dc_vmem: software-refilled SH-4 TLB + demand-paged regions. Contract and rules: dc_vmem.h. */
#include "platform/dc_crumb.h"
#include "../pvr/dc_stats.h"
#include "dc_vmem.h"
#include "dc_zram.h"
#include "dc_coldsum.h"   /* sum_run: pages kept in VRAM */
#include "../platform/dc_hwwatch.h"   /* dc_perf_vf */
#include "dc_pvrmem.h"   /* raw tier slots from the top of VRAM (DC_PVRMEM_TOP) */
#include <kos.h>
#include <arch/irq.h>
#include <arch/cache.h>
#include <arch/mmu.h>
#include <arch/timer.h>
#include <string.h>
#include "dc_fileorder.h"
#include <errno.h>
#include <malloc.h>
#include <unistd.h>

#define PTEH   (*(volatile uint32_t *)0xFF000000u)
#define PTEL   (*(volatile uint32_t *)0xFF000004u)
#define TEA    (*(volatile uint32_t *)0xFF00000Cu)
#define PTEA   (*(volatile uint32_t *)0xFF000034u)
#define VM_RESUME_TRAP 0xC9
#define NREG   32
#define NFAULT 8
#define NONE   0xFFFFu
#define PT_PART 0x8000u                 /* pt: the frame is mapped by 4 KiB parts (fr[].have), not by one 64 KiB entry; NONE has the bit too */
enum { K_DIRECT, K_PAGED, K_ANON };
enum { PST_NONE, PST_CLEAN, PST_DIRTIED, PST_TEX };   /* CLEAN: filled by a file read and not stored to since (UTLB D=0); DIRTIED: it was;
                                              * TEX: CLEAN and its bytes were consumed by a VRAM texture upload (dc_vm_note_consumed) */

typedef struct {
    uint32_t va, size, pa;
    uint8_t kind, pgsz, prot, cached, ashift;   /* ANON: page = 1 << ashift bytes (16, or 12 for 4 KiB regions) */
    dc_vm_fill_fn sync_fill, thread_fill;
    dc_vm_part_fn part;                 /* PAGED: copies one 4 KiB part (NULL: whole pages only) */
    void *arg;
    uint16_t *pt;                       /* PAGED: frame index per page, NONE = not resident */
    uint32_t *apt;                      /* ANON: physical address per page, 0 = not backed (shared by aliases) */
    uint8_t *pst;                       /* ANON 64 KiB: page state PST_*, shared by aliases (file-read tracking, section 17) */
    uint16_t *czh;                      /* ANON 64 KiB: compressed-store handle (dc_zram.h), 0 = none; shared by aliases */
    uint32_t *fsa, *fsb, *feo, *fhs;    /* ANON 64 KiB: file record of a CLEAN/TEX page (dc_vm_note_file: source words, offset of
                                         * the page in the file's content, content hash); fsa 0 = none. Not backed + record = DROPPED */
    uint32_t *apc;                      /* ANON 64 KiB attribution (anon: own / hot lines): PC of the last restore or re-read (DMA
                                         * path: caller | 1); atw: report window of the last miss; ars: restores + re-reads in the
                                         * current window; fsi: 4 KiB sub-block hash slot + 1 of a file record (0 = none) */
    uint16_t *atw, *ars, *aes;          /* aes: evictions counter (zs.stored) when the page was last evicted */
    uint16_t *alu;                      /* ANON 64 KiB: evictions counter when its last use was seen before that eviction (flr) */
    uint32_t *anx;                      /* ANON 64 KiB: own + 1 of the page restored next after this one (prefetch, anon_evict) */
    uint16_t *atm;                      /* ANON 64 KiB, PROF builds: 4 KiB parts touched by restored residencies this window */
    uint8_t *spi, *spx;                 /* ANON 64 KiB: sub-page state (0 full page, SPI_IDLE SP page with no part resident, else
                                         * its descriptor + 1); spx: evictions left before the page may be SP again */
    uint16_t *spl;                      /* ANON 64 KiB: parts the SP page's last residency touched (prefetch) */
    uint8_t *fsi;
    uint8_t *xwi;                       /* ANON 64 KiB: want set (dc_vm_peek lines) index + 1, 0 = none; shared by aliases */
    uint8_t *rti;                       /* ANON 64 KiB: raw tier slot + 1 holding the page (not resident), 0 = none; shared by
                                         * aliases */
    uint16_t *pev;                      /* ANON 64 KiB: the page's last PEV_N transitions (pev_add), printed at a FATAL */
} region_t;
typedef struct { int16_t region; uint8_t ref, busy; uint16_t page, have; uint32_t ld; } frame_t;   /* have: its valid 4 KiB parts; ld: tlb_gen of its last UTLB load */
typedef struct { irq_context_t ctx; uint32_t va; void (*fn)(irq_context_t *, uint32_t); int16_t region; volatile uint8_t used; } fault_t;   /* fn: dc_vm_defer */

static region_t reg[NREG];
static int nreg;
static frame_t *fr;
static uint8_t *pool;
static unsigned nfr, hand;
static fault_t faults[NFAULT] __attribute__((aligned(32)));
static uint32_t pager_fpscr;
static mutex_t pager_mtx = MUTEX_INITIALIZER;
static irq_cb_t prev_r, prev_w;
static region_t *last_hit;
/* Page history (ng67b: a pool item read back with its payload from before its object was written; the serial had no
 * history to name the transition). Per ANON 64 KiB page, its last PEV_N transitions, one halfword each: event (5 bits),
 * argument (3 bits), seconds mod 256; slot PEV_N - 1 of the page holds the next index. Always on: a few stores per
 * transition, 16 bytes per page. fatal_r prints them for the pages its registers point into. */
#define PEV_N 8u
enum { PE_ZFILL = 1, PE_STORE, PE_CLEAN, PE_PATCH, PE_REFUSED, PE_RESTORE, PE_SPPART, PE_SPPART8, PE_SPWB, PE_SPWB8, PE_SPFREE, PE_SPFREE8,
       PE_SPFLAT, PE_SPREL, PE_RAWST, PE_RAWRS, PE_DROP, PE_REREAD, PE_RELEASE, PE_BGCOMMIT, PE_RAWMIG, PE_ZRREL };
static const char pe_c[] = "?ZSCPNRppWWFFLEVvDdXBMx";   /* PE_* letters (fatal dump); p/W/F: part k = arg (+8 for the 2nd letter) */
static inline void pev_add(const region_t *r, uint32_t page, unsigned ev, unsigned x) {
    if (!r->pev) return;
    uint16_t *h = r->pev + page * PEV_N, i = h[PEV_N - 1] % (PEV_N - 1u);
    h[i] = (uint16_t)(ev << 11 | (x & 7u) << 8 | ((uint32_t)(timer_ms_gettime64() >> 10) & 0xFFu));
    h[PEV_N - 1] = (uint16_t)(i + 1u);
}
static uint8_t *apool;                  /* ANON pool (P1), frames of agrain bytes, handed out in touch order */
static uint32_t abytes, aused, agrain;
#define NSUB 128                        /* 64 KiB pool frames split into 4 KiB pages for 4 KiB ANON regions (8 MiB) */
static struct { uint32_t f; uint16_t used; } sub[NSUB];
static int nsub;
/* Carve zone: platform blocks taken from the top of the pool part that ANON has not reached (dc_vm_anon_carve; the
 * overlay loader's SH-4 images). The zone is [apool + abytes, apool + atop), a list of blocks in address order;
 * ANON frames come from the bump pointer below abytes, so the two never overlap and share the pool. */
#define NCARVE 16
static struct { uint32_t off, size; uint8_t used; } cv[NCARVE];   /* cv[0] lowest; offsets from apool */
static int ncv;
static uint32_t atop, carved;
/* released 64 KiB frames (dc_vm_anon_release: src/mem/dc_heaprel.c), reused before the bump pointer */
static uint32_t *afree, nafree;
/* Loose carve blocks: runs of adjacent released frames taken out of the free list when the zone above the bump pointer
 * has no room (after a mode switch the bump pointer sits at the title's high water while most frames are free, so a
 * 1 MiB overlay image found no contiguous top: "OVL: BIN/ENM_DAY.SH4: no memory" at 16 MiB). dc_vm_anon_uncarve
 * puts the frames back on the free list. */
#define NLOOSE 16
#define LOOSE_SCAN 1024                 /* free frames the loose scan sorts (in the scratch frame's compress half: IRQs off) */
static struct { uint32_t f, size; } lb[NLOOSE];   /* f = P1 address of the first frame; size 0 = unused */
static void anon_used_update(void) {
    dc_vm_stats.anon_frames_used = (aused >> 16) - nafree;
    if (dc_vm_stats.anon_frames_used > dc_vm_stats.anon_frames_hw) dc_vm_stats.anon_frames_hw = dc_vm_stats.anon_frames_used;
}
/* ---- file-backed pages (docs/MEMORY_FIT.md 17.3, 19.2 item 3, 19.4): a CLEAN page with a file record is evicted by
 * dropping its frame (no compression: the disc is its backing store) and re-read on its next touch, in thread context.
 * A page stored to after the read keeps its record (and the 4 KiB sub-block hashes of the file content): when the codec
 * refuses it, it is DELTA-DROPPED, its changed sub-blocks (at most DELTA_MAX) kept raw in the compressed store (czh) and
 * put back after the re-read. */
static dc_vm_refill_fn refill_fn;
static mutex_t refill_mtx = MUTEX_INITIALIZER;
/* reading on after a file page (ra_pass, at file_refill): */
static semaphore_t ra_sem;                    /* a re-read left its frames */
static mutex_t ra_mtx;                        /* which page is being read ahead (ra.on, sa, eo) */
static condvar_t ra_cv;                       /* .. none, or another one */
static kthread_t *ra_thd;
static struct { region_t *r; uint32_t pg, t1, t2; volatile uint32_t on, sa, eo; uint32_t n, stop, wait; } ra;   /* t1: the frames are left (IRQs off) */
volatile uint32_t dc_vm_ahead_asked;          /* the game waits for the page being read ahead */
volatile uint32_t dc_vm_ahead_stop;           /* memory is short or the game reads elsewhere: the run ends, its frames go back */
static int ra_give(void);
static struct { uint32_t drops, rereads, rr_fail, rr_bad, forgot, prefill, hashmiss, ddrops, drr, dbig, rr_wait, rr_retry, vrr, own, warm, keep; uint64_t rr_ns, rr_max; } fs;
#define DELTA_MAX 8u                    /* changed 4 KiB sub-blocks of a delta drop (32 KiB: the compress scratch) */
#define FCOLD_MS 10000u                 /* a re-read page (FR_RR) the codec refuses is dropped again only after this long unseen:
                                         * a re-read is a disc read + inflate (~100 ms), a frame for the working set saves
                                         * about 10 ms/s of zram (docs/MEMORY_FIT.md 19.4), break-even about 10 s */
/* Hot entries: the files (record word fsa = the AFS entry's first sector) of the last FHOT_N re-reads. A page of a hot
 * entry is evicted as a re-read page (FR_RR: compressed, or kept FCOLD_MS when the codec refuses it), not dropped: g62 DR
 * play re-read 32 pages of 4 entries in 30 s (3051 x13, 737 x12, 3043 x4, 3053 x2; 1474 ms disc + 503 ms inflate), each
 * page dropped once at its first eviction although a sibling page had been re-read already. */
#define FHOT_N 16u
static uint32_t fhot[FHOT_N], fhotn;
static uint32_t fhotb;                  /* a bit per entry's address (fhot_bit; bits of overwritten entries stay): the clock asks for every page it passes */
static inline uint32_t fhot_bit(uint32_t sa) { return 1u << ((sa ^ sa >> 5 ^ sa >> 10) & 31u); }
static struct { uint32_t add, kept; } fh;
static inline int fhot_has(uint32_t sa) {
    if (!(fhotb & fhot_bit(sa))) return 0;
    for (unsigned k = 0; k < FHOT_N; k++) if (fhot[k] == sa) return sa != 0;
    return 0;
}
/* last file-page events (printed with a fatal fault): va page | kind (1 drop, 2 re-read, 3 forget dropped, 4 forget resident) */
static uint32_t fev[64], fevn;
#define FEV(r, pg, k) (fev[fevn++ & 63] = ((r)->va + ((uint32_t)(pg) << 16)) | (k))
static inline int fdropped(const region_t *r, uint32_t pg) { return r->fsa && r->fsa[pg] && !r->apt[pg]; }
static void fsub_free(region_t *r, uint32_t pg);
static void dz_free(region_t *r, uint32_t pg);
static int fdelta(const region_t *r, uint32_t pg);
extern int dc_cold_file_held(uint32_t sa, uint32_t eo, int in) __attribute__((weak));   /* a slot holds the page (in: a frame does) */
/* in: 1 = the VRAM copy of the page's file bytes is a spare one (a frame holds them, or nobody needs them), 0 = it is the only
 * one (the page was stored to: a later delta needs it), 2 = that, and the page was in use when it went, -1 = only asked. At most FK_N compares, IRQs off (iwrite calls it) */
static inline int base_held(const region_t *r, uint32_t pg, int in) { return dc_cold_file_held && dc_cold_file_held(r->fsa[pg], r->feo[pg], in); }
/* a page dropped with a delta while VRAM does not hold the file's bytes: a slot has the page as it was then, under the name offset + 1 */
static inline int own_held(const region_t *r, uint32_t pg, int in) { return dc_cold_file_held && dc_cold_file_held(r->fsa[pg], r->feo[pg] + 1u, in); }
static inline int raw_delta(const region_t *r, uint32_t pg);
/* the return of a dropped page needs no disc */
static inline int back_held(const region_t *r, uint32_t pg) { return base_held(r, pg, -1) || (raw_delta(r, pg) && own_held(r, pg, -1)); }
static inline void fforget(region_t *r, uint32_t pg) {   /* the page is no longer the file's bytes (+ a delta) */
    if (r->fsa && r->fsa[pg]) {
        FEV(r, pg, r->apt[pg] ? 4 : 3);
        if (fdelta(r, pg)) dz_free(r, pg);               /* DELTA-DROPPED: its content goes away with the record */
        base_held(r, pg, 1); own_held(r, pg, 1);         /* nobody needs the file's bytes: its L2 slot goes before any code page */
        r->fsa[pg] = 0; fs.forgot++; fsub_free(r, pg);
    }
}
static int file_refill(region_t *r, uint32_t pg, uint32_t pc);
/* Translated-call globals of the interrupted game code (dc_ps2k_thread.c, dc_xargs.c): a fill that blocks may let
 * another EE thread run game code (a mutex wait, or a preemption applied at a native wait / mutex release), which
 * rewrites them; the faulting code reads its stack arguments through dc_mips_argsp after the resume. Saved and
 * restored around every blocking fill, like dc_ps2k_async_run. */
extern volatile uint32_t dc_mips_argsp __attribute__((weak));
extern volatile uint32_t dc_wide_hi[4] __attribute__((weak));
extern uint32_t dc_ee_sa __attribute__((weak));
typedef struct { uint32_t argsp, hi[4], sa; int e, skip; } tcg_t;
/* Only threads that run translated game code save and restore: a restore on any other thread after a blocking fill
 * would write values captured from the EE holder at an arbitrary pc back over the holder's live state (b54 review:
 * dc_cold rate_reporter touching .cold core pages). Game code runs on the EE token holder (dc_ps2k_thread.c; a holder
 * that gives the token up for platform I/O or a wait keeps its own copy, sv_argsp) and on the interrupt dispatcher
 * (dc_ps2k_intc.c: dc_vm_tcg_self; it saves the holder's values around its handlers). Skipped: the adxf / disc / AICA
 * workers (dc_vm_phys DMA path, VA touches of PS2 memory), pad / memory-card RPC threads, anonrate, anonevict, the cold
 * rate reporter. No holder (before the EE threads exist, or all of them wait): every thread saves, as before. */
extern kthread_t *volatile dc_ee_run_k __attribute__((weak));
static kthread_t *tcgin;
void dc_vm_tcg_self(void) { tcgin = thd_current; }
static inline int tcg_skip(void) {
    if (!&dc_ee_run_k || !dc_ee_run_k) return 0;
    return thd_current != dc_ee_run_k && thd_current != tcgin;
}
static inline void tcg_save(tcg_t *t) {
    t->skip = tcg_skip();
    if (t->skip) return;
    t->argsp = &dc_mips_argsp ? dc_mips_argsp : 0;
    for (int k = 0; k < 4; k++) t->hi[k] = dc_wide_hi ? dc_wide_hi[k] : 0;
    t->sa = &dc_ee_sa ? dc_ee_sa : 0;
    t->e = errno;
}
static inline void tcg_restore(const tcg_t *t) {
    if (t->skip) return;
    if (&dc_mips_argsp) dc_mips_argsp = t->argsp;
    if (dc_wide_hi) for (int k = 0; k < 4; k++) dc_wide_hi[k] = t->hi[k];
    if (&dc_ee_sa) dc_ee_sa = t->sa;
    errno = t->e;
}
static int can_block(uint32_t sr);
extern uint32_t dc_vm_clean_notes, dc_vm_dirtied;
/* Content hash of a 64 KiB frame (P1): a drop is allowed only while the page still hashes to what the read wrote. The
 * D=0 write detection alone is not enough: flycast's dynarec caches a 4 KiB translation on the first access and later
 * stores through that cache skip the D check (rec_x64 genMmuLookup / mmuAddressLUT), so a page read before it is
 * written is stored to without an initial-page-write exception (census "dirtied 0" in every run). About 0.3 ms per page. */
#define NSUBB 16u                       /* 4 KiB sub-blocks of a 64 KiB page (file records: which parts a store changed) */
#ifdef __sh__
#define HPREF(p) __asm__ volatile("pref @%0" :: "r"(p))
#else
#define HPREF(p) ((void)(p))
#endif
static void part_ab(uint32_t p1, uint32_t *ab) {        /* the running sums (a, b) of one 4 KiB part, which the hashes are made of */
    const uint32_t *w = (const uint32_t *)(uintptr_t)p1, *const l = w + 1016;
    uint32_t a = 0, b = 0;
    for (;;) {                                           /* the next line comes in while this one is summed; never one past the part: a line of
                                                          * the next frame in the cache would hide what a DMA writes there */
        a += w[0]; b += a;
        if (w != l) HPREF(w + 8);
        a += w[1]; b += a; a += w[2]; b += a; a += w[3]; b += a;
        a += w[4]; b += a; a += w[5]; b += a; a += w[6]; b += a; a += w[7]; b += a;
        if (w == l) break;
        w += 8;
    }
    ab[0] = a; ab[1] = b;
}
static void fhash_ab(uint32_t p1, uint32_t *ab) { for (unsigned s = 0; s < NSUBB; s++) part_ab(p1 + (s << 12), ab + 2 * s); }
static uint32_t ab_hash(const uint32_t *ab, uint32_t *sub) {   /* page hash; sub != NULL: also the hash of each sub-block */
    uint32_t A = 0, B = 0;
    for (unsigned s = 0; s < NSUBB; s++) {               /* one running (a, b) over the page = per-block sums combined */
        uint32_t a = ab[2 * s], b = ab[2 * s + 1];
        if (sub) sub[s] = a ^ (b * 0x9E3779B1u);
        B += b + A * 1024u; A += a;
    }
    return A ^ (B * 0x9E3779B1u);
}
static uint32_t fhash_sub(uint32_t p1, uint32_t *sub) { uint32_t ab[2 * NSUBB]; fhash_ab(p1, ab); return ab_hash(ab, sub); }
static inline uint32_t fhash(uint32_t p1) { return fhash_sub(p1, NULL); }
/* 4 KiB sub-block hashes of file records (dc_vm_note_file), for the delta statistics at a hash miss: slot fsi - 1 */
#define NSBH 128
static uint32_t sbh[NSBH][NSUBB], sbo[NSBH], sbfull;   /* sbo: owner (region << 16 | page) + 1, 0 = free */
static uint32_t sdm[NSBH], sdh[NSBH];                  /* DELTA-DROPPED page: changed sub-block mask (0 = none), page hash with the delta */
/* Arithmetic delta (AD, docs/MEMORY_FIT.md 19.6): a file page stored to in more than DELTA_MAX sub-blocks whose bytes the
 * codec refuses (relocated stage files: fixups all over random-looking data) keeps its record and is queued (adq 1). The
 * anon thread (ad_pass), once the page is FCOLD_MS unseen, re-reads the file's bytes and stores the page minus them word by
 * word (mostly zero words), compressed (adh), with the page hash then (adv). A drop with that hash keeps only the delta
 * (sdm = SDM_AD); file_refill re-reads the file and adds it back, and the delta stays with the page (adh, like a retained
 * copy) for its next drop. adq 2: the delta did not compress, an ordinary dirty page from then on. */
#define SDM_AD (1u << 16)
static inline int raw_delta(const region_t *r, uint32_t pg) { return r->czh && r->czh[pg] && r->fsi && r->fsi[pg] && !(sdm[r->fsi[pg] - 1u] & SDM_AD); }   /* dropped with its changed sub-blocks */
static uint16_t adh[NSBH];
static uint32_t adv[NSBH];
static uint8_t adq[NSBH];
static uint8_t adt[NSBH];               /* ad_ahead: tries that brought no AD (other bytes on the disc, no handle); 2 = given up */
static uint8_t adu[NSBH];               /* the page left as its AD alone and the play asked for it again: it stays for the rest of this play */
static struct { uint32_t q, made, refused, nofit, raced, drops, cur, bytes, ms, starved, cut, back; } ad;
static int fdelta(const region_t *r, uint32_t pg) {     /* DELTA-DROPPED: record, not backed, delta stored (czh) */
    return r->fsa && r->fsa[pg] && !r->apt[pg] && r->fsi && r->fsi[pg] && sdm[r->fsi[pg] - 1] && r->czh && r->czh[pg];
}
static uint32_t dhist[NSUBB + 1], dlogn;               /* hash misses by number of changed sub-blocks */
static struct { uint32_t va, pc, m; } dlog[16];        /* last hash misses: page, last restore PC, changed sub-block mask */
static void ad_free(unsigned slot);
static void fsub_free(region_t *r, uint32_t pg) { if (r->fsi && r->fsi[pg]) { ad_free(r->fsi[pg] - 1u); sbo[r->fsi[pg] - 1] = 0; r->fsi[pg] = 0; } }
static uint32_t *fsub_get(region_t *r, uint32_t pg) {
    if (!r->fsi) return NULL;
    if (r->fsi[pg]) return sbh[r->fsi[pg] - 1];
    for (unsigned k = 0; k < NSBH; k++) if (!sbo[k]) { adt[k] = adu[k] = 0; sbo[k] = ((uint32_t)(r - reg) << 16 | pg) + 1; sdm[k] = 0; r->fsi[pg] = (uint8_t)(k + 1); return sbh[k]; }
    sbfull++;
    return NULL;
}
/* attribution (always on): report window index, PC of the access being serviced, last re-reads */
static uint16_t awin = 1;
static uint32_t rdh[8];                 /* restores + re-reads by evictions since the page's own eviction: <16 <32 <64 <128 <256 <1024 more, first */
static inline void rd_note(const region_t *r, uint32_t pg, uint32_t stored) {
    if (!r->aes) return;
    uint16_t a = r->aes[pg], d = (uint16_t)(stored - a);
    rdh[!a ? 7 : d < 16 ? 0 : d < 32 ? 1 : d < 64 ? 2 : d < 128 ? 3 : d < 256 ? 4 : d < 1024 ? 5 : 6]++;
}
static inline void rd_stamp(const region_t *r, uint32_t pg, uint32_t stored) { if (r->aes) r->aes[pg] = (uint16_t)(stored | 1u); }
static uint32_t *flr;                   /* per frame: zs.stored when its page's use was last seen (protected set, 19.19) */
static inline void lu_stamp(const region_t *r, uint32_t pg, unsigned i) { if (r->alu && flr) r->alu[pg] = (uint16_t)flr[i]; }
static uint32_t cur_pc;
static struct { uint32_t va, pc; int tid; } rre[16];
static uint32_t rren;

static void *anon_rate(void *a);
/* ---- compressed store state (dc_zram.h): per pool frame owner / reference bit / DMA pin stamp ---- */
#define NOWN 0xFFFFFFFFu
#define PIN_MS 3000u                    /* a page handed to dc_vm_phys (DMA / P1 copy) is not evicted for this long */
static uint32_t *fown;                  /* (region index << 16) | page, NOWN = not an evictable 64 KiB ANON page */
static uint8_t *fref;                   /* FR_REF: UTLB entry loaded since the last sweep; FR_NZ: refused by the codec and not
                                         * stored to since (mapped D=0: the first store clears it), so never re-compressed */
#define FR_REF 1u
#define FR_NZ  2u
#define FR_AGE 0x0Cu                    /* file-backed CLEAN pages: unreferenced passes seen (a re-read costs a disc read and an
                                         * inflate, about 50x a zram restore, so they get FAGE_DROP passes, other pages one) */
#define FR_AGE1 0x04u
#define FR_RR  0x10u                    /* file-backed page re-read since its frame was taken: it proved hot, so its next eviction
                                         * compresses it (store ~4 ms + restore ~1.5 ms) instead of dropping it again (a re-read
                                         * is a disc read + inflate, 200-400 ms in the Dragon Road load); the drop stays for
                                         * pages the codec refuses */
#define FAGE_DROP 0x08u
#define FR_CNT  0x60u                   /* compressible pages: GCLOCK use count (0-3). A sweep that finds FR_REF adds one; a sweep
                                         * that finds none takes one, and the page is a victim only at 0. Pages touched in most
                                         * sweeps (TEMP_SMALL pool, player data: restored 2-5 times per 2 s window with the 1-bit
                                         * clock) then outlive the short gaps between touches; once-per-update pages go first */
#define FR_CNT1 0x20u
#define FR_PF  0x80u                    /* restored ahead by anon_evict (prefetch) and not touched since */
static uint32_t *fpin;                    /* ms of the last dc_vm_phys | 1; PIN_HELD: until dc_vm_hold gives it back */
#define PIN_HELD 2u
static inline int fpinned(unsigned i, uint32_t now) { const uint32_t p = fpin[i]; return p && (p == PIN_HELD || (uint32_t)(now - p) < PIN_MS); }
/* Retained copies: zr_restore keeps the page's compressed copy (czh stays set while the page is resident) and the
 * frame's content hash in fkh. The next eviction re-hashes the frame (fhash, about 0.3 ms): unchanged = the copy is
 * still the page, the frame is freed without compressing (a store costs 3-4 ms). Changed = the copy is freed and the page
 * compressed as usual. Capped at KEEP_MAX bytes. Dragon Road load: 60% of re-evictions are clean, zram ms per
 * store + restore 3.0 -> 2.4. */
#define KEEP_MAX (512u << 10)
static uint32_t *fkh;
/* Kept copies age (i18). g84 DR steady play: 20 stores / 18 restores per 2 s, every one within 16 stores of the page's
 * previous eviction (VU1 / VIF packet and model pages, the same 3-5 pages 8-10 times per 2 s), 16 of the 20 a full 3.5-4 ms
 * compress: the budget was full (37 copies, 509-511 KiB, clean +0 / changed +0-4 per window) with copies of pages that
 * had stayed resident since their restore. fkt: zs.stored when the frame's copy was kept; a restore that finds the budget
 * full drops copies kept KEEP_AGE or more stores ago (oldest first) until its own fits. Same budget, used by the pages
 * that come back. */
static uint16_t *fkt;
#define KEEP_AGE (zn > 64u ? zn : 64u)
static uint32_t *fks;                   /* per frame: 16 sub-block hashes of the retained copy (NSUBB); kchg: changed re-evictions
                                         * by changed 4 KiB sub-blocks ("anon: kchg"), for a per-sub-block store */
static uint32_t kchg[17];
/* Page patches: a retained copy whose page changed in at most PT_MAX 4 KiB sub-blocks (per the sub-block hashes) is not
 * recompressed: only the changed sub-blocks are, into a patch handle kept with the copy (pth / ptm, indexed by the copy's
 * handle; the mask covers every sub-block that differs from the copy). A restore decodes the copy, then the patch over it.
 * Changed re-evictions are 26/s x 3.85 ms of compress on Dragon Road; a 4 KiB sub-block costs ~1/16 of that. The copy
 * keeps the stale bytes of the patched sub-blocks (<= PT_MAX/16 of its size) until the page is stored anew. */
#define PT_MAX 4u
#define PT_CAP (16u << 10)              /* patch bytes (compress output in zscratch) */
#define ZT_AB (8u * NSUBB)              /* trailer of a stored page: the hash sums (fhash_ab) of the page as stored, so a restore
                                         * sets the retained copy's hashes without hashing the frame (0.3 ms on the fault path);
                                         * a patch carries the sums of its sub-blocks */
static uint16_t pth[DC_ZR_NENT], ptm[DC_ZR_NENT];
/* Prefetch: restores repeat in the same order every update (the pool is smaller than the working set), so each page
 * remembers the page restored after it (anx). A demand restore or the first touch of a prefetched page is an event: its
 * successors are walked (PF_DEPTH) and restored ahead by anon_evict while the EE idles, so the fault becomes a TLB load.
 * A prefetched page starts unreferenced with use count 2 (FR_PF): untouched for two clock passes, it is evicted again
 * (its retained copy makes that free). At most PF_MAX untouched prefetched pages at a time. */
#define PF_DEPTH 6u
#define PF_MAX 4u
#define PF_TTL64 6u                     /* units of use64(): after ~0.4 s, and in play not within one update (USE_UPD), an untouched prefetch is
                                         * stale (anon_evict may take it back) */
static uint32_t pf_last = 0xFFFFFFFFu, pf_cur = 0xFFFFFFFFu;   /* own of the last event; chain position to prefetch from */
static unsigned pf_left;
static struct { uint32_t pf, hit, waste; uint64_t ns; } pfs;
/* Touch census (PROF builds: dc_prof.c linked): a demand-restored page is mapped with 4 KiB UTLB entries for TRK64
 * (~200 ms, 6 game frames), so each first touch of a 4 KiB part is a miss that sets its bit (ftrk). The first miss after
 * that (or the eviction) ends it: the parts are counted (ftrh) and kept per page for the window (atm), and the page is
 * mapped 64 KiB again. "anon: pg w<N> <va>:<restores>:<mask>" lines (tests/mem/heapws.py). Few parts per restored page
 * = a 4 KiB residency would cut the working set. */
extern void dc_prof_dump(const char *tag, int reset) __attribute__((weak));
static uint32_t *ftrk;                  /* per frame: (own + 1) << 16 | touched-part mask, 0 = not tracked */
static uint16_t *ftrt;                  /* per frame: now64() at the restore */
static uint32_t ftrh[17], ftrn;
#define TRK64 3u
/* A look at the pages in use (lk_step below): which 4 KiB parts of a few resident pages the game touches in LK_UPD updates (2: twice the ms until the circle ends, sparse_host.sh), with the census above. */
#define LK_N     8u                     /* pages at a time: about 50 parts, each a UTLB miss through C */
#define LK_UPD   1u
#define LK_PARTS 4u                     /* a page touched in no more parts than this is held by parts (SP) */
#define LK_HEAT  8u                     /* settles at 16 x the pages that come back per update: at or over it (one in two updates) the pool is too small */
static struct { uint32_t rs, heat, hand, n, u, looks, sparse, dense, taken, refused; uint8_t on; uint16_t f[LK_N]; } lk;
static uint32_t *lkm;                   /* per frame: owner + 1 of a page found sparse, 0 = none */
static void trk_end(unsigned fi, region_t *r, uint32_t page) {
    ftrh[__builtin_popcount(ftrk[fi] & 0xFFFFu)]++; ftrn++;
    if (r->atm) r->atm[page] |= (uint16_t)ftrk[fi];
    ftrk[fi] = 0;
}
static struct { uint32_t ev, cheap, sync, raced, nz, compact, zfill, yield, held; uint64_t ns; } bg;   /* anon_evict census (+ zero-fill backings) */
static kthread_t *bg_thd;                /* anon_evict: its CPU time (KOS, ms) -- bg.ns is wall time, preemption included */
static void pf_event(region_t *r, uint32_t page) {     /* IRQs off */
    uint32_t own = ((uint32_t)(r - reg) << 16) | page;
    if (pf_last != 0xFFFFFFFFu && pf_last != own && reg[pf_last >> 16].anx) reg[pf_last >> 16].anx[pf_last & 0xFFFFu] = own + 1u;
    pf_last = own;
    if (r->anx) { pf_cur = own; pf_left = PF_DEPTH; }
}
static uint8_t *zscratch;               /* frame taken from the pool at setup: 32 KiB compress output / restore gather, then the
                                         * block store's metadata (dc_zr_init) */
static unsigned zn, zhand;              /* frames tracked, clock hand */
static struct { uint32_t stored, zero, restored, refused, full, squeeze, squeezed, bytes, pcur, zcur, hw_pcur, restore_win, store_win, nzskip, nzwrite, nzref, kcur, kbytes, khit, kmiss, dcur, dbytes, ptst, ptcur, ptfail, dead;
                uint64_t cns, rns, dns, win_ns, win_cpu, max_rest, max_recl; uint32_t kfree_low; } zs;
static inline unsigned fidx(uint32_t f) { return ((f & 0x1FFFFFFFu) - ((uint32_t)(uintptr_t)apool & 0x1FFFFFFFu)) >> 16; }
/* anon_evict's in-flight frame (compressed with IRQs on) and its sticky touched flag: set by every way the frame's bytes
 * can change after the pick (a UTLB load, a DMA / P1 pin, a store, drop or re-read of the frame), read at the commit.
 * FR_REF alone is not enough: a fault-path sweep may clear it during the compress, and the hash misses a write + revert. */
static unsigned bg_v = ~0u;
static volatile uint8_t bg_touched;
static inline void bg_mark(unsigned i) { if (i == bg_v) bg_touched = 1; }
/* milliseconds since boot, low 32 bits. Equal to (uint32_t)(timer_ns_gettime64() / 1000000) (s * 1e9 is a multiple of
 * 1e6), without its 64-bit software division (libgcc __udivdi3, ~0.5 k instructions): dc_vm_phys stamps every ANON page
 * of every DMA lookup with it, the evictor and the clock compare against it per pinned frame (tests/mem/nowms_host.c) */
#include "dc_nowms.h"
static uint32_t now_ms(void) { struct timespec t = timer_gettimespec(); return dc_nowms((uint64_t)t.tv_sec, (uint32_t)t.tv_nsec); }
static uint32_t zr_reclaim(void);
static int zr_store(unsigned i, int conv);
static uint32_t now_ms(void);
static void zr_drop(uint16_t h) {                        /* free a compressed copy (blocks + its patch, or the zero marker) */
    if (h == DC_ZR_ZERO) { zs.zcur--; return; }
    zs.bytes -= dc_zr_len(h); zs.pcur--;
    dc_zr_free(h);
    if (pth[h]) { zs.bytes -= dc_zr_len(pth[h]); zs.ptcur--; dc_zr_free(pth[h]); pth[h] = 0; ptm[h] = 0; }
    for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
}
static inline uint32_t zr_len(uint16_t h) { return dc_zr_len(h) + (h < DC_ZR_NENT && pth[h] ? dc_zr_len(pth[h]) : 0); }
/* patch blob: the m stream lengths (u16, padded to 4 bytes), then the m streams (multiples of 4 bytes) in sub-block order */
/* + per sub-block PT_TR bytes: its hash sums (a, b) and pt_chk over its stream, length and sums (one part of an SP page is
 * read from VRAM alone, sp_decode: this tells a wrong length, stream or sum before the decoder, which trusts its input, runs) */
#define PT_TR 12u
static uint32_t pt_chk(const void *s, uint32_t n, const uint32_t *ab) {
    uint32_t a = ab[0] + n, b = ab[1];
    sum_run(&a, &b, s, n);
    return sum_fin(a, b);
}
/* sum: the parts' sums are taken here, each just before its part is compressed (one read of the page from RAM, not two); 0 returned: ab is not whole */
static uint32_t pt_make_to(uint32_t f, uint32_t mask, uint32_t *ab, uint8_t *dst, uint32_t cap0, int sum) {   /* -> dst; 0 = no fit */
    unsigned m = (unsigned)__builtin_popcount(mask);
    uint32_t o = (2u * m + 3u) & ~3u, cap = cap0 - PT_TR * m;
    uint16_t *len = (uint16_t *)dst;
    for (unsigned k = 0, j = 0; k < NSUBB; k++) if (mask >> k & 1u) {
        if (sum) part_ab(f + (k << 12), ab + 2 * k);
        uint32_t n = o < cap ? dc_lz_compress_n((const uint8_t *)(uintptr_t)(f + (k << 12)), 4096u, dst + o, cap - o) : 0;
        if (!n) return 0;
        len[j++] = (uint16_t)n; o += n;
    }
    uint32_t *t = (uint32_t *)(dst + o), q = (2u * m + 3u) & ~3u;
    for (unsigned k = 0, j = 0; k < NSUBB; k++) if (mask >> k & 1u) {
        t[0] = ab[2 * k]; t[1] = ab[2 * k + 1]; t[2] = pt_chk(dst + q, len[j], t);
        t += 3; q += len[j++];
    }
    return o + PT_TR * m;
}
static uint32_t pt_make(uint32_t f, uint32_t mask, uint32_t *ab) { return pt_make_to(f, mask, ab, zscratch, PT_CAP, 0); }   /* sub-blocks `mask` of frame f -> zscratch */
static int pt_apply(uint16_t ph, uint32_t mask, uint32_t f, uint32_t *ab) {   /* decode patch ph over the sub-blocks `mask` of f; 1 = damaged */
    int bad;
    const uint8_t *p = dc_zr_data(ph, zscratch, &bad);
    const uint16_t *len = (const uint16_t *)p;
    const uint32_t m = (uint32_t)__builtin_popcount(mask), end = dc_zr_len(ph) - PT_TR * m;
    uint32_t o = (2u * m + 3u) & ~3u;
    for (unsigned k = 0, j = 0; k < NSUBB; k++) if (mask >> k & 1u) {
        uint8_t *d = (uint8_t *)(uintptr_t)(f + (k << 12));
        if (!bad) dc_lz_decompress_n(p + o, len[j], d, 4096u);
        else dc_lz_decompress_bad(p + o, o < end && !(o & 3u) ? (len[j] < end - o ? len[j] : end - o) : 0, d, 4096u);
        o += len[j++];
    }
    const uint32_t *t = (const uint32_t *)(p + end);
    for (unsigned k = 0; k < NSUBB; k++) if (mask >> k & 1u) { ab[2 * k] = t[0]; ab[2 * k + 1] = t[1]; t += 3; }
    return bad;
}
static void zr_unkeep(region_t *r, uint32_t page) {     /* resident page: free its retained compressed copy */
    uint16_t h = r->czh ? r->czh[page] : 0;
    if (!h || !r->apt[page]) return;
    zs.kcur--; zs.kbytes -= zr_len(h);
    zr_drop(h);
    r->czh[page] = 0;
}
static uint32_t kage;                   /* census: copies dropped for age (kept_trim) */
static int32_t rd16 = 1024 * 16;        /* reuse distance of the restores (stores since the page's eviction, capped at 1023),
                                         * EMA 1/8, x16: in a cyclic working set over the pool, the cycle's excess (kept_frame) */
static unsigned kept_oldest(uint32_t *blocks) {          /* the frame whose copy was kept longest ago, if KEEP_AGE+ stores
                                                         * ago (~0u: none); *blocks += the store blocks of every aged copy */
    unsigned best = ~0u; uint16_t ba = 0;
    for (unsigned i = 0; fkt && i < zn; i++) {
        uint32_t own = fown[i];
        if (own == NOWN) continue;
        const region_t *q = &reg[own >> 16];
        uint16_t h = q->kind == K_ANON && q->ashift == 16 && q->czh && q->apt[own & 0xFFFFu] ? q->czh[own & 0xFFFFu] : 0;
        if (!h || h == DC_ZR_ZERO) continue;
        uint16_t a = (uint16_t)(zs.stored - fkt[i]);
        if (a < KEEP_AGE) continue;
        if (blocks) *blocks += (dc_zr_len(h) + DC_ZR_BLOCK - 1u) / DC_ZR_BLOCK + (pth[h] ? (dc_zr_len(pth[h]) + DC_ZR_BLOCK - 1u) / DC_ZR_BLOCK : 0u);
        if (a >= ba) { ba = a; best = i; }
    }
    return best;
}
static void kept_trim(uint32_t need) {                  /* aged copies out, oldest first, until need more bytes fit (IRQs off) */
    while (fkt && zs.kbytes + need > KEEP_MAX) {
        unsigned best = kept_oldest(NULL);
        if (best == ~0u) return;
        zr_unkeep(&reg[fown[best] >> 16], fown[best] & 0xFFFFu);
        kage++;
    }
}
static void dz_free(region_t *r, uint32_t pg) {         /* free the delta of a DELTA-DROPPED page (IRQs off) */
    uint16_t h = r->czh[pg];
    zs.dcur--; zs.dbytes -= zr_len(h);
    dc_zr_free(h);
    for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
    r->czh[pg] = 0; sdm[r->fsi[pg] - 1] = 0;
}
static void ad_free(unsigned slot) {                    /* the AD of a resident page goes (stale, or the record goes); IRQs off */
    if (adh[slot]) {
        ad.cur--; ad.bytes -= zr_len(adh[slot]);
        dc_zr_free(adh[slot]);
        for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
        adh[slot] = 0;
    }
    adq[slot] = 0;
}
static inline int adpend(unsigned i) {                  /* frame i: a page queued for its AD, not made yet (a drop attempt is waste) */
    uint32_t own = fown[i], pg = own & 0xFFFFu;
    const region_t *r = &reg[own >> 16];
    if (own == NOWN || !r->fsi || !r->fsi[pg]) return 0;
    unsigned slot = r->fsi[pg] - 1u;
    return adq[slot] == 1 && !adh[slot];
}
static inline int ad_has(unsigned i) {                  /* frame i: a page with its AD made */
    const uint32_t own = fown[i];
    const region_t *r = &reg[own >> 16];
    return own != NOWN && r->fsi && r->fsi[own & 0xFFFFu] && adh[r->fsi[own & 0xFFFFu] - 1u];
}
extern int dc_cold_playing(void) __attribute__((weak));
static uint16_t *fseen;                 /* per frame: when the clock last found its page referenced (use64(); file pages) */
/* Protected frames (docs/MEMORY_FIT.md 19.19). DR b55: half the restores were of pages evicted fewer than 16 stores
 * before, the hot pages restored 7 times per 2 s by the same code: a cyclic working set a little over the pool, the case
 * where a clock evicts exactly the page needed next and every touch of the cycle misses. As LIRS: a page that comes back
 * soon after its eviction (reuse distance under 2 pool turnovers) is protected while the protected set has room (all
 * evictable frames but zn / 16, at least BG_RESERVE + 2), else only if its reuse distance is shorter than the age of the protected page used
 * longest ago (which loses its protection). The clock never takes a protected frame (only notes its uses: flr, in stores)
 * before its fourth sweep of a call, and unprotects one unused for PROT_COLD stores; restored pages that are not protected
 * start with no use count, so the cycle's excess passes through the unprotected frames and the protected part stays:
 * per cycle about (cycle - pool) misses instead of the whole cycle. pown: the owner the protection was given to. */
static uint8_t *fprot;
static uint16_t *fjd;                   /* page + 1 of the file page the codec has judged in this frame (bg_judge) */
static uint8_t *fnzw;                   /* refused frame: 1 = no word repeats, else 2 + projected KiB over the cap (census) */
static uint32_t *pown;
static struct { uint32_t adm, swap, rej, cold, np, ret; } prs;
#define PROT_COLD (4u * zn)
/* Raw tier (docs/MEMORY_FIT.md 19.20). g55 DR: 28-40 pool frames held pages the codec refuses (FR_NZ), 22-25 of them
 * untouched in a 2 s window: 17% of the pool doing nothing, never evictable. They go to 64 KiB slots of VRAM as they are:
 * the clock takes an unreferenced refused page (no file record: those are dropped) like any victim, copies it to a free
 * slot (64-bit bus, src/mem/dc_zvram.c) and frees the frame; a touch copies it back (no codec) and frees the slot. No copy
 * is kept while the page is resident: "unchanged since" would rest on the UTLB D bit, which flycast's dynarec skips
 * (fhash comment), and a hash at both ends costs as much as the copy. Slots come from the texture backend thread
 * (dc_vm_vraw_grow, once per flip, ahead of the .cold L2 victim slots), sized by demand: refused pages the clock found
 * unused. Texture pressure takes them back (dc_vm_vraw_release): empty slots, then pages moved back into frames. */
#define RT_MAX   64u
#define RT_BLK   (DC_VM_FRAME + 64u)    /* VRAM taken per slot, with the pvr_mem chunk overhead */
#define RT_STEP  4u                     /* slots added per dc_vm_vraw_grow call at most */
#define RT_SPARE 2u                     /* empty slots kept without demand (more go back to VRAM, one per call) */
static uint32_t rta[RT_MAX];            /* slot -> VRAM address (32-byte aligned), 0 = no slot */
static uint32_t rto[RT_MAX];            /* slot -> owner (region << 16 | page) of the page it holds, NOWN = empty */
static uint8_t rtw[RT_MAX];             /* fnzw of the page (census) */
static unsigned nrt, rt_hold;           /* slots; rt_hold: dc_vm_vraw_release running (no new copies) */
static struct { uint32_t st, rs, pf, mig, migfail, grown, freed, held, hw, gfail, taken, back; uint64_t sns, rns; } rts;
/* Grow backoff (g84: free VRAM above the keep threshold but no 64 KiB contiguous block, so every flip's grow failed and
 * KOS printed "out of PVR memory" each time; the rule shared with the L2 and zvram grows): after a failed pvr_mem_malloc,
 * no retry until vram_free is 64 KiB above the lowest value seen since the failure, or RT_BACKOFF grow calls passed. */
#define RT_BACKOFF 64u
static struct { uint32_t low, calls; uint8_t on; } rtb;
extern int dc_zvram_write(void *vdst, const void *src, uint32_t n) __attribute__((weak));    /* src/mem/dc_zvram.c (tests: */
extern void dc_zvram_read(void *dst, const void *vsrc, uint32_t n) __attribute__((weak));    /* plain copies) */
extern void dc_zvram_read2(void *dst, const void *vsrc, uint32_t n) __attribute__((weak));
static uint32_t rtsum[RT_MAX];          /* sum of the page as stored (dc_coldsum.h sum_run) */
static uint8_t rtbad[RT_MAX];           /* 1 = the slot did not take a page (a line stayed wrong): not used again */
/* a page to / from its slot, 4 KiB at a time (summed while it is in the cache) */
static int rt_put(unsigned s, uint32_t f) {              /* 1 = done, 0 = the slot is refused from now on */
    uint32_t a = 0, b = 0;
    for (uint32_t o = 0; o < DC_VM_FRAME; o += 4096) {
        if (!dc_zvram_write) memcpy((void *)(uintptr_t)(rta[s] + o), (const void *)(uintptr_t)(f + o), 4096);
        else if (!dc_zvram_write((void *)(uintptr_t)(rta[s] + o), (const void *)(uintptr_t)(f + o), 4096)) { rtbad[s] = 1; return 0; }
        sum_run(&a, &b, (const void *)(uintptr_t)(f + o), 4096);
    }
    rtsum[s] = sum_fin(a, b);
    return 1;
}
/* A copy that differs from the page stored is read again: right now = a misread; else the slot is damaged and there is no
 * other copy: the game gets it as it is, counted (perf line field X). */
static void rt_get(uint32_t f, unsigned s) {
    for (int t = 0; t < 2; t++) {
        uint32_t a = 0, b = 0;
        for (uint32_t o = 0; o < DC_VM_FRAME; o += 4096) {
            if (dc_zvram_read) dc_zvram_read((void *)(uintptr_t)(f + o), (const void *)(uintptr_t)(rta[s] + o), 4096);
            else memcpy((void *)(uintptr_t)(f + o), (const void *)(uintptr_t)(rta[s] + o), 4096);
            sum_run(&a, &b, (const void *)(uintptr_t)(f + o), 4096);
        }
        const int ok = sum_fin(a, b) == rtsum[s];
        if (t) dc_perf_vf[ok ? DCV_ANRD : DCV_ANBAD]++;
        if (ok) return;
    }
}
/* a few bytes of a page in its slot (dc_vm_peek): no sum of their own, so read twice */
static inline void rt_peek(void *d, uint32_t v, uint32_t n) {
    if (dc_zvram_read2) dc_zvram_read2(d, (const void *)(uintptr_t)v, n); else memcpy(d, (const void *)(uintptr_t)v, n);
}
static void rt_free(unsigned s) {                       /* slot s is empty again (page restored, or released); IRQs off */
    if (rto[s] == NOWN) return;
    region_t *r = &reg[rto[s] >> 16];
    if (r->rti) r->rti[rto[s] & 0xFFFFu] = 0;
    rto[s] = NOWN; rts.held--;
}
static inline uint16_t now64(void) { return (uint16_t)(timer_ns_gettime64() >> 26); }   /* ~67 ms units */
/* The clock of fseen: now64(), but in stage play at most USE_UPD of it for each game update (dc_vm_vraw_grow, once per flip, begins one).
 * FWARM_MS / FCOLD_MS say "not used for so long"; when an update itself takes a second, a page used once in every update is not seen for
 * a second either: it left, and its return made the next update as long. So 1 s is at least 2 whole updates here, 10 s about 30. Never goes back. */
#define USE_UPD 5u
static uint16_t us_now, us_real, us_left = USE_UPD;
static int play_raw(void);
static uint16_t use64(void) {
    int o = irq_disable();
    const uint16_t n = now64();
    uint32_t d = (uint16_t)(n - us_real);
    if (d && play_raw()) { if (d > us_left) d = us_left; us_left = (uint16_t)(us_left - d); }
    us_real = n; us_now = (uint16_t)(us_now + d);
    const uint16_t u = us_now;
    irq_restore(o);
    return u;
}
static volatile uint32_t upd_n;
static void use_update(void) { int o = irq_disable(); use64(); us_left = USE_UPD; upd_n++; irq_restore(o); }
uint32_t dc_vm_updates(void) { return upd_n; }
int dc_vm_quiet(uint32_t t, uint32_t u, uint32_t ms) {
    const uint32_t d = now_ms() - t;
    if ((int32_t)d < 0) return 0;                        /* a stamp with | 1 can lie 1 ms ahead */
    return d >= ms && (!play_raw() || upd_n - u >= DC_VM_QUIET_UPD || d >= 4u * ms);
}
static uint32_t anon_frame_raw(void) {                   /* one 64 KiB frame (P1), 0 when the pool is exhausted */
    uint32_t f;
    if (nafree) f = afree[--nafree];
    else {
        if (aused + DC_VM_FRAME > abytes) return 0;
        f = (uint32_t)(uintptr_t)apool + aused;
        aused += DC_VM_FRAME;
    }
    if (fown) fown[fidx(f)] = NOWN;
    if (fprot) { fprot[fidx(f)] = 0; flr[fidx(f)] = zs.stored; }   /* a new residency starts with a use */
    return f;
}
static uint32_t sp_shrink(void);
static uint32_t zr_squeeze(void);
static int kept_frame(void);
static uint32_t anon_frame_opt(void) {                  /* a frame for optional work (prefetch, AD): the clock, the slabs */
    uint32_t f = anon_frame_raw();
    if (!f && fown && kept_frame()) f = anon_frame_raw();   /* aged retained copies before any page */
    if (!f && fown) f = zr_reclaim();                    /* the coldest ANON page goes to the compressed store */
    if (!f && fown) f = sp_shrink();                     /* nothing else to take: a slab's parts go back to their blobs */
    return f;
}
static uint32_t anon_frame(void) {                      /* a frame for a fault or a re-read: + the caches, any CLEAN file page */
    uint32_t f = anon_frame_opt();
    if (!f && ra_give()) f = anon_frame_raw();
    if (!f && fown) f = zr_squeeze();
    return f;
}
dc_vm_stats_t dc_vm_stats;
/* Nothing of a frame's old content in the I-cache any more: CCR.ICI alone, IRQs masked, from P2 as the SH-4 asks (8 instructions before the
 * return to cached code). Not KOS's cache_write_ccr: it empties the operand cache first, 512 lines by a loop that is itself fetched from
 * RAM, 0.2 ms a page-in with IRQs masked, and the game loads what it had there again. The new content is in RAM by then
 * (dcache_wback_range, all callers); loads of it through any view find the same physical lines. */
static void __attribute__((noinline)) icache_drop_p2(void) {
    volatile uint32_t *ccr = (volatile uint32_t *)0xFF00001Cu;
    *ccr |= 0x800u;
    __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop" ::: "memory");
}
static void icache_drop(void) {
    const int o = irq_disable();
    ((void (*)(void))((uintptr_t)icache_drop_p2 | 0xA0000000u))();
    irq_restore(o);
}

static inline uint32_t pg_bytes(int sz) { return sz == DC_VM_1K ? 1u << 10 : sz == DC_VM_4K ? 4u << 10 : sz == DC_VM_64K ? 64u << 10 : 1u << 20; }

static void ldtlb_d(uint32_t va_page, uint32_t pa, int sz, int pr, int c, int d) {
    PTEH = (va_page & 0xFFFFFC00u) | (PTEH & 0xFFu);
    PTEL = (pa & 0x1FFFFC00u) | 0x100u | ((uint32_t)(sz & 2) << 6) | ((uint32_t)pr << 5) | ((uint32_t)(sz & 1) << 4)
         | ((uint32_t)c << 3) | ((uint32_t)d << 2) /* D=1: no initial-write exception */ | 0x2u /* SH: shared, ASID ignored */;
    PTEA = 0;
    __asm__ volatile("ldtlb\n\tnop" ::: "memory");
}
static void ldtlb(uint32_t va_page, uint32_t pa, int sz, int pr, int c) { ldtlb_d(va_page, pa, sz, pr, c, 1); }

/* Drop every dynamic translation, keep the wired entries (index >= MMUCR.URB: KOS static maps, SQ): read them,
 * MMUCR.TI (invalidates the whole UTLB + ITLB), write them back. Used on eviction instead of an associative
 * single-entry invalidate because flycast's fast MMU keeps copies of replaced/invalidated entries in a lookup cache
 * that only TI clears (an evicted page would stay reachable there); on hardware both are correct, TI costs a few
 * extra refills of hot DIRECT pages. Memory-mapped TLB arrays and MMUCR must be written from P2. */
static uint32_t wired_a[64], wired_d[64];
static void __attribute__((noinline)) tlb_flush_keep_wired_p2(void) {
    volatile uint32_t *mmucr = (volatile uint32_t *)0xFF000010u;
    uint32_t m = *mmucr, urb = (m >> 18) & 0x3F, i;
    if (!urb) urb = 64;
    for (i = urb; i < 64; i++) { wired_a[i] = *(volatile uint32_t *)(0xF6000000u | (i << 8)); wired_d[i] = *(volatile uint32_t *)(0xF7000000u | (i << 8)); }
    *mmucr = m | 4u;                                     /* TI */
    __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop" ::: "memory");
    for (i = urb; i < 64; i++) { *(volatile uint32_t *)(0xF7000000u | (i << 8)) = wired_d[i]; *(volatile uint32_t *)(0xF6000000u | (i << 8)) = wired_a[i]; }
    __asm__ volatile("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop" ::: "memory");
}
/* tlb_gen counts the flushes: a PAGED frame (fr[i].ld) or the evictor's in-flight ANON frame (bg_touched) that got no
 * UTLB load since the last flush has no translation anywhere (UTLB, ITLB copies, flycast's lookup cache: all filled
 * from loads, all emptied by TI), so it leaves residency without a flush of its own. Only the flushes done here count:
 * one elsewhere just makes a frame look mapped (an extra flush, never a stale entry). */
static uint32_t tlb_gen = 1;
static struct { uint32_t done, skip, bg; } tfs;   /* PAGED eviction flushes made / saved, evictor commits without one (census) */
static void tlb_flush_dyn_(void) {
    tlb_gen++;
    ((void (*)(void))((uintptr_t)tlb_flush_keep_wired_p2 | 0xA0000000u))();
}
/* flushes by call site (source line), for the 'cold: tlb' line (dc_vm_flush_sites): every flush drops every dynamic
 * translation, so each costs one refill of every code / ANON page touched after it (b199 DR play: 484 flushes/s) */
#define FSITES 24u
static struct { uint32_t line, n, last; } fsite[FSITES];
static void tlb_flush_site(uint32_t line) {
    for (uint32_t k = 0; k < FSITES; k++)
        if (fsite[k].line == line || !fsite[k].line) { fsite[k].line = line; fsite[k].n++; break; }
    tlb_flush_dyn_();
}
#define tlb_flush_dyn() tlb_flush_site(__LINE__)
/* " L:N" per site with flushes since the previous call, most first, into buf; returns the length */
int dc_vm_flush_sites(char *buf, int len) {
    uint32_t d[FSITES], k, m = 0;
    int o = irq_disable();
    for (k = 0; k < FSITES; k++) { d[k] = fsite[k].n - fsite[k].last; fsite[k].last = fsite[k].n; }
    irq_restore(o);
    if (len > 0) buf[0] = 0;
    for (int t = 0; t < 8; t++) {
        uint32_t b = 0, bi = FSITES;
        for (k = 0; k < FSITES; k++) if (d[k] > b) { b = d[k]; bi = k; }
        if (bi == FSITES) break;
        m += (uint32_t)snprintf(buf + m, len > (int)m ? (size_t)len - m : 0, " %lu:%lu", (unsigned long)fsite[bi].line, (unsigned long)b);
        d[bi] = 0;
        if ((int)m >= len) break;
    }
    return (int)m;
}
void dc_vm_flush(void) {
    int o = irq_disable();
    tlb_flush_dyn();
    irq_restore(o);
}

static region_t *find(uint32_t va) {
    region_t *l = last_hit;
    if (l && va - l->va < l->size) return l;
    for (int i = 0; i < nreg; i++) if (va - reg[i].va < reg[i].size) { last_hit = &reg[i]; return &reg[i]; }
    return NULL;
}

/* ---- snapshots of evicted pages for reads that must not page them in (dc_vm_peek; docs/MEMORY_FIT.md 19.5) ----
 * A reader that parses small ranges of a page on every use (src/pvr/gs_pvr.c: the native texture leaf stub, block,
 * fingerprint and CLUT of every GS upload, every game update) copies them through dc_vm_peek: from the frame through P1
 * while the page is resident (no UTLB load, so the clock does not count the read as a use), else from a snapshot.
 * dc_vm_peek registers the 32-byte lines it copies from a resident page (want set). When a page with a want set leaves
 * residency (compressed, dropped, delta-dropped: zr_store / fdrop, also from the carves) its wanted lines are copied
 * from the frame into the line pool. A page that is not resident cannot change (a store faults it in first), so the
 * snapshot is its content until the page is backed again (anon_back, file_refill) or released, which free it.
 * Sizes (2026-12-23: 28-34 want pages, 373 lines at most in Dragon Road, 466 in 0x4E; the largest page 170 lines in 37
 * ranges): the want sets are chains of 12 line ranges (dc_vmpeek.h, 4 KiB in all); the line pool is the unused tail of
 * the scratch frame after the block store's metadata (dc_zr_init: DC_ZR_META), 576 lines, no memory of its own. */
#define NXL ((DC_VM_FRAME - DC_ZR_MAXLEN - DC_ZR_META) / 32u)   /* snapshot lines in the scratch frame's tail */
#include "dc_vmpeek.h"                  /* xw_t want sets, xln line pool (zscratch + DC_ZR_MAXLEN + DC_ZR_META) */
static uint8_t xg[NXW];                 /* per set: generation, bumped when the set is given to a page (dc_vm_peek memo) */
static uint32_t xuse;
static struct { uint32_t res, snap, miss, cap, capfail, lines, lines_hw, wfull, wpages, mmiss, spk, msp, mnw, mns, mnl; } xs;
uint32_t dc_vm_snap_ser[NXW];           /* per set: number of the snapshot it holds (each capture a new one), 0: none (dc_vm_snap_set) */
static uint32_t xser;
static void xc_free(const region_t *r, uint32_t pg) {   /* page backed again or released: its snapshot goes */
    if (r->xwi && r->xwi[pg]) { dc_vm_snap_ser[r->xwi[pg] - 1] = 0; xs.lines -= xw_unsnap(&xw[r->xwi[pg] - 1]); }
}
static void xc_unwant(const region_t *r, uint32_t pg) { /* released: the want set goes too (new memory, new readers) */
    if (!r->xwi || !r->xwi[pg]) return;
    xc_free(r, pg);
    xw_drop(&xw[r->xwi[pg] - 1]); xs.wpages--;
}
static void xc_capture(const region_t *r, uint32_t pg, uint32_t f) {   /* page leaving residency, frame f (P1) holds it */
    if (!r->xwi || !r->xwi[pg]) return;
    xw_t *w = &xw[r->xwi[pg] - 1];
    if (xw_held(w)) return;
    unsigned fail = 0, got = xw_save(w, (const uint8_t *)(uintptr_t)f, &fail);
    if (fail) xs.capfail++;
    if (got) { xs.cap++; if (!++xser) xser = 1; dc_vm_snap_ser[w - xw] = xser; }
    xs.lines += got; if (xs.lines > xs.lines_hw) xs.lines_hw = xs.lines;
}
static void xc_want(region_t *r, uint32_t pg, uint32_t po, uint32_t n) {   /* resident page: lines [po, po + n) are read */
    if (!r->xwi) return;
    unsigned wi = r->xwi[pg];
    if (!wi) {
        uint32_t dropped = 0;
        int e = xw_new(&r->xwi[pg], &dropped);
        if (e < 0) { xs.wfull++; return; }
        xs.wpages += 1u - dropped; xg[e]++; wi = (unsigned)e + 1;
    }
    xw_t *w = &xw[wi - 1];
    w->use = ++xuse;
    if (xw_held(w)) return;                              /* (never: a resident page has no snapshot) */
    unsigned a = po / XL, b = (po + n - 1) / XL, k = w->lk;
    if (k < w->nr && w->rs[k] <= a && (unsigned)w->rs[k] + w->rn[k] > b) return;   /* the range of the last add */
    xw_put(w, a, b);
}
/* dc_vm_peek fast path. The backend peeks the same leaf bytes of every texture it uploads, every frame: ~14k peeks/s at
 * night (g67), ~3 us each in flycast, most of it xc_want (a call and a linear range scan) and the memcpy call. Here: the
 * last region, one resident page, lines known to be wanted already, small word copies inline; anything else is
 * peek_slow, the general loop. Known: xm, the last peeks whose lines were in their page's want set (va, length, set,
 * its generation: xg bumps when the set is given to another page, the only time its ranges shrink); else xc_want (its
 * range search is binary). A stale or colliding xm entry could only skip a registration, and a line missing from a
 * snapshot is a peek miss (the caller reads in place): never wrong bytes. Flycast, resident 16 B peeks (pbench): 3.0 ->
 * 1.7 us repeated, 3.0 -> 2.5 us over 1536 spots. */
_Static_assert(sizeof(xw_t) == 64, "xw_t: 64-byte stride");
/* b190p DR (PROF, frame skip off): 492,573 resident peeks, 147,361 of them (30 %) missed xm and ran xc_want with IRQs
 * masked; dc_vm_peek was 1.47 ms per frame. xm was 256 direct-mapped entries indexed by (va >> 5) ^ (va >> 14): two
 * peeks in one 32-byte line (a block header and the records 16 bytes after it) shared an entry, and any two spots
 * that shared one evicted each other on every upload, for good. Now 256 sets of 4 entries (8 KiB, +6 KiB .bss), the
 * set from a multiplicative hash of va >> 2 (peeks are word aligned), round-robin replacement: spots only evict each
 * other when more than 4 share a set. The entry check is unchanged, so only the hit rate moves: "peek resident N
 * (want scans M)" in the anon report. tests/mem/peekmemo_host.c: hit rates of both forms on upload-shaped spot sets. */
#define XM_SETS 256u
#define XM_WAYS 4u
#define XM_H(va) ((((va) >> 2) * 0x9E3779B1u) >> 24)
_Static_assert(XM_SETS == 1u << 8 && XM_WAYS == 4, "XM_H: 8 set bits; xm_rr wraps at 4");
static struct { uint32_t va; uint16_t n; uint8_t wi, gen; } xm[XM_SETS][XM_WAYS];
static uint8_t xm_rr[XM_SETS];          /* next way to replace */
static region_t *peek_r;                /* region of the last dc_vm_peek (the backend reads one ANON region) */
static int __attribute__((noinline)) peek_slow(region_t *r, uint32_t off, uint8_t *d, uint32_t n);
int dc_vm_peek(uint32_t va, void *dst, uint32_t n) {
    region_t *r = peek_r;
    if (!r || va - r->va >= r->size) {
        r = find(va);
        if (!r || r->kind != K_ANON || r->ashift != 16 || !fown) return -1;
        peek_r = r;
    }
    uint32_t off = va - r->va, pg = off >> 16, po = off & 0xFFFFu;
    if (!n || off + n > r->size || off + n < off) return -1;
    if (po + n > DC_VM_FRAME || !r->xwi) return peek_slow(r, off, dst, n);
    int o = irq_disable();
    const uint8_t *s;
    if (r->apt[pg]) s = (const uint8_t *)(uintptr_t)((r->apt[pg] | 0x80000000u) + po);   /* inside one resident page */
    else if (!r->xwi[pg] || !(s = xw_at(&xw[r->xwi[pg] - 1], po, n))) { irq_restore(o); return peek_slow(r, off, dst, n); }   /* else its snapshot */
    if (n <= 64 && !(((uintptr_t)dst | (uintptr_t)s | n) & 3)) {   /* the stub / block headers: words, no memcpy call */
        uint32_t *dw = (uint32_t *)dst;
        const uint32_t *sw = (const uint32_t *)s;
        for (uint32_t k = n >> 2; k; k--) { *dw++ = *sw++; __asm__("" : "+r"(dw), "+r"(sw)); }   /* (no memcpy pattern) */
    } else memcpy(dst, s, n);
    if (!r->apt[pg]) { xs.snap++; irq_restore(o); return 0; }
    unsigned wi = r->xwi[pg], h = XM_H(va), k = XM_WAYS;
    if (wi) for (k = 0; k < XM_WAYS; k++)
        if (xm[h][k].va == va && xm[h][k].n >= n && xm[h][k].wi == wi && xm[h][k].gen == xg[wi - 1]) break;
    if (k < XM_WAYS) xw[wi - 1].use = ++xuse;            /* known */
    else {
        xs.mmiss++;
        xc_want(r, pg, po, n);
        if ((wi = r->xwi[pg])) {
            for (k = 0; k < XM_WAYS && xm[h][k].va != va; k++) ;         /* its own entry (larger n, new set), else the next way */
            if (k == XM_WAYS) { k = xm_rr[h]; xm_rr[h] = (uint8_t)((k + 1) & (XM_WAYS - 1)); }
            xm[h][k].va = va; xm[h][k].n = (uint16_t)n; xm[h][k].wi = (uint8_t)wi; xm[h][k].gen = xg[wi - 1];
        }
    }
    xs.res++;
    irq_restore(o);
    return 0;
}
const volatile uint32_t *dc_vm_apt(uint32_t va) {
    const region_t *r = peek_r;
    return r && va - r->va < r->size ? &r->apt[(va - r->va) >> 16] : NULL;
}
unsigned dc_vm_snap_set(uint32_t va) {
    const region_t *r = peek_r;
    const uint32_t pg = r ? (va - r->va) >> 16 : 0;
    if (!r || va - r->va >= r->size || !r->xwi || r->apt[pg]) return 0;
    const unsigned wi = r->xwi[pg];
    return wi && dc_vm_snap_ser[wi - 1] ? wi : 0;
}
static int sp_peek(const region_t *r, uint32_t pg, uint32_t po, uint32_t m, uint8_t *d);
static int peek_slow(region_t *r, uint32_t off, uint8_t *d, uint32_t n) {
    int rc = 0, o = irq_disable();
    for (uint32_t e = off + n; off < e && !rc; ) {
        uint32_t pg = off >> 16, po = off & 0xFFFFu, m = e - off < DC_VM_FRAME - po ? e - off : DC_VM_FRAME - po;
        if (r->apt[pg]) {                                /* resident: the frame through P1 */
            memcpy(d, (const void *)(uintptr_t)((r->apt[pg] | 0x80000000u) + po), m);
            xc_want(r, pg, po, m); xs.res++;
        } else if (r->rti && r->rti[pg]) {               /* raw tier: the page itself, in VRAM */
            rt_peek(d, rta[r->rti[pg] - 1u] + po, m); xs.snap++;
        } else if (r->spi && r->spi[pg] && sp_peek(r, pg, po, m, d)) {
            xs.spk++;                                    /* SP page, the parts read are resident: their slots */
        } else {
            const xw_t *w = r->xwi && r->xwi[pg] ? &xw[r->xwi[pg] - 1] : NULL;
            for (uint32_t q = po; q < po + m && !rc; ) {
                int sl = w ? xw_line(w, q / XL) : -1;
                uint32_t k = XL - q % XL < po + m - q ? XL - q % XL : po + m - q;
                if (sl < 0) rc = 1;
                else memcpy(d + (q - po), &xln[sl][q % XL], k);
                q += k;
            }
            if (!rc) xs.snap++;
            else if (r->spi && r->spi[pg]) xs.msp++;     /* miss causes: SP page (its snapshot went when it became SP), */
            else if (!w) xs.mnw++;                       /* no want set, */
            else if (!xw_held(w)) xs.mns++;                    /* no snapshot (capture found no room, or never captured), */
            else xs.mnl++;                               /* lines never read while resident */
        }
        d += m; off += m;
    }
    if (rc) xs.miss++;
    irq_restore(o);
    return rc;
}

/* ---- ANON ---- */
/* zero a frame from P1 without reading memory: movca.l allocates each 32-byte line, then ocbwb writes it back (clean,
 * still cached: the faulting CPU access hits) or, for DMA (purge), ocbp writes it back and drops it (no stale zero
 * line in front of what the engine stores). The fill runs in the miss exception, so it touches only P1. */
static void zero_lines(uint32_t p1, uint32_t bytes, int purge) {
    for (uint32_t a = p1, e = p1 + bytes; a < e; a += 32) {
        register uint32_t z __asm__("r0") = 0;
        __asm__ volatile("movca.l r0,@%0" :: "r"(a), "r"(z) : "memory");
        volatile uint32_t *w = (volatile uint32_t *)a;
        w[1] = 0; w[2] = 0; w[3] = 0; w[4] = 0; w[5] = 0; w[6] = 0; w[7] = 0;
        if (purge) __asm__ volatile("ocbp @%0" :: "r"(a) : "memory");
        else __asm__ volatile("ocbwb @%0" :: "r"(a) : "memory");
    }
}
static uint32_t zr_restore(region_t *r, uint32_t off, int purge, int pf);
static uint32_t rt_restore(region_t *r, uint32_t page, int purge, int mode);
/* ---- sub-page residency (SP, docs/MEMORY_FIT.md 19.15). IRQs off or exception context. ----
 * A page evicted again after a restore is stored as 16 separately compressed 4 KiB parts (the patch blob format with
 * every part: lengths, streams, the parts' sums; pt_make_to mask 0xFFFF). Its next touches restore only the parts touched,
 * each into a 4 KiB slot of a slab frame with the cache colour of its VA (PA bits 13:12 = VA bits 13:12), mapped with a
 * 4 KiB UTLB entry. Slots leave by a clock (sref: set at each UTLB load): an unchanged part is freed, a changed one
 * replaces its stream in the blob (sp_write). At SP_PROMOTE parts resident, or for a user that needs the page in one frame
 * (anon_back: DMA via dc_vm_phys), the page is made whole (sp_flat) and stays a full page for SP_DENSE evictions.
 * Slabs grow only when every slot of a colour was touched since the clock last passed (at most zn / 4 frames); empty
 * slabs go back to the pool, anon_evict packs them (sp_compact); a frame request that finds nothing else empties one
 * (sp_shrink), so slabs never starve a re-read or a restore. DR heap (carve): ~210 pages wanted vs ~128 frames. */
#define NSPD 240u                       /* SP pages with parts resident (descriptor index + 1 fits spi) */
#define SLAB_MAX 48u
#define NSLOT (SLAB_MAX * NSUBB)
#define SP_PROMOTE 8u
#define SP_DENSE 8u
#define SPI_IDLE 0xFFu
#define SP_HDR (2u * NSUBB)             /* the 16 stream lengths */
static struct { uint32_t own; uint16_t res, seen, slot[NSUBB]; } spd[NSPD];   /* res: parts resident (0 = descriptor free);
                                         * seen: parts touched in this residency (-> spl when it ends) */
static uint32_t slab[SLAB_MAX];         /* P1 address of a slab frame, 0 = none */
static uint16_t slabu[SLAB_MAX];        /* its slots in use */
static unsigned nslab, shand;
static uint16_t sown[NSLOT];            /* (descriptor + 1) << 4 | part, 0 = free */
static uint8_t sref[NSLOT];
static uint32_t sld[NSLOT];             /* tlb_gen at the slot's last UTLB load: != tlb_gen = no translation of it anywhere (a
                                         * flush since), so it leaves or moves without a flush of its own (cf. fr[i].ld) */
static uint32_t ssum[NSLOT];            /* the part's hash as stored in the blob: unchanged = no write-back */
static uint8_t spf[NSLOT];              /* restored ahead by anon_evict, not touched since */
static struct { uint32_t dm, pr, hit, ev, wb, wfail, pm, fb, mv, rel, shrink, pf, pfhit, pfwaste, gfl, grow; uint64_t ns, pfns; } sps;
static void anon_load(region_t *r, uint32_t off);
static inline uint32_t slot_p1(unsigned s) { return slab[s >> 4] + ((s & 15u) << 12); }
/* dc_vm_peek of an SP page: [po, po + m) from the slots of its resident parts (a slot has the cache colour of its VA, so
 * the P1 read sees the lines the 4 KiB mapping wrote); 0 = a part is not resident (the caller's peek misses). */
static int sp_peek(const region_t *r, uint32_t pg, uint32_t po, uint32_t m, uint8_t *d) {
    if (r->spi[pg] == SPI_IDLE) return 0;
    unsigned dd = r->spi[pg] - 1u;
    for (uint32_t k = po >> 12; k <= (po + m - 1) >> 12; k++) if (!(spd[dd].res >> k & 1u)) return 0;
    for (uint32_t q = po, e = po + m; q < e; ) {
        uint32_t k = q >> 12, c = ((k + 1u) << 12) - q < e - q ? ((k + 1u) << 12) - q : e - q;
        memcpy(d + (q - po), (const void *)(uintptr_t)(slot_p1(spd[dd].slot[k]) + (q & 0xFFFu)), c);
        q += c;
    }
    return 1;
}
static inline uint32_t sum_hash(const uint32_t *ab) { return ab[0] ^ (ab[1] * 0x9E3779B1u); }   /* = ab_hash's sub-block hash */
static inline int sp_ok(const region_t *r, uint32_t page) {   /* store this page as SP: evicted before (it came back), no file record */
    return r->spi && !r->spx[page] && r->aes && r->aes[page] && !(r->fsa && r->fsa[page]);
}
/* part k of blob h -> dst (P1), its sums -> ab. Only the part is read: header, trailer entry, stream; wrong (pt_chk) = read
 * again. Damaged for good: decoded as far as it goes, counted; its content then differs from ab, so it is written back
 * whole when it leaves. */
static void sp_decode(uint16_t h, unsigned k, uint32_t dst, uint32_t *ab) {
    const uint8_t *p = dc_zr_ptr(h);
    const uint32_t end = dc_zr_len(h) - PT_TR * NSUBB;
    for (int tr = 0; ; tr++) {
        uint16_t len[NSUBB];
        uint32_t o = SP_HDR, w[3];
        const uint8_t *s = zscratch;
        if (p) { memcpy(len, p, SP_HDR); memcpy(w, p + end + PT_TR * k, PT_TR); }
        else { dc_zr_read(h, 0, (uint8_t *)len, SP_HDR); dc_zr_read(h, end + PT_TR * k, (uint8_t *)w, PT_TR); }
        for (unsigned j = 0; j < k; j++) o += len[j];
        uint32_t n = o < end && !(o & 3u) ? (len[k] < end - o ? len[k] & ~3u : end - o) : 0;
        if (p) s = p + o; else if (n) dc_zr_read(h, o, zscratch, n);
        ab[0] = w[0]; ab[1] = w[1];
        if (n && n == len[k] && pt_chk(s, n, w) == w[2]) {
            if (tr) dc_perf_vf[DCV_ANRD]++;
            dc_lz_decompress_n(s, n, (uint8_t *)(uintptr_t)dst, 4096u);
            return;
        }
        if (tr) { dc_perf_vf[DCV_ANBAD]++; dc_lz_decompress_bad(s, n, (uint8_t *)(uintptr_t)dst, 4096u); return; }
    }
}
static int sp_write(region_t *r, uint32_t page, unsigned k, uint32_t p1, const uint32_t *ab) {   /* part k changed: a new blob */
    uint16_t h = r->czh[page], len[NSUBB];
    uint32_t tot = dc_zr_len(h), o = SP_HDR, e = SP_HDR, n = 0;
    int bad;
    const uint8_t *src = dc_zr_data(h, zscratch, &bad);  /* the other parts go into the new blob: checked first. A damaged one
                                                          * keeps its pt_chk: sp_decode still finds it */
    memcpy(len, src, SP_HDR);
    uint32_t odd = 0;
    for (unsigned j = 0; j < NSUBB; j++) { if (j < k) o += len[j]; e += len[j]; odd |= len[j] & 3u; }
    if (odd || e + PT_TR * NSUBB != tot) return 0;              /* damaged lengths: the part stays resident */
    uint32_t rest = tot - o - len[k];                    /* the streams after k + the trailer */
    uint8_t *hi = zscratch + DC_ZR_MAXLEN - rest;        /* out of the way of the new stream */
    if (src != zscratch) memcpy(zscratch, src, o);
    memmove(hi, src + o + len[k], rest);
    if (o + rest < DC_ZR_MAXLEN) n = dc_lz_compress_n((const uint8_t *)(uintptr_t)p1, 4096u, zscratch + o, DC_ZR_MAXLEN - o - rest);
    if (!n) return 0;
    memmove(zscratch + o + n, hi, rest);
    len[k] = (uint16_t)n;
    memcpy(zscratch, len, SP_HDR);
    uint32_t nt = o + n + rest, *tr = (uint32_t *)(void *)(zscratch + nt - PT_TR * NSUBB + PT_TR * k);
    tr[0] = ab[0]; tr[1] = ab[1]; tr[2] = pt_chk(zscratch + o, n, ab);
    if (!dc_zr_fits(nt)) { uint32_t zf = anon_frame_raw(); if (zf) dc_zr_addframe(zf); }
    uint16_t h2 = dc_zr_put(zscratch, nt);
    if (!h2) { for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u; return 0; }
    zs.bytes = zs.bytes - tot + nt;
    dc_zr_free(h);
    for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
    pth[h2] = 0; ptm[h2] = 0;
    r->czh[page] = h2;
    return 1;
}
static void slot_free(unsigned s) {
    if (spf[s]) { spf[s] = 0; sps.pfwaste++; }           /* prefetched, never touched */
    sown[s] = 0; sref[s] = 0; slabu[s >> 4] &= (uint16_t)~(1u << (s & 15u));
}
static void sp_end(region_t *r, uint32_t page, unsigned d) {   /* descriptor d has no part left: the residency's parts -> spl */
    if (r->spl) r->spl[page] = spd[d].seen;
    spd[d].seen = 0;
}
static unsigned slot_free_c(unsigned c) {               /* a free slot of colour c, taken; NONE = none (no eviction) */
    uint32_t cm = 0x1111u << c;
    for (unsigned z = 0; z < SLAB_MAX; z++) if (slab[z] && (~slabu[z] & cm)) {
        unsigned s = z * NSUBB + (unsigned)__builtin_ctz(~slabu[z] & cm);
        slabu[z] |= (uint16_t)(1u << (s & 15u));
        return s;
    }
    return NONE;
}
static int slot_evict(unsigned s) {                     /* 1 = slot free (its entry must be flushed before reuse) */
    unsigned d = (sown[s] >> 4) - 1u, k = sown[s] & 15u;
    uint32_t own = spd[d].own, page = own & 0xFFFFu, ab[2];
    region_t *r = &reg[own >> 16];
    part_ab(slot_p1(s), ab);
    if (sum_hash(ab) != ssum[s]) {
        if (!sp_write(r, page, k, slot_p1(s), ab)) { sps.wfail++; return 0; }
        sps.wb++; pev_add(r, page, k < 8 ? PE_SPWB : PE_SPWB8, k);
    } else pev_add(r, page, k < 8 ? PE_SPFREE : PE_SPFREE8, k);
    sps.ev++;
    slot_free(s);
    spd[d].res &= (uint16_t)~(1u << k);
    if (!spd[d].res) { r->spi[page] = SPI_IDLE; sp_end(r, page, d); }
    return 1;
}
static void slab_reap(void) {                           /* empty slabs back to the pool */
    for (unsigned z = 0; z < SLAB_MAX; z++) if (slab[z] && !slabu[z]) { afree[nafree++] = slab[z] | 0x80000000u; slab[z] = 0; nslab--; }
    anon_used_update();
}
/* The clock clears sref without a flush: a slot loaded since the last flush (sld == tlb_gen) keeps its translation, so a
 * touch would not reload it and its use is unknown; it is passed over (as in use) until a flush (any site) drops it. A
 * slot with sref clear and no load since the last flush was not touched since that flush and the hand's pass, and has no
 * translation: it leaves without a flush. Only when a whole pass finds neither does slot_get flush, then takes the first
 * unknown one. (Before: one flush per call to re-arm the reference bits; DR play ~450/s, 90% of all dynamic flushes.) */
static unsigned slot_get(unsigned c) {                  /* a free slot of colour c (slot index & 3), NONE = none */
    uint32_t f;
    unsigned z, got = NONE, n, s, unk = NONE;
    int fl = 0;
    if ((got = slot_free_c(c)) != NONE) return got;
    for (n = 0; got == NONE && n < NSLOT; n++) {         /* clock: a slot not loaded since the hand last passed */
        s = shand; shand = shand + 1 == NSLOT ? 0 : shand + 1;
        if (!sown[s] || (s & 3u) != c) continue;
        if (sref[s]) { sref[s] = 0; continue; }
        if (sld[s] == tlb_gen) { if (unk == NONE) unk = s; continue; }
        if (slot_evict(s)) got = s;
    }
    if (got == NONE && unk != NONE) {                    /* no slot known unused: flush, the first unknown one goes */
        tlb_flush_dyn(); sps.gfl++;
        if (slot_evict(unk)) got = unk;
    }
    if (got == NONE && nslab < zn / 4) {                 /* every slot of the colour in use: a new slab (never another slab's) */
        for (z = 0; z < SLAB_MAX && slab[z]; z++) ;
        if (z < SLAB_MAX && ((f = anon_frame_raw()) || (f = zr_reclaim()))) { slab[z] = f; slabu[z] = 0; nslab++; got = z * NSUBB + c; anon_used_update(); sps.grow++; }
    }
    for (n = 0; got == NONE && n < NSLOT; n++) {         /* none: the first that can go */
        s = shand; shand = shand + 1 == NSLOT ? 0 : shand + 1;
        if (sown[s] && (s & 3u) == c) { int ld = sld[s] == tlb_gen; if (slot_evict(s)) { got = s; fl |= ld; } }
    }
    if (fl) tlb_flush_dyn();                             /* an evicted part's entry goes */
    if (got != NONE) slabu[got >> 4] |= (uint16_t)(1u << (got & 15u));
    return got;
}
static uint32_t sp_flat(region_t *r, uint32_t page, int purge) {   /* the SP page in one frame again: blob + resident parts */
    uint32_t f = anon_frame(), ab[2 * NSUBB], own = ((uint32_t)(r - reg) << 16) | page;
    if (!f) return 0;
    xc_free(r, page);                                    /* backed again: also straight from sp_fault with every descriptor in use */
    pev_add(r, page, PE_SPFLAT, 0);
    unsigned d = r->spi[page];
    uint16_t h = r->czh[page];
    pt_apply(h, 0xFFFFu, f, ab);
    if (d != SPI_IDLE) {
        int ld = 0;
        d--;
        for (unsigned k = 0; k < NSUBB; k++) if (spd[d].res >> k & 1u) {
            unsigned s = spd[d].slot[k];
            memcpy((void *)(uintptr_t)(f + (k << 12)), (const void *)(uintptr_t)slot_p1(s), 4096u);
            ld |= sld[s] == tlb_gen;
            slot_free(s);
        }
        spd[d].res = 0; spd[d].seen = 0;
        if (ld) tlb_flush_dyn();                         /* the parts' 4 KiB entries (the page is mapped 64 KiB from now) */
        slab_reap();
    }
    if (purge) for (uint32_t a = f; a < f + DC_VM_FRAME; a += 32) __asm__ volatile("ocbp @%0" :: "r"(a) : "memory");
    zr_drop(h);
    r->czh[page] = 0; r->spi[page] = 0; r->spx[page] = SP_DENSE;
    r->apt[page] = f & 0x1FFFFFFFu;
    fown[fidx(f)] = own; fref[fidx(f)] = FR_REF | FR_CNT1;
    dc_vm_stats.anon_pages++;
    anon_used_update();
    return r->apt[page];
}
static int sp_fault(region_t *r, uint32_t off) {        /* UTLB miss on an SP page: map the part, restoring it if needed */
    uint32_t page = off >> 16, k = (off >> 12) & 15u, own = ((uint32_t)(r - reg) << 16) | page, ab[2];
    uint64_t t0 = DC_STAT_NS();
    unsigned d = r->spi[page], s = NONE;
    if (d == SPI_IDLE) {
        for (d = 0; d < NSPD && spd[d].res; d++) ;
        if (d == NSPD) { sps.fb++; goto flat; }
        spd[d].own = own; spd[d].seen = 0; r->spi[page] = (uint8_t)(d + 1u);
        xc_free(r, page);                                /* its parts change from now: the dc_vm_peek snapshot goes */
        rd_note(r, page, zs.stored);
        pf_event(r, page);                               /* in the restore sequence: its successors' parts are restored ahead */
    } else d--;
    spd[d].seen |= (uint16_t)(1u << k);
    if (spd[d].res >> k & 1u) {                          /* resident: entry replaced or flushed, or restored ahead */
        s = spd[d].slot[k]; sref[s] = 1; sps.hit++;
        if (spf[s]) { spf[s] = 0; sps.pfhit++; pf_event(r, page); }   /* a prefetch saved this restore: walk on from here */
        goto map;
    }
    if ((unsigned)__builtin_popcount(spd[d].res) + 1u >= SP_PROMOTE) { sps.pm++; goto flat; }
    s = slot_get(k & 3u);
    spd[d].own = own; r->spi[page] = (uint8_t)(d + 1u);   /* (slot_get may have taken this page's last part: d stays ours) */
    if (s == NONE) { sps.fb++; goto flat; }
    sp_decode(r->czh[page], k, slot_p1(s), ab);
    ssum[s] = sum_hash(ab);
    spd[d].res |= (uint16_t)(1u << k); spd[d].slot[k] = (uint16_t)s;
    sown[s] = (uint16_t)(((d + 1u) << 4) | k); sref[s] = 1;
    sps.pr++; sps.ns += DC_STAT_NS() - t0; pev_add(r, page, k < 8 ? PE_SPPART : PE_SPPART8, k);
    if (r->ars) { r->ars[page]++; r->apc[page] = cur_pc; }
    if (r->atm) r->atm[page] |= (uint16_t)(1u << k);
map:
    sld[s] = tlb_gen;
    ldtlb_d(r->va + (off & ~0xFFFu), slot_p1(s) & 0x1FFFFFFFu, DC_VM_4K, DC_VM_RW, r->cached, 1);
    return 1;
flat:
    if (!sp_flat(r, page, 0)) return 0;
    anon_load(r, off);
    return 1;
}
static uint32_t sp_shrink(void) {                       /* anon_frame found no other frame: empty the emptiest slab, take it */
    int z = -1;
    for (unsigned y = 0; y < SLAB_MAX; y++)
        if (slab[y] && (z < 0 || __builtin_popcount(slabu[y]) < __builtin_popcount(slabu[z]))) z = (int)y;
    if (z < 0) return 0;
    int ok = 1, ld = 0;
    for (unsigned j = 0; j < NSUBB && ok; j++) if (slabu[z] >> j & 1u) { ld |= sld[z * NSUBB + j] == tlb_gen; ok = slot_evict((unsigned)z * NSUBB + j); }
    if (ld) tlb_flush_dyn();
    if (!ok) return 0;
    uint32_t f = slab[z];
    slab[z] = 0; nslab--; sps.shrink++;
    fown[fidx(f)] = NOWN;
    return f;
}
static void sp_release(region_t *r, uint32_t page) {   /* released game memory: parts and blob go (caller flushes, reaps) */
    unsigned d = r->spi[page];
    if (d != SPI_IDLE) {
        d--;
        for (unsigned k = 0; k < NSUBB; k++) if (spd[d].res >> k & 1u) slot_free(spd[d].slot[k]);
        spd[d].res = 0; spd[d].seen = 0;
    }
    zr_drop(r->czh[page]);
    r->czh[page] = 0; r->spi[page] = 0; r->spx[page] = 0;
    if (r->spl) r->spl[page] = 0;
    sps.rel++; pev_add(r, page, PE_SPREL, 0);
}
/* anon_evict, reserve full: the parts the SP page's last residency touched, into free slots (no slot is evicted for them,
 * no slab added). They start referenced (one clock pass of grace) and marked spf: the first touch counts a hit and walks
 * the restore sequence on from the page, a slot that leaves untouched counts as waste. */
static unsigned slot_cold(unsigned c) {                 /* a slot of colour c the clock already found unloaded, evicted; NONE = none */
    for (unsigned n = 0; n < NSLOT; n++) {
        unsigned s = shand; shand = shand + 1 == NSLOT ? 0 : shand + 1;
        if (sown[s] && (s & 3u) == c && !sref[s] && !spf[s] && sld[s] != tlb_gen && slot_evict(s)) { slabu[s >> 4] |= (uint16_t)(1u << (s & 15u)); return s; }
    }
    return NONE;
}
static unsigned sp_prefetch(region_t *r, uint32_t page) {
    unsigned d = r->spi[page], n = 0, s;
    uint16_t want = r->spl ? r->spl[page] : 0;
    uint32_t ab[2];
    uint64_t t0 = DC_STAT_NS();
    if (d == SPI_IDLE) {
        if (!want) return 0;
        for (d = 0; d < NSPD && spd[d].res; d++) ;
        if (d == NSPD) return 0;
        spd[d].own = ((uint32_t)(r - reg) << 16) | page; spd[d].seen = 0;
    } else d--;
    want &= (uint16_t)~spd[d].res;
    for (unsigned k = 0; k < NSUBB && want; k++) if (want >> k & 1u) {
        if ((unsigned)__builtin_popcount(spd[d].res) + 1u >= SP_PROMOTE) break;
        if ((s = slot_free_c(k & 3u)) == NONE && (s = slot_cold(k & 3u)) == NONE) continue;   /* (slot_cold: no translation, no flush) */
        if (!spd[d].res && r->spi[page] == SPI_IDLE) { r->spi[page] = (uint8_t)(d + 1u); xc_free(r, page); }   /* (also when slot_cold took its last part) */
        sp_decode(r->czh[page], k, slot_p1(s), ab);
        ssum[s] = sum_hash(ab);
        spd[d].res |= (uint16_t)(1u << k); spd[d].slot[k] = (uint16_t)s;
        sown[s] = (uint16_t)(((d + 1u) << 4) | k); sref[s] = 1; spf[s] = 1;
        n++;
    }
    if (n) { sps.pf += n; sps.pfns += DC_STAT_NS() - t0; }
    return n;
}
static int sp_compact(void) {                           /* anon_evict: the emptiest slab's parts into the others' free slots */
    int z = -1;
    unsigned spare = 0;
    for (unsigned y = 0; y < SLAB_MAX; y++)
        if (slab[y] && (z < 0 || __builtin_popcount(slabu[y]) < __builtin_popcount(slabu[z]))) z = (int)y;
    if (z < 0 || nslab < 2) return 0;
    for (unsigned c = 0; c < 4; c++) {
        uint32_t cm = 0x1111u << c, need = (uint32_t)__builtin_popcount(slabu[z] & cm), have = 0;
        for (unsigned y = 0; y < SLAB_MAX; y++) if (slab[y] && (int)y != z) have += (uint32_t)__builtin_popcount(~slabu[y] & cm);
        if (have < need) return 0;
        spare += have - need;
    }
    if (spare < NSUBB / 2) return 0;                    /* keep room for the next part restores */
    int ld = 0;
    for (unsigned j = 0; j < NSUBB; j++) if (slabu[z] >> j & 1u) {
        unsigned s = (unsigned)z * NSUBB + j, t;
        uint32_t cm = 0x1111u << (j & 3u);
        int b = -1;
        for (unsigned y = 0; y < SLAB_MAX; y++)
            if (slab[y] && (int)y != z && (~slabu[y] & cm) && (b < 0 || __builtin_popcount(slabu[y]) > __builtin_popcount(slabu[b]))) b = (int)y;
        t = (unsigned)b * NSUBB + (unsigned)__builtin_ctz(~slabu[b] & cm);
        memcpy((void *)(uintptr_t)slot_p1(t), (const void *)(uintptr_t)slot_p1(s), 4096u);
        sown[t] = sown[s]; sref[t] = sref[s]; ssum[t] = ssum[s]; spf[t] = spf[s]; spf[s] = 0; slabu[b] |= (uint16_t)(1u << (t & 15u));
        sld[t] = sld[s]; ld |= sld[s] == tlb_gen;
        spd[(sown[s] >> 4) - 1u].slot[sown[s] & 15u] = (uint16_t)t;
        slot_free(s);
    }
    if (ld) tlb_flush_dyn();                             /* a moved part's entry still points at its old slot */
    slab_reap();
    sps.mv++;
    return 1;
}
/* back the page (and, grain 1 MiB, its whole group) holding off = va - r->va; IRQs off or exception context.
 * Returns the physical address of the 64 KiB page, 0 when the pool is exhausted. */
static uint32_t anon_back(region_t *r, uint32_t off, int purge) {
    uint32_t page = off >> r->ashift;
    if (r->apt[page]) return r->apt[page];
    uint64_t t0 = DC_STAT_NS();
    if (r->ashift == 12) {   /* 4 KiB page: a slot of the same cache colour (PA bits 13:12 = VA bits 13:12, the 16 KiB
                              * operand cache index), so the P1 zero fill and the P0 view share cache lines */
        uint32_t c = ((r->va + off) >> 12) & 3, f = 0;
        for (int i = 0; i < nsub && !f; i++)
            for (uint32_t k = c; k < 16; k += 4) if (!(sub[i].used & (1u << k))) { sub[i].used |= 1u << k; f = sub[i].f + (k << 12); break; }
        if (!f) {
            uint32_t fr64;
            if (nsub >= NSUB || !(fr64 = anon_frame())) return 0;
            sub[nsub].f = fr64; sub[nsub].used = 1u << c; f = sub[nsub].f + (c << 12); nsub++;
            anon_used_update();
        }
        zero_lines(f, 4096, purge);
        r->apt[page] = f & 0x1FFFFFFFu;
        dc_vm_stats.anon_4k_pages++;
        dc_vm_stats.anon_zero_ns += DC_STAT_NS() - t0;
        return r->apt[page];
    }
    uint32_t f;
    if (r->pst) r->pst[page] = PST_NONE;
    fforget(r, page);                                    /* callers re-read DROPPED pages before (fdropped): none left here */
    xc_free(r, page);                                    /* backed again: the snapshot is no longer its content's only copy */
    if (r->spi && r->spi[page]) return sp_flat(r, page, purge);   /* one frame wanted (DMA, a P1 copy) */
    if (r->rti && r->rti[page]) return rt_restore(r, page, purge, 0);
    if (r->czh && r->czh[page]) return zr_restore(r, off, purge, 0);
    if (agrain == DC_VM_FRAME) { if (!(f = anon_frame())) return 0; if (fown) fown[fidx(f)] = ((uint32_t)(r - reg) << 16) | page; }
    else {
        if (aused + agrain > abytes) return 0;
        f = (uint32_t)(uintptr_t)apool + aused;
        aused += agrain;
    }
    zero_lines(f, agrain, purge);
    bg.zfill++; pev_add(r, page, PE_ZFILL, 0);                                          /* census: fresh pages (a pre-zeroed reserve would take these off the fault path) */
    if (fown) fref[fidx(f)] = 1;
    uint32_t first = agrain == DC_VM_FRAME ? page : (off & ~0xFFFFFu) >> 16, n = agrain >> 16, np = r->size >> 16;
    for (uint32_t k = 0; k < n; k++)                     /* grain 1 MiB: the group's pages inside the region */
        if (first + k < np) { r->apt[first + k] = (f & 0x1FFFFFFFu) + k * DC_VM_FRAME; dc_vm_stats.anon_pages++; }
    anon_used_update();
    dc_vm_stats.anon_zero_ns += DC_STAT_NS() - t0;
    return r->apt[page];
}

/* ---- compressed store: evict (compress) the coldest page, restore on touch. IRQs off or exception context. ----
 * Victim: clock over the pool frames that back a 64 KiB ANON page. A frame whose reference bit is set (UTLB entry loaded
 * since the last sweep) gets a second chance; the sweep then flushes the UTLB so live pages re-set the bit on their next
 * touch. Never evicted: frames with no owner (carved blocks, the scratch, 4 KiB-region sub frames, zframes), pages that
 * dc_vm_phys handed out in the last PIN_MS (DMA / P1 copies run without the MMU), pages that do not compress to
 * DC_ZR_MAXLEN. */
static inline int frec(unsigned i);
#define BG_RESERVE 3u                   /* anon_evict: free frames it keeps (below) */
static void prot_admit(unsigned fi, uint32_t d) {      /* frame fi: a page restored d stores after its eviction (IRQs off) */
    unsigned np = 0, ev = 0, v = ~0u;
    uint32_t old = 0, now = now_ms();
    for (unsigned k = 0; k < zn; k++) {
        if (fown[k] == NOWN || k == fi) continue;
        if (fprot[k] == 1 && pown[k] == fown[k]) { np++; if (zs.stored - flr[k] >= old) { old = zs.stored - flr[k]; v = k; } }
        else if ((!(fref[k] & FR_NZ) || frec(k)) && !fpinned(k, now)) ev++;   /* the clock can take it */
    }
    unsigned hir = zn / 16u > BG_RESERVE + 2u ? zn / 16u : BG_RESERVE + 2u;   /* unprotected evictable frames kept: the
                                                         * evictor's reserve comes from them, and the cycle's excess passes */
    prs.np = np;
    if (np + 1u + hir <= np + ev) prs.adm++;            /* room in the protected set */
    else if (v != ~0u && old > d) { fprot[v] = 0; prs.swap++; }   /* hotter than the protected page used longest ago */
    else { prs.rej++; fprot[fi] = 2; pown[fi] = fown[fi]; return; }   /* a predicted return all the same: anon_evict does
                                                         * not store it ahead (it would come back: store + restore) */
    fprot[fi] = 1; pown[fi] = fown[fi]; flr[fi] = zs.stored;
}
static uint32_t zr_restore(region_t *r, uint32_t off, int purge, int pf) {   /* pf: a prefetch (anon_evict), not a fault */
    uint32_t page = off >> 16, f = pf ? anon_frame_opt() : anon_frame();
    if (!f) return 0;
    uint64_t t0 = timer_ns_gettime64();
    uint16_t h = r->czh[page];
    uint32_t ab[2 * NSUBB];
    int bad = 0;                                         /* damaged in VRAM (counted: perf line field X), no other copy */
    if (h == DC_ZR_ZERO) zero_lines(f, DC_VM_FRAME, purge);
    else {
        const uint8_t *zp = dc_zr_data(h, zscratch, &bad);   /* consecutive blocks: decoded in place, else gathered (anon_frame above
                                                              * is done with the scratch) */
        uint32_t n = dc_zr_len(h) - ZT_AB;
        if (!bad) dc_lz_decompress(zp, n, (uint8_t *)(uintptr_t)f);
        else dc_lz_decompress_bad(zp, n, (uint8_t *)(uintptr_t)f, DC_VM_FRAME);
        memcpy(ab, zp + n, ZT_AB);
        if (pth[h]) bad |= pt_apply(pth[h], ptm[h], f, ab);
        if (purge) for (uint32_t a = f; a < f + DC_VM_FRAME; a += 32) __asm__ volatile("ocbp @%0" :: "r"(a) : "memory");
    }
    if (h != DC_ZR_ZERO && fkh && zs.kbytes + zr_len(h) > KEEP_MAX) kept_trim(zr_len(h));   /* aged copies make room */
    if (h != DC_ZR_ZERO && !bad && fkh && zs.kbytes + zr_len(h) <= KEEP_MAX) {   /* keep the copy: a clean re-eviction is free */
        fkh[fidx(f)] = ab_hash(ab, fks ? fks + NSUBB * fidx(f) : NULL);   /* the sums stored with the page: no hashing here */
        if (fkt) fkt[fidx(f)] = (uint16_t)zs.stored;
        zs.kcur++; zs.kbytes += zr_len(h);
    } else { zr_drop(h); r->czh[page] = 0; }
    r->apt[page] = f & 0x1FFFFFFFu;
    {   /* restored before half the pool turned over since its own eviction: the clock chose badly (a page the game touches
         * every update: task lists, per-frame objects), start it at the max use count (within two pool turns: one count);
         * anon_evict never takes a max-count page. Relative to the pool: with a working set far over it, every page would
         * qualify and the counts would mean nothing */
        uint16_t d = r->aes && r->aes[page] ? (uint16_t)(zs.stored - r->aes[page]) : 0xFFFFu;
        if (!pf && d != 0xFFFFu) rd16 += ((int32_t)(d > 1023u ? 1023u : d) * 16 - rd16) >> 3;
        fown[fidx(f)] = ((uint32_t)(r - reg) << 16) | page;
        if (pf) fref[fidx(f)] = FR_PF | 2 * FR_CNT1;
        else if (!fprot) fref[fidx(f)] = FR_REF | (d < zn / 2 ? FR_CNT : d < 2 * zn ? FR_CNT1 : 0);
        else {                                           /* not protected: no use count (probation) */
            uint16_t du = r->alu && r->alu[page] ? (uint16_t)(zs.stored - r->alu[page]) : (uint16_t)d;   /* from its last use */
            fref[fidx(f)] = FR_REF;
            if (du < 2 * zn) prot_admit(fidx(f), du);
        }
        if (pf) fseen[fidx(f)] = use64();
    }
    if (ftrk) { ftrk[fidx(f)] = !pf && r->atm ? ((((uint32_t)(r - reg) << 16) | page) + 1u) << 16 : 0; ftrt[fidx(f)] = now64(); }
    pev_add(r, page, PE_RESTORE, pf != 0);
    if (pf) { pfs.ns += timer_ns_gettime64() - t0; pfs.pf++; }
    else {
        { uint64_t d = timer_ns_gettime64() - t0; zs.dns += d; if (d > zs.max_rest) zs.max_rest = d; }
        zs.restored++; zs.restore_win++;
        if (r->ars) { r->ars[page]++; r->apc[page] = cur_pc; }
        rd_note(r, page, zs.stored);
        pf_event(r, page);
    }
    dc_vm_stats.anon_pages++;
    anon_used_update();
    return r->apt[page];
}
/* raw tier: the page back from its slot into a frame, by copy; the slot is free (IRQs off or exception context). mode 0:
 * a touch (fault, dc_vm_phys), 1: ahead of its touch (anon_evict), 2: the slot goes (dc_vm_vraw_release; not in use) */
static uint32_t rt_restore(region_t *r, uint32_t page, int purge, int mode) {
    unsigned s = r->rti[page] - 1u;
    uint32_t f = mode ? anon_frame_opt() : anon_frame();   /* never takes slot s: it holds a page that is not resident */
    if (!f) return 0;
    uint64_t t0 = DC_STAT_NS();
    unsigned fi = fidx(f);
    uint32_t own = ((uint32_t)(r - reg) << 16) | page;
    rt_get(f, s);
    if (purge) for (uint32_t a = f; a < f + DC_VM_FRAME; a += 32) __asm__ volatile("ocbp @%0" :: "r"(a) : "memory");
    r->apt[page] = f & 0x1FFFFFFFu;
    fown[fi] = own;
    fref[fi] = FR_NZ | (mode == 1 ? FR_PF : mode ? 0u : FR_REF);   /* as refused: not compressed again unless stored to */
    if (fnzw) fnzw[fi] = rtw[s];
    fseen[fi] = use64();
    if (ftrk) { ftrk[fi] = !mode && r->atm ? (own + 1u) << 16 : 0; ftrt[fi] = now64(); }
    xc_free(r, page);                                    /* (dc_vm_peek read the slot) */
    rt_free(s);
    if (mode == 2) rts.mig++;
    else if (mode == 1) { rts.pf++; pfs.pf++; }
    else {
        if (fprot) {                                     /* the protected set as for a compressed page */
            uint16_t d = r->aes && r->aes[page] ? (uint16_t)(zs.stored - r->aes[page]) : 0xFFFFu;
            uint16_t du = r->alu && r->alu[page] ? (uint16_t)(zs.stored - r->alu[page]) : d;
            if (du < 2 * zn) prot_admit(fi, du);
        }
        rts.rs++; pev_add(r, page, PE_RAWRS, 0);
        if (r->ars) { r->ars[page]++; r->apc[page] = cur_pc; }
        rd_note(r, page, zs.stored);
        pf_event(r, page);
    }
    rts.rns += DC_STAT_NS() - t0;
    dc_vm_stats.anon_pages++;
    anon_used_update();
    return r->apt[page];
}
/* raw tier: frame i (a page the codec refused, no file record) to a free slot, the frame freed. 1 = done, 0 = no slot.
 * IRQs off. */
static int rt_store(unsigned i) {
    uint32_t own = fown[i], page = own & 0xFFFFu, f = (uint32_t)(uintptr_t)apool + (i << 16);
    region_t *r = &reg[own >> 16];
    unsigned s = 0;
    if (!r->rti || rt_hold || rts.held >= nrt) return 0;
    uint64_t t0 = DC_STAT_NS();
    while (s < RT_MAX && !(rta[s] && rto[s] == NOWN && !rtbad[s] && rt_put(s, f))) s++;
    if (s == RT_MAX) return 0;
    rto[s] = own; r->rti[page] = (uint8_t)(s + 1u); rtw[s] = fnzw ? fnzw[i] : 0;
    if (++rts.held > rts.hw) rts.hw = rts.held;
    rts.st++; pev_add(r, page, PE_RAWST, 0);
    if (fref[i] & FR_PF) pfs.waste++;                    /* prefetched, never touched */
    bg_mark(i);
    if (ftrk && ftrk[i]) {                               /* as zr_store_: its 4 KiB census entries end */
        if ((ftrk[i] >> 16) == ((own + 1u) & 0xFFFFu)) { trk_end(i, r, page); tlb_flush_dyn(); }
        ftrk[i] = 0;
    }
    fown[i] = NOWN; r->apt[page] = 0; afree[nafree++] = f | 0x80000000u;
    if (r->pst) r->pst[page] = PST_NONE;
    dc_vm_stats.anon_pages--;
    rd_stamp(r, page, zs.stored); lu_stamp(r, page, i);
    zs.stored++;                                         /* evictions (the reuse distances count every one) */
    rts.sns += DC_STAT_NS() - t0;
    return 1;
}
static int rt_room(void) {                              /* rt_store has an empty slot */
    if (rt_hold || rts.held >= nrt) return 0;            /* all slots hold a page (a reclaim pass asks for up to 123 pages) */
    for (unsigned q = 0; q < RT_MAX; q++) if (rta[q] && rto[q] == NOWN && !rtbad[q]) return 1;
    return 0;
}
/* compress frame i into the store; 1 = done (frame freed or turned into a zframe), 0 = page not compressible */
static int zr_store_(unsigned i, int conv, uint8_t *pre, uint32_t plen, const uint32_t *pab, int psp);
/* + snapshot of the page's wanted lines (dc_vm_peek). pre: the page compressed beforehand (anon_evict; plen 0 = refused;
 * room for the ZT_AB trailer after it), pab: the hash sums of the frame as it is now (or NULL); psp: pre is an SP blob (pt_make_to mask 0xFFFF, sums included) */
static int zr_store_p(unsigned i, int conv, uint8_t *pre, uint32_t plen, const uint32_t *pab, int psp) {
    uint32_t own = fown[i], page = own & 0xFFFFu;
    region_t *r = &reg[own >> 16];
    xc_capture(r, page, (uint32_t)(uintptr_t)apool + (i << 16));
    int st = zr_store_(i, conv, pre, plen, pab, psp);
    if (st <= 0) xc_free(r, page);
    return st;
}
static int zr_store(unsigned i, int conv) { return zr_store_p(i, conv, NULL, 0, NULL, 0); }
static int zr_store_(unsigned i, int conv, uint8_t *pre, uint32_t plen, const uint32_t *pab, int psp) {
    uint32_t own = fown[i], page = own & 0xFFFFu;
    region_t *r = &reg[own >> 16];
    uint32_t f = (uint32_t)(uintptr_t)apool + (i << 16);
    const uint32_t *w = (const uint32_t *)f;
    uint64_t t0 = timer_ns_gettime64();
    uint32_t k;
    if (fref[i] & FR_PF) pfs.waste++;                    /* prefetched, never touched */
    bg_mark(i);
    if (ftrk && ftrk[i]) {                               /* its 4 KiB census entries: a failed store keeps the page resident and
                                                          * the next miss maps 64 KiB over them (UTLB multiple hit) */
        if ((ftrk[i] >> 16) == ((own + 1u) & 0xFFFFu)) { trk_end(i, r, page); tlb_flush_dyn(); }
        ftrk[i] = 0;
    }
    uint16_t base = 0;                                       /* != 0: stored as this retained copy + a patch of pmask */
    uint32_t pmask = 0, kl = 0, ab[2 * NSUBB];
    int have_ab = 0;
    if (r->czh[page]) {                                      /* retained copy: still the page's content? */
        uint16_t kh = r->czh[page];
        kl = zr_len(kh);
        uint32_t cs[NSUBB], ch;
        if (pab) memcpy(ab, pab, ZT_AB); else fhash_ab(f, ab);
        have_ab = 1;
        ch = ab_hash(ab, fks ? cs : NULL);
        if (ch == fkh[i]) {                                  /* unchanged: the copy is the page, no compression */
            zs.kcur--; zs.kbytes -= kl; zs.khit++; pev_add(r, page, PE_CLEAN, 0);
            fown[i] = NOWN; r->apt[page] = 0; afree[nafree++] = f | 0x80000000u;
            if (r->pst) r->pst[page] = PST_NONE;
            fforget(r, page);
            dc_vm_stats.anon_pages--;
            rd_stamp(r, page, zs.stored); lu_stamp(r, page, i);
            zs.stored++; zs.store_win++; zs.cns += timer_ns_gettime64() - t0;
            return 1;
        }
        zs.kmiss++;
        if (fks) {
            uint32_t cm = 0;
            unsigned m = 0;
            for (k = 0; k < NSUBB; k++) if (cs[k] != fks[NSUBB * i + k]) { cm |= 1u << k; m++; }
            kchg[m]++;
            cm |= ptm[kh];                                   /* the patch covers every sub-block that differs from the copy */
            if (m && (unsigned)__builtin_popcount(cm) <= PT_MAX) { base = kh; pmask = cm; }
        }
    }
    uint16_t h = 0; uint32_t len = 0;
    uint8_t *zsrc = zscratch;
    int spm = 0;                                             /* stored as an SP blob */
    if (base && !(len = pt_make(f, pmask, ab))) { zs.ptfail++; base = 0; }
    if (!base) {
        zr_unkeep(r, page);                                  /* changed: free the stale copy, compress the page anew */
        for (k = 0; k < DC_VM_FRAME / 4; k += 8) if (w[k] | w[k + 1] | w[k + 2] | w[k + 3] | w[k + 4] | w[k + 5] | w[k + 6] | w[k + 7]) break;
        if (k == DC_VM_FRAME / 4) { h = DC_ZR_ZERO; zs.zcur++; zs.zero++; }
        else {
            if (pre) spm = psp;
            else if (sp_ok(r, page)) {                       /* it came back once: its parts restore separately next time */
                spm = (len = pt_make_to(f, 0xFFFFu, ab, zscratch, DC_ZR_MAXLEN, !have_ab)) != 0;
                have_ab |= spm;
            }
            if (spm) { if (pre) { zsrc = pre; len = plen; } }
            else if (!(len = pre ? plen : dc_lz_compress((const uint8_t *)f, zscratch, DC_ZR_MAXLEN - ZT_AB))) { zs.refused++; zs.rns += timer_ns_gettime64() - t0; return 0; }
            else {                                           /* + the trailer: the page's hash sums */
                if (pre) zsrc = pre;
                if (!have_ab) { if (pab) memcpy(ab, pab, ZT_AB); else fhash_ab(f, ab); }
                memcpy(zsrc + len, ab, ZT_AB); len += ZT_AB;
            }
        }
    }
    if (h != DC_ZR_ZERO) {
        if (dc_zr_fits(len)) {
            if (!(h = dc_zr_put(zsrc, len))) return -1;      /* no handle left: not the page's fault (a patched page keeps its copy) */
            fown[i] = NOWN; r->apt[page] = 0; afree[nafree++] = f | 0x80000000u;
        } else {
            if (!conv) return -1;                             /* caller wants the frame itself back: no room yet */
            fown[i] = NOWN; r->apt[page] = 0;               /* the frame itself becomes a zframe (the data is in the scratch) */
            dc_zr_addframe(f);
            if (!(h = dc_zr_put(zsrc, len))) {              /* no zframe / handle left: undo, not the page's fault */
                uint32_t zf;
                while ((zf = dc_zr_reap()) && zf != f) afree[nafree++] = zf | 0x80000000u;
                fown[i] = ((uint32_t)(r - reg) << 16) | page; r->apt[page] = f & 0x1FFFFFFFu;
                return -1;
            }
        }
        zs.bytes += len;
        pth[h] = 0; ptm[h] = 0;
        if (base) {                                          /* the page = the retained copy + this patch (replacing an older one) */
            uint16_t op = pth[base];
            if (op) {
                zs.bytes -= dc_zr_len(op); dc_zr_free(op);
                for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
            } else zs.ptcur++;
            pth[base] = h; ptm[base] = (uint16_t)pmask;
            zs.kcur--; zs.kbytes -= kl; zs.ptst++; pev_add(r, page, PE_PATCH, (unsigned)__builtin_popcount(pmask) > 7u ? 7u : (unsigned)__builtin_popcount(pmask));
            h = base;
        } else zs.pcur++;
    }
    if (h == DC_ZR_ZERO) { fown[i] = NOWN; r->apt[page] = 0; afree[nafree++] = f | 0x80000000u; }
    r->czh[page] = h;
    if (r->spi) { if (spm) { r->spi[page] = SPI_IDLE; sps.dm++; } else if (r->spx[page]) r->spx[page]--; }
    pev_add(r, page, PE_STORE, spm != 0);
    if (r->pst) r->pst[page] = PST_NONE;
    fforget(r, page);
    dc_vm_stats.anon_pages--;
    rd_stamp(r, page, zs.stored); lu_stamp(r, page, i);
    zs.stored++; zs.store_win++; zs.cns += timer_ns_gettime64() - t0;
    if (zs.pcur + zs.zcur > zs.hw_pcur) zs.hw_pcur = zs.pcur + zs.zcur;
    return 1;
}
static inline int ffile(unsigned i) {                   /* frame i holds a CLEAN page with a file record */
    uint32_t own = fown[i], page = own & 0xFFFFu;
    if (own == NOWN || !refill_fn) return 0;
    region_t *r = &reg[own >> 16];
    return r->fsa && r->fsa[page] && r->pst && (r->pst[page] == PST_CLEAN || r->pst[page] == PST_TEX);
}
static inline int frec(unsigned i) {                    /* frame i holds a page with a file record (CLEAN, or stored to since) */
    uint32_t own = fown[i];
    if (own == NOWN || !refill_fn) return 0;
    region_t *r = &reg[own >> 16];
    return r->fsa && r->fsa[own & 0xFFFFu] && r->pst;
}
/* Drop the page of frame i that has a file record (frame to the free list, record kept = DROPPED: re-read on its next touch).
 * Hash equal to the file content's: plain drop. Hash miss (stored to; flycast's dynarec skips the D=0 exception, so the
 * hash is the detector): the page is DIRTIED; with mode 0 it stays (the caller compresses it), with mode 1 / 2 it is
 * DELTA-DROPPED when at most DELTA_MAX of its 4 KiB sub-blocks differ from the file's (sub-block hashes of dc_vm_note_file):
 * those go raw to the compressed store (czh) and file_refill puts them back. Mode 1 may turn the frame itself into a
 * zframe when the store is full (zr_store conv; nothing for the caller then), mode 2 (carves) needs the frame back. A hash
 * miss without sub-block hashes, or with more changes, forgets the record (an ordinary dirty page). 1 = dropped. */
extern void dc_cold_file_missed(uint32_t sa, uint32_t eo) __attribute__((weak));   /* src/mem/dc_cold.c, stats builds: the "fp:" line */
extern int dc_cold_file_get(uint32_t sa, uint32_t eo, void *dst, int game) __attribute__((weak));   /* src/mem/dc_cold.c: file pages in */
extern void dc_cold_file_put(uint32_t sa, uint32_t eo, const void *src) __attribute__((weak));   /* the VRAM L2 slots */
extern int dc_cold_l2_take(uint32_t a) __attribute__((weak));   /* a raw slot's VRAM block becomes a code slot: 1 = taken */
extern int dc_cold_l2_spare(uint32_t vram_free) __attribute__((weak));
extern uint32_t dc_cold_file_far(void) __attribute__((weak));
extern int dc_cold_file_keep(uint32_t sa, uint32_t eo, uint32_t far) __attribute__((weak));   /* dropped now it would come back from the disc */
extern int dc_cold_in_play(void) __attribute__((weak));   /* stage play (dc_cold.c play_watch): the disc is the music's */
extern uint32_t dc_cold_l2_yield(void) __attribute__((weak));   /* one L2 slot's VRAM block, for good (rt_last) */
/* Stage play: a refused page stored to since its file read goes to the raw tier with its record forgotten (0.4 ms there,
 * as much back), not to a delta: a delta page needs the file's bytes again, 2-3 drive commands at its return, and an AD
 * (ad_pass) needs them at once (Dragon Road play: 7 AD passes and 4 re-reads in 30 s, two thirds of the AFS commands).
 * With no raw slot free it stays in its frame (as a refused page without a file does) unless VRAM holds the file's bytes,
 * for the AD and for the return (base_held). The AD never reads the disc in play; the return may, once: the base is looked
 * for at the drop only, and L2 can lose it before the return. A frame that is needed and found nowhere else comes from
 * rt_last. Not so a page with few changes (at most DELTA_MAX sub-blocks): it is delta-dropped whether VRAM holds the file's
 * bytes or not; if not, the page itself goes to a slot beside its delta (own_held), and only without that slot its return reads the disc. Held back like the others, such pages filled the pool where the
 * raw tier had no VRAM to grow (night 0x3C, one run of three: 260 file pages/s dropped and re-read for 8 s). */
static int play_raw(void) { return dc_cold_in_play && dc_cold_in_play(); }
#define FWARM_MS 1000u
#define FWARM64 ((uint16_t)((uint64_t)FWARM_MS * 1000000u >> 26))
static int fdrop_(unsigned i, int mode);
#define FCOLD64 ((uint16_t)((uint64_t)FCOLD_MS * 1000000u >> 26))
/* Frame i, a file page, is out of use: not seen for FCOLD_MS, and that much play has passed: what the load used last is asked for once more
 * when the play begins (0x4E: 10 of 31 pages, in the first half second), and then not again for most of it.
 * Such a page goes to a raw slot when there is one. When the code cache had none to give (dc_vm_vraw_grow) while pages come back, it leaves as
 * its AD alone, without the file's bytes in VRAM: its return reads the disc. ad_back does that in one go when the play ends. */
static uint16_t play64, dry64;          /* use64() at the play start (clock), when a raw slot was refused last */
static uint8_t dry;                     /* one was, in this play */
static int cold_use(unsigned i) { const uint16_t n = use64(); return (uint16_t)(n - fseen[i]) >= FCOLD64 && (uint16_t)(n - play64) >= FCOLD64; }
static int playing(void) { return dc_cold_playing && dc_cold_playing(); }
static void play_edge(void) {                           /* a play begins (also the one after a death: play_raw() stays 1 over the restart). IRQs off */
    static int was;
    const int on = playing();
    if (on && !was) { play64 = use64(); dry = 0; memset(adu, 0, sizeof adu); }
    was = on;
}
static int list_ok(unsigned i) {
    if (!play_raw()) return (uint16_t)(use64() - fseen[i]) >= FCOLD64;
    const uint32_t s = reg[fown[i] >> 16].fsi[fown[i] & 0xFFFFu];
    return dry && s && !adu[s - 1u] && (uint16_t)(use64() - dry64) < FWARM64 && playing() && cold_use(i);
}
static inline int ad_stay(unsigned i) {                 /* a page with its AD that may not go now (a drop attempt is a hash for nothing) */
    return ad_has(i) && !list_ok(i) && !base_held(&reg[fown[i] >> 16], fown[i] & 0xFFFFu, -1);
}
static int fdrop(unsigned i, int mode) {                /* + snapshot of the page's wanted lines (dc_vm_peek) */
    if (!frec(i)) return 0;
    uint32_t own = fown[i], page = own & 0xFFFFu;
    region_t *r = &reg[own >> 16];
    bg_mark(i);
    xc_capture(r, page, (uint32_t)(uintptr_t)apool + (i << 16));
    int st = fdrop_(i, mode);
    if (!st) xc_free(r, page);
    return st;
}
static int fdrop_(unsigned i, int mode) {
    if (!frec(i)) return 0;
    uint32_t own = fown[i], page = own & 0xFFFFu;
    region_t *r = &reg[own >> 16];
    uint32_t f = (uint32_t)(uintptr_t)apool + (i << 16), cur[NSUBB], h = fhash_sub(f, cur);
    uint16_t dh = 0;
    int conv = 0, own2 = 0;
    if (h != r->fhs[page]) {
        if (r->pst[page] == PST_CLEAN || r->pst[page] == PST_TEX) { r->pst[page] = PST_DIRTIED; dc_vm_dirtied++; fs.hashmiss++; }
        if (!r->fsi || !r->fsi[page]) { fforget(r, page); return 0; }
        unsigned slot = r->fsi[page] - 1u;
        uint32_t m = 0, n, q = 0;
        for (unsigned k = 0; k < NSUBB; k++) if (cur[k] != sbh[slot][k]) m |= 1u << k;
        const int held = base_held(r, page, 0);          /* no frame holds the file's bytes now: a VRAM copy is the only one, in every branch */
        if (!mode) return 0;                             /* (the caller compresses it, or forgets the record: raw tier) */
        dhist[__builtin_popcount(m)]++;                  /* statistics (anon: delta): changed sub-blocks per delta attempt */
        dlog[dlogn & 15].va = r->va + (page << 16); dlog[dlogn & 15].pc = r->apc ? r->apc[page] : 0; dlog[dlogn & 15].m = m; dlogn++;
        if ((unsigned)__builtin_popcount(m) > DELTA_MAX) {
            if (!adh[slot] || adv[slot] != h) {          /* no AD for these bytes: queued (ad_pass), or an ordinary dirty page */
                fs.dbig++;
                if (adq[slot] == 2) { fforget(r, page); return 0; }
                if (adh[slot]) ad_free(slot);            /* stored to since the AD was made */
                if (!adq[slot]) ad.q++;
                adq[slot] = 1;
                return 0;
            }
            if (!held && mode == 1 && !list_ok(i)) return 0;   /* the file's bytes left VRAM since:
                                                          * its return would read the disc. The AD stays */
            dh = adh[slot]; adh[slot] = 0;              /* AD drop: the delta becomes the page's (czh) */
            ad.cur--; ad.bytes -= zr_len(dh); ad.drops++;
            zs.dcur++; zs.dbytes += zr_len(dh); sdm[slot] = SDM_AD; sdh[slot] = h; fs.ddrops++;
        } else {
            if (adh[slot]) ad_free(slot);                /* fewer changes now: the raw sub-blocks below */
            n = (uint32_t)__builtin_popcount(m) << 12;
            for (unsigned k = 0; k < NSUBB; k++) if (m & (1u << k)) { memcpy(zscratch + q, (const void *)(uintptr_t)(f + (k << 12)), 4096); q += 4096; }
            if (!dc_zr_fits(n) && mode != 1) return 0;
            if (!held && dc_cold_file_put) { dc_cold_file_put(r->fsa[page], r->feo[page] + 1u, (const void *)(uintptr_t)f); own2 = 1; }   /* else its return reads the disc */
            if (!dc_zr_fits(n)) {
                conv = 1;                                /* the frame becomes a zframe (its sub-blocks are in the scratch) */
                fown[i] = NOWN;
                dc_zr_addframe(f);
            }
            if (!(dh = dc_zr_put(zscratch, n))) {        /* no handle left: undo */
                if (conv) { uint32_t zf; while ((zf = dc_zr_reap()) && zf != f) afree[nafree++] = zf | 0x80000000u; fown[i] = own; }
                return 0;
            }
            zs.dcur++; zs.dbytes += n; sdm[slot] = m; sdh[slot] = h; fs.ddrops++;
        }
    }
    if (!dh && dc_cold_file_put) dc_cold_file_put(r->fsa[page], r->feo[page], (const void *)(uintptr_t)f);   /* the file's bytes, unchanged */
    if ((uint16_t)(use64() - fseen[i]) < FWARM64) {      /* it goes although it is in use: no code page read ahead may take its slot */
        base_held(r, page, 2); if (own2) own_held(r, page, 2);
    }
    zr_unkeep(r, page);
    r->apt[page] = 0; r->pst[page] = PST_NONE; r->czh[page] = dh;
    fown[i] = NOWN; fref[i] = 0;
    if (!conv) afree[nafree++] = f | 0x80000000u;
    dc_vm_stats.anon_pages--;
    fs.drops++; FEV(r, page, 1); pev_add(r, page, PE_DROP, 0);
    rd_stamp(r, page, zs.stored); lu_stamp(r, page, i);
    return 1;
}
/* In stage play a file page seen in the last FWARM_MS is dropped only when the clock has found no page in no use (4 sweeps, as for a
 * re-read one), and by the evictor not at all while a frame is free: it only wants a reserve then (nor any other page in use). The passes of FAGE_DROP are all made in one call when frames
 * are short, so they say nothing about use. bench29c, night Eggmanland: the bytes of these pages were in VRAM (no FR_RR at their return),
 * the pool one or two frames short of the pages in use + the reserve; one was dropped, its return took three frames (file_refill_: one
 * now), the third by a drop of the next one, 20-45 a second for as long as the stage ran.
 * With its bytes in VRAM it goes for a fault as any page does: with every page in use one has to, and its return is a copy (about 2 ms), that of a
 * compressed page a store and a restore. */
/* frame i (a clock victim): stored without a full compress? (retained copy unchanged or patchable, or an all-zero page;
 * zr_store_ decides the same way). Else *h = its hash, for anon_evict's commit check. ab: its hash sums, for zr_store_p. IRQs off. */
static int zr_cheap(unsigned i, uint32_t *h, uint32_t *ab) {
    uint32_t own = fown[i], page = own & 0xFFFFu, f = (uint32_t)(uintptr_t)apool + (i << 16), cs[NSUBB];
    const region_t *r = &reg[own >> 16];
    const uint32_t *w = (const uint32_t *)(uintptr_t)f;
    uint16_t kh = r->czh[page];
    fhash_ab(f, ab); *h = ab_hash(ab, kh && fks ? cs : NULL);
    if (kh && kh < DC_ZR_NENT) {
        if (*h == fkh[i]) return 1;
        if (fks) {
            uint32_t cm = ptm[kh];
            unsigned m = 0;
            for (unsigned k = 0; k < NSUBB; k++) if (cs[k] != fks[NSUBB * i + k]) { cm |= 1u << k; m++; }
            if (m && (unsigned)__builtin_popcount(cm) <= PT_MAX) return 1;
        }
    }
    for (uint32_t k = 0; k < DC_VM_FRAME / 4; k += 8) if (w[k] | w[k + 1] | w[k + 2] | w[k + 3] | w[k + 4] | w[k + 5] | w[k + 6] | w[k + 7]) return 0;
    return 1;
}
/* bgv != NULL (anon_evict): a victim that needs a full compress is not stored but returned in *bgv (hash in *bgh), its
 * UTLB entry flushed so any touch from now on sets FR_REF; 0 is returned */
/* a clean file page in frame i that no VRAM slot would hold after a drop. *far: 1 = to be asked (again after a drop), the ranks are 0 or more than that */
static int file_keep(unsigned i, uint32_t *far) {
    const region_t *r = &reg[fown[i] >> 16];
    if (!dc_cold_file_keep || !dc_cold_file_far) return 0;
    if (*far == 1u) *far = dc_cold_file_far();
    return dc_cold_file_keep(r->fsa[fown[i] & 0xFFFFu], r->feo[fown[i] & 0xFFFFu], *far);
}
/* ---- sparse pages leave by parts before any page leaves whole ----
 * 0x4E, the first 9 s: 5 updates touch 156 pages and the pool holds about 163, some of them idle, so pages went round (40 stores + 26 returns per 2 s).
 * 43 of the 156 are touched in 4 parts of 16 or fewer: by parts they need 7 frames.  A page became SP only at its second eviction, and unseen: 22 of 38 were
 * dense, 8 part restores and a rebuild each, while the sparse ones in use in every update were protected and never left.  So while pages come back
 * (LK_HEAT), once per update: end the last look, count the parts of its pages, begin the next.  Sparse: noted in lkm, and the next frame a fault needs
 * comes from it (lk_take).  Dense: whole for its next SP_DENSE evictions, as a page that sp_flat had to make whole again. */
static int lk_may(unsigned i, uint32_t now) {            /* frame i holds a page that can become SP */
    if (fown[i] == NOWN || (fref[i] & (FR_NZ | FR_PF)) || frec(i) || fpinned(i, now)) return 0;
    const region_t *r = &reg[fown[i] >> 16];
    const uint32_t pg = fown[i] & 0xFFFFu;
    return r->kind == K_ANON && r->ashift == 16 && r->spi && !r->spi[pg] && !r->spx[pg] && r->apt[pg];
}
static void lk_step(void) {                              /* once per flip, thread context */
    if (!lkm || !ftrk) return;
    int o = irq_disable();
    const uint32_t rs = zs.restored + rts.rs, now = now_ms();
    const uint32_t d = rs - lk.rs;
    lk.rs = rs;
    lk.heat += 4u * (d > 64u ? 64u : d) - (lk.heat + 3u) / 4u;
    if (lk.on && upd_n - lk.u >= LK_UPD) {
        for (unsigned q = 0; q < lk.n; q++) {
            const unsigned i = lk.f[q];
            const uint32_t t = ftrk[i];
            if (!t || fown[i] == NOWN || (t >> 16) != ((fown[i] + 1u) & 0xFFFFu)) continue;   /* it left meanwhile */
            const unsigned n = (unsigned)__builtin_popcount(t & 0xFFFFu);
            ftrk[i] = 0;
            if (!n || !lk_may(i, now)) continue;         /* idle: the clock's; read through P1 (dc_vm_phys pins it): parts unknown */
            if (n <= LK_PARTS) { lkm[i] = fown[i] + 1u; lk.sparse++; }
            else if (n >= SP_PROMOTE) { reg[fown[i] >> 16].spx[fown[i] & 0xFFFFu] = SP_DENSE; lk.dense++; }
        }
        lk.on = 0;
        tlb_flush_dyn();                                 /* 4 KiB entries under the 64 KiB one that comes next */
    }
    if (!lk.on && lk.heat >= LK_HEAT && play_raw()) {
        lk.n = 0;
        for (unsigned k = 0; k < zn && lk.n < LK_N; k++) {
            const unsigned i = lk.hand;
            lk.hand = lk.hand + 1u >= zn ? 0 : lk.hand + 1u;
            if (!lk_may(i, now) || lkm[i] == fown[i] + 1u) continue;
            if (ftrk[i] && (ftrk[i] >> 16) == ((fown[i] + 1u) & 0xFFFFu)) trk_end(i, &reg[fown[i] >> 16], fown[i] & 0xFFFFu);   /* (PROF: every restored page is under its census) */
            ftrk[i] = (fown[i] + 1u) << 16; ftrt[i] = now64();
            lk.f[lk.n++] = (uint16_t)i;
        }
        if (lk.n) { lk.on = 1; lk.u = upd_n; lk.looks++; tlb_flush_dyn(); }
    }
    irq_restore(o);
}
static int lk_take(uint32_t now) {                       /* a sparse page out by parts: 1 = done (a frame is free, or the store grew by it). IRQs off */
    if (!lkm) return 0;
    for (unsigned i = 0; i < zn; i++) {
        if (!lkm[i]) continue;
        const int ok = lkm[i] == fown[i] + 1u && lk_may(i, now);
        lkm[i] = 0;
        if (!ok) continue;
        const uint32_t pg = fown[i] & 0xFFFFu;
        region_t *r = &reg[fown[i] >> 16];
        uint32_t ab[2 * NSUBB], len;
        zr_unkeep(r, pg);                                /* a kept copy is of the whole page */
        len = pt_make_to((uint32_t)(uintptr_t)apool + (i << 16), 0xFFFFu, ab, zscratch, DC_ZR_MAXLEN, 1);
        if (len && zr_store_p(i, 1, zscratch, len, ab, 1) > 0) { lk.taken++; return 1; }
        r->spx[pg] = SP_DENSE; lk.refused++;             /* too big by parts, or no handle: whole */
    }
    return 0;
}
static uint32_t zr_reclaim_(unsigned *bgv, uint32_t *bgh);
static uint32_t zr_reclaim(void) { return zr_reclaim_(NULL, NULL); }
static uint32_t zr_reclaim_(unsigned *bgv, uint32_t *bgh) {
    int o = irq_disable();
    uint64_t rt0 = DC_STAT_NS();
    uint32_t out = 0, now = now_ms();
    uint16_t n64 = use64();
    int cleared = 0, changed = 0;
    const int play = play_raw();
    play_edge();
    uint32_t far = 1;                                     /* file_keep: not asked yet */
    int room = -1;                                        /* rt_room() for refused pages the hand passes; -1: to be asked (again) */
    while (!bgv && play && !out && lk_take(now)) { changed = 1; if (nafree) out = afree[--nafree]; }
    for (unsigned k = 0; k < zn * 6 && !out; k++) {   /* file pages need up to 4 visits */
        unsigned i = zhand;
        zhand = zhand + 1 == zn ? 0 : zhand + 1;
        if (fown[i] == NOWN) continue;
        if (fpinned(i, now)) continue;
        if (flr && (fref[i] & FR_REF)) flr[i] = zs.stored;       /* a use seen (protected set: recency, reuse distance) */
        unsigned nz = fref[i] & FR_NZ;
        if (!(fref[i] & FR_RR) && frec(i) && fhot_has(reg[fown[i] >> 16].fsa[fown[i] & 0xFFFFu])) { fref[i] |= FR_RR; fh.kept++; }   /* hot entry */
        /* dropped instead of compressed (the disc holds it): a CLEAN file page not re-read since its last drop, or a file
         * page the codec refuses (CLEAN, or stored to: DELTA-DROPPED); a re-read one only after FCOLD_MS unseen */
        if (nz ? frec(i) : ffile(i) && !(fref[i] & FR_RR)) {
            if (fref[i] & FR_REF) { fref[i] &= ~(FR_REF | FR_AGE); fseen[i] = n64; cleared = 1; zs.nzref += nz != 0; continue; }
            if ((fref[i] & FR_AGE) < FAGE_DROP) { fref[i] += FR_AGE1; continue; }
            if (play && !(fref[i] & FR_RR) && (bgv || k < zn * 4) && (uint16_t)(n64 - fseen[i]) < FWARM64
                && (bgv || !base_held(&reg[fown[i] >> 16], fown[i] & 0xFFFFu, -1))) { fs.warm++; continue; }
            /* Dropping costs nothing now, but without a VRAM slot for the file's bytes the return is a disc read, 200 times that of a compressed page (0x18
             * late, one burst: 8 clean pages of one file went, 3 of them twice, 2 s of reads). So it goes as other pages do, compressed or to the raw tier */
            if (play && (nz ? k < zn * 4 && !adpend(i) && reg[fown[i] >> 16].pst[fown[i] & 0xFFFFu] != PST_DIRTIED : !(fref[i] & FR_RR)) && file_keep(i, &far)) {
                if (nz) {
                    if (reg[fown[i] >> 16].rti && rt_room() && (uint16_t)(n64 - fseen[i]) >= FWARM64) {
                        fforget(&reg[fown[i] >> 16], fown[i] & 0xFFFFu);
                        if (rt_store(i)) { fs.keep++; changed = 1; if (nafree) out = afree[--nafree]; continue; }
                    }
                    zs.nzskip++; continue;
                }
                fs.keep++; fref[i] = FR_RR;                      /* compressed below */
            }
            else if (!nz || !(fref[i] & FR_RR) || (uint16_t)(n64 - fseen[i]) >= FCOLD64 || k >= zn * 4) {   /* nothing else after 4 sweeps: dropped anyway */
                int raw = nz && reg[fown[i] >> 16].rti && play_raw() && rt_room();
                if (!(nz && (adpend(i) || ad_stay(i))) && fdrop(i, nz && !raw ? 1 : 0)) { changed = 1; far = 1; room = -1; if (nafree) out = afree[--nafree]; continue; }
                if (raw) {                                       /* stored to since the read (hash, or queued for its AD) */
                    if (frec(i)) fforget(&reg[fown[i] >> 16], fown[i] & 0xFFFFu);
                    if (rt_store(i)) { changed = 1; if (nafree) out = afree[--nafree]; continue; }
                }
                if (!nz) fref[i] &= FR_RR;                       /* stored to since the read: compressed below (record kept) */
            }
        }
        if (bgv && (fref[i] & FR_PF) && (uint16_t)(n64 - fseen[i]) < PF_TTL64) continue;   /* anon_evict leaves its prefetches alone for PF_TTL */
        if (fref[i] & FR_NZ) {                                   /* refused and unchanged since: compressing it again is waste */
            if (fref[i] & FR_REF) { fref[i] &= ~FR_REF; cleared = 1; zs.nzref++; }   /* census: was it touched since the last pass */
            else if (!frec(i) && !(fprot && fprot[i] == 1 && pown[i] == fown[i] && k < zn * 4 && zs.stored - flr[i] < PROT_COLD)
                     && (room < 0 ? (room = rt_room()) : room) && (room = -1, rt_store(i))) { changed = 1; if (nafree) out = afree[--nafree]; continue; }   /* unused for a pass: raw tier */
            zs.nzskip++; continue;
        }
        if (fprot && fprot[i] == 1 && pown[i] == fown[i] && (bgv || k < zn * 4)) {   /* protected: its uses are noted, it is not a victim (for the
                                                                 * evictor's reserve never: it took 1-14 pages in use an update) */
            if (fref[i] & FR_REF) { fref[i] &= ~FR_REF; flr[i] = zs.stored; fseen[i] = n64; cleared = 1; continue; }
            if (zs.stored - flr[i] < PROT_COLD) continue;
            fprot[i] = 0; prs.cold++;                            /* unused for PROT_COLD stores: probation */
        }
        if (bgv && fprot && fprot[i] == 2 && pown[i] == fown[i] && k < zn * 2) { prs.ret++; continue; }   /* predicted to return:
                                                                 * not stored ahead by anon_evict (the faults' clock takes it) */
        if (fref[i] & (FR_REF | FR_AGE)) {                       /* touched since the last pass: one more use (GCLOCK) */
            uint8_t c = fref[i] & FR_CNT;
            if (fref[i] & FR_REF) fseen[i] = n64;
            if ((fref[i] & FR_REF) && c != FR_CNT) c += FR_CNT1;
            fref[i] = (fref[i] & FR_RR) | c; cleared = 1; continue;
        }
        if (bgv && play && (uint16_t)(n64 - fseen[i]) < FWARM64) { fs.warm++; continue; }   /* in use: not for a reserve */
        if ((fref[i] & FR_CNT) && k < zn * 4) {                  /* after 4 sweeps without a victim (count 3 + 1): counts ignored */
            if (bgv && (fref[i] & FR_CNT) == FR_CNT) continue;   /* anon_evict: hot pages are neither taken nor aged (the faults' clock ages them) */
            fref[i] -= FR_CNT1; continue;
        }
        uint32_t ab[2 * NSUBB];
        if (bgv && !zr_cheap(i, bgh, ab)) { *bgv = i; changed = 1; break; }   /* compressed by anon_evict with IRQs on */
        int st = zr_store_p(i, 1, NULL, 0, bgv ? ab : NULL, 0);
        room = -1;
        if (st == 0) {                                           /* incompressible: D=0 from the next miss */
            fref[i] = FR_REF | FR_NZ | (fref[i] & FR_RR); fseen[i] = n64; cleared = 1;
            if (fnzw) fnzw[i] = dc_lz_why == 1 ? 1u : (uint8_t)(dc_lz_est > 253u ? 255u : 2u + dc_lz_est);
            continue;
        }
        if (st < 0) { fref[i] = FR_REF | (fref[i] & FR_RR); continue; }
        changed = 1;
        if (nafree) out = afree[--nafree];
    }
    if (changed || cleared) tlb_flush_dyn();
    if (out) fown[fidx(out)] = NOWN;
    else if (!bgv && (++zs.full <= 16 || !(zs.full & 255))) { printf("zram: full #%lu (pages %lu zero %lu, %lu KiB packed, %lu zframes, %lu refused)\n", (unsigned long)zs.full, (unsigned long)zs.pcur, (unsigned long)zs.zcur,
                             (unsigned long)(zs.bytes >> 10), (unsigned long)dc_zr_frames(), (unsigned long)zs.refused); }
    { uint64_t d = DC_STAT_NS() - rt0; if (d > zs.max_recl) zs.max_recl = d; }
    irq_restore(o);
    return out;
}
/* A refused page (FR_NZ) out of its frame when nothing else gives one: a raw slot, made from an L2 victim slot (a copy of
 * disc data) or free VRAM when none is empty. Its file record, queue entry (adq) and AD (adh) go: it is an ordinary dirty
 * page then. So a page queued for an AD can always leave, with no disc and no help from another thread. Pages not
 * referenced since the clock's last look first. Not inside a slot release (rt_hold: that slot must not come back).
 * 1 = a frame is on the free list. IRQs off. */
static int rt_last(uint32_t now) {
    unsigned v = zn;
    if (rt_hold) return 0;
    for (unsigned k = 0; k < 2 * zn && v == zn; k++) {
        unsigned i = (zhand + k) % zn;
        if (fown[i] == NOWN || !(fref[i] & FR_NZ) || (k < zn && (fref[i] & FR_REF)) || fpinned(i, now)) continue;
        if (reg[fown[i] >> 16].rti) v = i;
    }
    if (v == zn) return 0;
    if (!rt_room()) {
        unsigned q = 0;
        while (q < RT_MAX && rta[q]) q++;
        if (q == RT_MAX) return 0;
        uint32_t a = dc_cold_l2_yield ? dc_cold_l2_yield() : 0;
        if (!a) a = (uint32_t)(uintptr_t)DC_PVRMEM_TOP(DC_VM_FRAME);
        if (!a) return 0;
        rta[q] = a; rto[q] = NOWN; nrt++; rts.taken++;
    }
    region_t *r = &reg[fown[v] >> 16];
    uint32_t pg = fown[v] & 0xFFFFu;
    zr_unkeep(r, pg);
    if (frec(v)) fforget(r, pg);
    return rt_store(v);
}
/* ---- last resort for a demand frame (anon_frame: a fault, a re-read) when the clock and the slabs found none ----
 * The compressed store's caches go first -- retained copies of resident pages (kept: their next eviction compresses
 * again) and ADs (their page's next drop makes a new one) -- and its holes are compacted out, zframes back to the pool;
 * the clock then runs once more (the store has room again). Last, CLEAN file pages that are not DMA-pinned are dropped
 * whatever their use, in clock order, until one frame is free (re-read on their next touch); then a refused page goes to
 * VRAM taken from the code cache (rt_last). It fails only when the pool holds nothing but live compressed data, pinned
 * pages and refused pages, with no L2 slot and no free 64 KiB of VRAM left: memory really exhausted. Optional work
 * (prefetch, AD) never comes here (anon_frame_opt). DRAGOON (0x57) b55: the pool ran dry with 511 KiB of retained copies
 * in the store. IRQs off. */
static uint32_t zr_squeeze(void) {
    int o = irq_disable();
    uint32_t f, now = now_ms(), kb = zs.kbytes, adb = ad.bytes, zf0 = dc_zr_frames(), nd = 0;
    zs.squeeze++;
    dc_vm_ahead_stop = 1;
    for (unsigned i = 0; i < zn; i++) {
        uint32_t own = fown[i];
        if (own == NOWN) continue;
        region_t *r = &reg[own >> 16];
        if (r->kind == K_ANON && r->ashift == 16 && r->czh) zr_unkeep(r, own & 0xFFFFu);
    }
    for (unsigned k = 0; k < NSBH; k++) if (adh[k]) ad_free(k);
    while (dc_zr_compact()) for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
    if (!(f = anon_frame_raw())) f = zr_reclaim();
    for (unsigned k = 0; !f && k < zn; k++) {
        unsigned i = zhand + k < zn ? zhand + k : zhand + k - zn;
        if (!ffile(i) || fpinned(i, now)) continue;
        if (fdrop(i, 0)) { nd++; f = anon_frame_raw(); }
    }
    int rl = !f && rt_last(now);
    if (rl) f = anon_frame_raw();
    if (nd || rl) tlb_flush_dyn();
    zs.squeezed += f != 0;
    if (zs.squeeze <= 32 || !(zs.squeeze & 63))
        printf("anon: squeeze %lu: kept %lu KiB + AD %lu KiB freed, zframes %lu -> %lu, file pages dropped %lu%s: %s\n", (unsigned long)zs.squeeze,
               (unsigned long)((kb - zs.kbytes) >> 10), (unsigned long)((adb - ad.bytes) >> 10), (unsigned long)zf0, (unsigned long)dc_zr_frames(),
               (unsigned long)nd, rl ? ", a refused page to VRAM" : "", f ? "frame" : "NONE (pool exhausted)");
    irq_restore(o);
    return f;
}
/* ---- background evictor: keeps BG_RESERVE frames free in the EE's idle time, so a fault only decodes and maps ----
 * A thread at PRIO_MAX (no KOS ageing; idle is PRIO_MAX + 1). KOS switches to any READY thread at a tick or timer wake,
 * whatever the priorities, so the thread also checks before each unit of work that no other thread is READY and goes
 * back to sleep if one is: it works only while every other thread waits (at most the rest of one unit -- a compress,
 * ~4 ms -- runs after a game thread wakes). Victims come from the same clock as
 * zr_reclaim. Stores that need no full compress (retained copy unchanged or patched, zero page, file drops) run with IRQs
 * off as before. A full compress runs with IRQs on, into a free frame, and is committed (zr_store_p, IRQs off) only if
 * the frame still holds the victim, no UTLB load touched it (the sweep flushed its entry), it is not DMA-pinned and it
 * hashes as when picked; else the work is dropped (raced). With no frame free at all, one zr_reclaim with IRQs off makes
 * the first. DR: 64 stores/s x 3.85 ms were on the fault path, the EE ~50% idle. */
#define ZC_SLACK 48u                    /* free blocks (1.5 zframes) before anon_evict compacts: 16+ stay free after the reap */
static void (*bg_mid)(unsigned v);       /* tests: called between the compress and the commit */
static inline uint32_t frames_free(void) { return (abytes - aused) / DC_VM_FRAME + nafree; }
/* Aged copies give way to frames (i18b). g84 DR steady play: the cyclic working set was 2-3 frames over the pool while
 * 37 retained copies (509 KiB, 8 frames of zram) sat on pages resident since their restore, unused (clean +0 / changed
 * +0-4 per 2 s): every eviction a 3.5-4 ms compress of a page wanted back within 16 stores, + a 1.4 ms restore. A copy
 * saves 3-4 ms only if its page is evicted again; a frame stops the cycle. So before the clock compresses a page for a
 * frame (fault path, anon_evict), copies kept KEEP_AGE+ stores ago go, oldest first, until the holes let dc_zr_compact
 * empty a zframe (ZC_SLACK free blocks) or a drop empties one: that frame goes back to the pool (afree). Only when the
 * aged copies and the free blocks reach ZC_SLACK (no copy dropped for nothing) and, as zframes, the cycle's excess (rd16:
 * a page comes back after the excess's other evictions): a cycle far over the pool (a load, deltatest's pressure) gets
 * nothing from a few frames and its copies make most of its evictions cheap. Costs the block moves of one zframe (at
 * most 31 x 2 KiB). 1 = a frame freed. IRQs off. */
static uint32_t kfr, kfd;                /* census: frames made this way, copies dropped for them */
static int kept_frame(void) {
    uint32_t blk = dc_zr_free_blocks(), na0 = nafree;
    if (!dc_zr_frames() || dc_zr_excl() || kept_oldest(&blk) == ~0u || blk < ZC_SLACK) return 0;   /* no pool zframe / a VRAM
                                                         * yield running (dc_vm_zv_yield): nothing to compact */
    if (blk / (DC_VM_FRAME / DC_ZR_BLOCK) < (uint32_t)(rd16 + 8) >> 4) return 0;   /* fewer frames than the cycle's excess */
    for (;;) {
        if (dc_zr_free_blocks() >= ZC_SLACK && dc_zr_compact()) for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
        if (nafree > na0) break;
        unsigned i = kept_oldest(NULL);
        if (i == ~0u) break;
        zr_unkeep(&reg[fown[i] >> 16], fown[i] & 0xFFFFu);   /* zr_drop reaps a zframe it empties */
        kfd++;
    }
    if (nafree == na0) return 0;
    kfr++; anon_used_update();
    return 1;
}
static int ready_cb(kthread_t *t, void *d) { (void)d; return t != thd_current && t->state == STATE_READY && t->prio < PRIO_MAX; }
static int bg_yield(void) {                     /* dc_lz_yield during anon_evict's compress: the page was touched (its commit would be
                                                 * refused), or another thread wants the CPU and a frame is still free (with none,
                                                 * finishing beats a fault-path store) */
    if (thd_current != bg_thd) return 0;        /* a fault-path compress that preempted the evictor's: never aborted */
    if (bg_touched) return 1;
    int o = irq_disable(), y = frames_free() && thd_each(ready_cb, NULL);
    irq_restore(o);
    return y;
}
/* Compresses thrown away because of the page (touched meanwhile, or refused) since a frame came or went. One pick sweeps the clock until
 * it finds a victim, so with a pool in use all over it takes a page the game wants back at once, again and again (bench29b, night SNW:
 * 2-3 frames free and nobody asking for one). After BG_WASTE of them the evictor waits until the number of free frames changes, or
 * BG_WAIT_MS, in play also until the next update: by then other pages may be out of use. Another thread that wants the CPU (yield) says nothing about the page. */
#define BG_WASTE 2u
#define BG_WAIT_MS 300u
static uint32_t bg_wn, bg_wff, bg_wms, bg_wu;
static int bg_wait(uint32_t ff) {                /* IRQs off, ff frames free (not 0) */
    if (ff != bg_wff) { bg_wff = ff; bg_wn = 0; }
    if (bg_wn < BG_WASTE) return 0;
    if (now_ms() - bg_wms >= BG_WAIT_MS && (upd_n != bg_wu || !play_raw())) { bg_wn = 0; return 0; }
    bg.held++;
    return 1;
}
static void bg_wasted(void) { if (++bg_wn == BG_WASTE) { bg_wms = now_ms(); bg_wu = upd_n; } }
/* Out of play, while the store still holds lent head slots it had no room to give back (dc_vm_zr_reclaim): BG_LENT more. The
 * evictor stops at BG_RESERVE and the reclaim takes only frames above it, so without this no slot came back but by chance, and
 * the code pages pinned for them stayed pinned (0x18, restart after a fall: 13 of 14 at play end, 8 still 4.5 s later, three
 * other code pages in turn through the frames left). Each slot wants one frame; four a tick of play_watch (250 ms). */
#define BG_LENT 4u
static uint8_t bg_lent;
static uint32_t bg_goal(void) { return BG_RESERVE + (bg_lent && !play_raw() ? BG_LENT : 0u); }
/* Out of play, with nothing else to do: is the next file page one the codec refuses?  0x4E: 44 of them were compressed for nothing (2-5 ms each) in the
 * first two seconds of play, while the load before had waited a second for the drive.  Only pages with the file's bytes (mapped D = 0: a store makes them
 * DIRTIED, reads change nothing), each once a residency; the output is thrown away, the page stays where it is.  1 = one was looked at. */
#define JD_SCAN 32u
static unsigned jd_hand;
static int bg_judge(void) {
    int o = irq_disable();
    unsigned v = ~0u;
    uint32_t own = NOWN, sf = 0;
    for (unsigned k = 0; k < JD_SCAN && k < zn; k++) {
        const unsigned i = jd_hand;
        jd_hand = i + 1u >= zn ? 0 : i + 1u;
        if (!ffile(i) || (fref[i] & FR_NZ) || fjd[i] == (uint16_t)(fown[i] + 1u) || fpinned(i, now_ms())) continue;
        v = i; own = fown[i];
        break;
    }
    if (v != ~0u) sf = anon_frame_raw();
    bg_touched = 0;                                      /* (bg_v is not set: a load of the page's entry says nothing here) */
    irq_restore(o);
    if (!sf) return 0;
    dc_lz_aborted = 0; dc_lz_yield = bg_yield;
    const uint32_t len = dc_lz_compress((const uint8_t *)(uintptr_t)apool + (v << 16), (uint8_t *)(uintptr_t)sf, DC_ZR_MAXLEN - ZT_AB);
    dc_lz_yield = NULL;
    o = irq_disable();
    const int ab = dc_lz_aborted;
    if (!ab && fown[v] == own && ffile(v)) {
        fjd[v] = (uint16_t)(own + 1u);
        if (!len) {
            fref[v] |= FR_NZ;
            fnzw[v] = dc_lz_why == 1 ? 1u : (uint8_t)(dc_lz_est > 253u ? 255u : 2u + dc_lz_est);
        }
    } else jd_hand = v;                                  /* a thread woke, or another page by now: looked at again */
    afree[nafree++] = sf | 0x80000000u;
    irq_restore(o);
    return !ab;
}
static void *anon_evict(void *a) {
    (void)a;
    for (;;) {
        thd_sleep(3);
        for (unsigned n = 0; n < 32; n++) {
            int o = irq_disable();
            if (thd_each(ready_cb, NULL)) { irq_restore(o); break; }   /* another thread wants the CPU: not idle */
            uint32_t ff = frames_free(), x, h1 = 0;
            unsigned v = ~0u;
            if (ff >= bg_goal()) {                       /* reserve full: restore the next pages of the sequence ahead */
                int did = 0;
                unsigned out = 0;
                uint16_t n64 = use64();
                for (unsigned q = 0; q < zn; q++) out += fown[q] != NOWN && (fref[q] & FR_PF) && (uint16_t)(n64 - fseen[q]) < PF_TTL64;
                while (!did && pf_left && out < PF_MAX) {
                    const region_t *cr = &reg[pf_cur >> 16];
                    uint32_t nx = cr->anx ? cr->anx[pf_cur & 0xFFFFu] : 0;
                    pf_left--;
                    if (!nx) { pf_left = 0; break; }
                    pf_cur = nx - 1u;
                    region_t *pr = &reg[pf_cur >> 16];
                    uint32_t pg = pf_cur & 0xFFFFu;
                    if (pr->spi && pr->spi[pg]) { did = sp_prefetch(pr, pg) != 0; continue; }   /* SP: its last residency's parts */
                    if (!pr->apt[pg] && pr->rti && pr->rti[pg]) { did = rt_restore(pr, pg, 0, 1) != 0; continue; }   /* raw tier: a copy */
                    if (pr->apt[pg] || !pr->czh || !pr->czh[pg] || fdropped(pr, pg)) continue;   /* resident, never stored, or a delta */
                    if (pr->pst) pr->pst[pg] = PST_NONE;
                    fforget(pr, pg); xc_free(pr, pg);
                    did = zr_restore(pr, pg << 16, 0, 1) != 0;
                }
                if (!did && dc_zr_free_blocks() >= ZC_SLACK && dc_zr_compact()) {   /* holes: one zframe back to the pool */
                    for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
                    anon_used_update();
                    bg.compact++; did = 1;
                }
                if (!did && nslab > 1) did = sp_compact();       /* slabs freed by promotions / releases: one frame back */
                irq_restore(o);
                if (!did && !(fjd && !play_raw() && bg_judge())) break;
                continue;
            }
            if (!ff) {                                   /* no frame for the compress output: one store with IRQs off */
                if (kept_frame()) { irq_restore(o); continue; }   /* aged retained copies before any page */
                if ((x = zr_reclaim())) { afree[nafree++] = x | 0x80000000u; bg.sync++; }
                irq_restore(o);
                if (!x) break;
                continue;
            }
            if (bg_wait(ff)) { irq_restore(o); break; }
            if ((x = zr_reclaim_(&v, &h1))) { afree[nafree++] = x | 0x80000000u; bg.cheap++; irq_restore(o); continue; }
            if (v != ~0u && kept_frame()) { irq_restore(o); continue; }   /* a full compress next: aged retained copies first */
            uint32_t own = v != ~0u ? fown[v] : NOWN, f = (uint32_t)(uintptr_t)apool + (v << 16), sf = own != NOWN ? anon_frame_raw() : 0;
            int spv = own != NOWN && sp_ok(&reg[own >> 16], own & 0xFFFFu);
            bg_v = sf ? v : ~0u; bg_touched = 0;         /* in flight: any change of the frame from now on rejects the commit */
            if (own == NOWN && play_raw()) { bg_wn = BG_WASTE; bg_wms = now_ms(); bg_wu = upd_n; }   /* every page is in use (FWARM_MS); out of play the next sweep may find one */
            irq_restore(o);
            if (!sf) break;
            uint64_t t0 = timer_ns_gettime64();
            uint32_t len = 0, ab[2 * NSUBB];
            dc_lz_aborted = 0; dc_lz_yield = bg_yield;
            if (spv) len = pt_make_to(f, 0xFFFFu, ab, (uint8_t *)(uintptr_t)sf, DC_ZR_MAXLEN, 1);   /* SP blob */
            if (!len && !dc_lz_aborted) { spv = 0; len = dc_lz_compress((const uint8_t *)(uintptr_t)f, (uint8_t *)(uintptr_t)sf, DC_ZR_MAXLEN - ZT_AB); }
            dc_lz_yield = NULL;
            bg.ns += timer_ns_gettime64() - t0;
            if (dc_lz_aborted) {                         /* touched, or a thread became READY: the frame back, the victim is picked again later */
                o = irq_disable(); if (bg_touched) { bg.raced++; bg_wasted(); } else bg.yield++;
                bg_v = ~0u; afree[nafree++] = sf | 0x80000000u; irq_restore(o);
                break;
            }
            if (bg_mid) bg_mid(v);
            o = irq_disable();
            if (fown[v] == own && !bg_touched && !(fref[v] & FR_REF) && !fpinned(v, now_ms()) && (fhash_ab(f, ab), ab_hash(ab, NULL)) == h1) {
                int st = zr_store_p(v, 1, (uint8_t *)(uintptr_t)sf, len, ab, spv);
                if (st > 0) { bg.ev++; pev_add(&reg[own >> 16], own & 0xFFFFu, PE_BGCOMMIT, 0); }
                else if (!st) {
                    fref[v] = FR_REF | FR_NZ | (fref[v] & FR_RR); fseen[v] = use64(); bg.nz++; bg_wasted();
                    if (fnzw) fnzw[v] = dc_lz_why == 1 ? 1u : (uint8_t)(dc_lz_est > 253u ? 255u : 2u + dc_lz_est);
                }
                else fref[v] = FR_REF | (fref[v] & FR_RR);
                if (agrain != DC_VM_FRAME) tlb_flush_dyn(); else tfs.bg++;   /* !bg_touched: no load of v since the pick's flush */
            } else { bg.raced++; bg_wasted(); }
            bg_v = ~0u;
            afree[nafree++] = sf | 0x80000000u;
            irq_restore(o);
        }
    }
    return NULL;
}
/* ---- raw tier slots: the texture backend thread (pvr_mem_* has no lock), see dc_vmem.h ---- */
#define RT_CALM_MS 2000u                /* no new slots this long (dc_vm_quiet) after texture pressure took some back */
static uint32_t rt_rel_ms, rt_rel_u;
static unsigned rt_demand(unsigned *now) {               /* *now: those alone; resident refused pages the clock found unused, no file record
                                                         * (stage play: or stored to since the file read, + RT_SPARE ahead) */
    int play = play_raw();
    unsigned n = play ? RT_SPARE : 0;
    const uint16_t n64 = use64();
    uint32_t far = 1;
    int o = irq_disable();
    for (unsigned i = 0; i < zn; i++) {
        if (fown[i] == NOWN || (fref[i] & (FR_NZ | FR_REF)) != FR_NZ) continue;
        if (frec(i) && !(play && (adpend(i) || reg[fown[i] >> 16].pst[fown[i] & 0xFFFFu] == PST_DIRTIED
                                  || ((uint16_t)(n64 - fseen[i]) >= FWARM64 && file_keep(i, &far))))) continue;   /* or it would come back from the disc */
        n += reg[fown[i] >> 16].rti != NULL;
    }
    irq_restore(o);
    *now = n - (play ? RT_SPARE : 0);
    /* play: enough ahead for the clock (called once per flip), not one per waiting page: 22 slots stood for 8 pages, and
     * texture pressure took the VRAM back from the code cache (0x3C: 21 -> 9..13 victim slots) */
    return play && n > RT_STEP ? RT_STEP : n;
}
/* the slot to give back: kind 0 empty, 1 + pages (moved back into frames); RT_MAX = none. IRQs off */
static unsigned rt_victim(int kind) {
    unsigned s = RT_MAX;
    for (unsigned q = 0; q < RT_MAX; q++) {             /* lowest address first: the tenants stack down from the top of
                                                         * VRAM, the lowest borders the hole above the textures (dc_pvrmem.h) */
        if (!rta[q] || (!kind && rto[q] != NOWN)) continue;
        if (s == RT_MAX || rta[q] < rta[s]) s = q;
    }
    return s;
}
static void *rt_take(unsigned s) {                      /* slot s (empty) leaves the tier; IRQs off */
    void *p = (void *)(uintptr_t)rta[s];
    rta[s] = 0; rtbad[s] = 0; nrt--; rts.freed++;
    return p;
}
static int rt_add(void *p) {                            /* a block of VRAM becomes an empty slot */
    int o = irq_disable();
    unsigned q = 0;
    while (q < RT_MAX && rta[q]) q++;
    if (q < RT_MAX) { rta[q] = (uint32_t)(uintptr_t)p; rto[q] = NOWN; nrt++; }
    irq_restore(o);
    if (q == RT_MAX) pvr_mem_free(p);                    /* a fault's rt_last took the last index in between */
    return q < RT_MAX;
}
extern uint32_t dc_cold_l2_give(uint32_t lo, uint32_t hi) __attribute__((weak));   /* src/mem/dc_cold.c: a code slot that costs little */
static uint32_t vraw_out(uint32_t bytes, int code);
unsigned dc_vm_vraw_grow(uint32_t vram_free) {
    static uint32_t rs0;                                 /* pages that came back (restored, read again) until the last call */
    const uint32_t rs = zs.restored + fs.rereads;
    const int cycle = rs != rs0;
    rs0 = rs;
    use_update();
    lk_step();
    const int spare = dc_cold_l2_spare && play_raw() ? dc_cold_l2_spare(vram_free) : 0x7FFF;   /* slots the code can do without */
    /* The play has asked for more pages since: one back a flip, an empty one first, and straight to the code cache.  Through the free VRAM it did not get
     * there (the cache leaves l2_keep free), so nothing was given back: 0x24 section 1, 8 slots here, 22 there for 33 pages, 13 of them read again and again */
    if (spare < 0 && nrt) {
        const uint32_t ms = rt_rel_ms, u = rt_rel_u;
        const int ok = vraw_out(DC_VM_FRAME, dc_cold_l2_take != NULL) != 0;
        rt_rel_ms = ms; rt_rel_u = u;                    /* (no texture pressure) */
        rts.back += (uint32_t)ok;
        return (unsigned)ok;
    }
    if (!fown || !zn || (rt_rel_ms && !dc_vm_quiet(rt_rel_ms, rt_rel_u, RT_CALM_MS))) return 0;
    unsigned now, want = rt_demand(&now), empty = 0, n = 0, nb = 0;
    for (unsigned q = 0; q < RT_MAX; q++) empty += rta[q] && rto[q] == NOWN && (!rtbad[q] || ++nb > RT_STEP);   /* a slot that took no page is no empty one: counted, it
                                                          * kept new ones from coming.  Past RT_STEP of them they count: if every write fails, the tier must not eat the VRAM */
    if (rtb.on) {                                        /* backoff after a failed malloc */
        if (vram_free < rtb.low) rtb.low = vram_free;
        if (vram_free >= rtb.low + DC_VM_FRAME || ++rtb.calls >= RT_BACKOFF) rtb.on = 0;
    }
    while (!rtb.on && want > empty + n && (int)n < spare && n < RT_STEP && nrt < RT_MAX && vram_free >= DC_VM_VRAW_KEEP + RT_BLK) {
        void *p = DC_PVRMEM_TOP(DC_VM_FRAME);           /* 32-byte aligned; top of VRAM with the other tenants */
        if (!p) { rtb.on = 1; rtb.low = vram_free; rtb.calls = 0; rts.gfail++; break; }
        if (!rt_add(p)) break;
        vram_free -= RT_BLK; n++; rts.grown++;
    }
    /* The code cache fills the VRAM down to less than DC_VM_VRAW_KEEP + a slot, so in play the tier never got one: 20-27 of the 183 frames held
     * refused pages untouched for seconds, no way out, and the pages in use went round in the rest (night 0x4E, first 9 s of play: 50 stores + 40
     * restores per 2 s).  While pages come back, a code slot that costs little (an empty one, a spare copy, a page idle for long) goes to one of them */
    if (cycle && play_raw() && dc_cold_l2_give && spare <= (int)n && (now < RT_STEP ? now : RT_STEP) > empty + n) { dry64 = use64(); dry = 1; }   /* the code needs them all */
    if (cycle && play_raw() && dc_cold_l2_give)
        while ((now < RT_STEP ? now : RT_STEP) > empty + n && (int)n < spare && nrt < RT_MAX) {   /* no more empty ones than the clock fills in a flip */
            void *p = (void *)(uintptr_t)dc_cold_l2_give(0, ~0u);
            if (!p) { dry64 = use64(); dry = 1; }
            if (!p || !rt_add(p)) break;
            dry = 0; n++; rts.taken++;
        }
    if (!n && empty > (play_raw() ? now : want) + RT_SPARE) {                /* spare empty slots: one back to VRAM (the L2 victims, textures) */
        int o = irq_disable();
        unsigned s = rt_victim(0);
        void *p = s < RT_MAX ? rt_take(s) : NULL;
        irq_restore(o);
        if (p) pvr_mem_free(p);
    }
    return n;
}
static uint32_t vraw_out(uint32_t bytes, int code) {   /* code: the blocks go to the code cache as they are, no VRAM is freed */
    uint32_t got = 0;
    for (int kind = 0; kind < 2 && got < bytes; kind++)
        while (got < bytes) {
            int o = irq_disable();
            unsigned s = rt_victim(kind);
            if (s == RT_MAX) { irq_restore(o); break; }
            if (rto[s] != NOWN) {                        /* its page back into a frame (the clock stores nothing raw meanwhile) */
                region_t *r = &reg[rto[s] >> 16];
                rt_hold = 1;
                uint32_t pa = rt_restore(r, rto[s] & 0xFFFFu, 0, 2);
                rt_hold = 0;
                if (!pa) { rts.migfail++; irq_restore(o); return got; }
            }
            void *p = rt_take(s);
            rt_rel_ms = now_ms() | 1u; rt_rel_u = upd_n;
            irq_restore(o);
            if (!code || !dc_cold_l2_take((uint32_t)(uintptr_t)p)) pvr_mem_free(p);
            got += DC_VM_FRAME;
        }
    return got;
}
uint32_t dc_vm_vraw_release(uint32_t bytes) { return vraw_out(bytes, 0); }
/* VRAM zframe of the compressed store back to VRAM (i25, carve; src/mem/dc_zvram.c dc_zvram_release, texture backend,
 * after the raw tier and before L2 code slots): its blocks move to free blocks of the other zframes; a pool frame is
 * added (anon_frame_opt: may store the coldest page) while they lack room. Returns the zframe's VRAM address once it
 * left the store, 0 = none left or no frame (nothing changed but the reaped frames). at != 0: the zvram zframe at that
 * address (dc_zvram_release_run: adjacent zframes for one large request), else the emptiest. */
static uint32_t zv_yield_(uint32_t at) {
    if (!fown) return 0;
    int o = irq_disable();
    uint32_t need = 0, a = 0;
    for (int k = 0; k < 4 && !(a = at ? dc_zr_vyield_at(at, &need) : dc_zr_vyield(&need)) && need; k++) {
        uint32_t f = anon_frame_opt();
        if (!f) break;
        dc_zr_addframe(f);
    }
    if (!a) dc_zr_vabort();
    for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
    irq_restore(o);
    return a;
}
uint32_t dc_vm_zv_yield(void) { return zv_yield_(0); }
uint32_t dc_vm_zv_yield_at(uint32_t a) { return a ? zv_yield_(a) : 0; }
/* Lent VRAM (plan item A; src/mem/dc_cold.c play_watch, thread context). g84 DR: 40-44 RAM zframes while the L2-head
 * slots of the 21 code pages pinned for stage play (1.3 MiB of VRAM) held copies nothing could use until the pins went.
 * lend: such a slot joins the store as a zframe texture pressure never takes (dc_zr_vlend). migrate: RAM zframes move
 * into free VRAM, one dc_zr_compact per IRQ-off step (at most 31 x 2 KiB of block moves), their pool frames back to
 * ANON. reclaim: the lent zframe leaves the store (dc_zr_vtake); its blocks go to free blocks elsewhere, plus free pool
 * frames above the evictor's reserve, never a compress here (no storm at a pause): 0 = no room now, ask again later; the
 * evictor makes the room in idle time (bg_goal). */
static struct { uint32_t lend, migr, take, nroom; } zls;   /* census: lent, zframes migrated, taken back, no room */
int dc_vm_zr_lend(uint32_t a) {
    if (!fown || !a) return 0;
    int o = irq_disable(), ok = dc_zr_vlend(a);
    irq_restore(o);
    zls.lend += ok != 0;
    bg_lent = 0;
    return ok;
}
unsigned dc_vm_zr_migrate(unsigned max) {
    unsigned n = 0;
    if (!fown) return 0;
    while (n < max) {
        int o = irq_disable();
        uint32_t vt, vu = dc_zr_vblocks(&vt);
        int ok = vt - vu >= 16u && !dc_zr_excl() && dc_zr_compact();   /* free VRAM blocks: half a zframe at least */
        if (ok) { for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u; anon_used_update(); }
        irq_restore(o);
        if (!ok) break;
        n++;
    }
    zls.migr += n;
    return n;
}
int dc_vm_zr_reclaim(uint32_t a) {
    if (!fown || !a) return 0;
    int o = irq_disable();
    uint32_t need = 0, got = 0;
    for (int k = 0; k < 4 && !(got = dc_zr_vtake(a, &need)) && need; k++) {
        if (frames_free() <= BG_RESERVE) break;          /* the evictor's reserve stays: no compress for this */
        uint32_t f = anon_frame_raw();
        if (!f) break;
        dc_zr_addframe(f);
    }
    if (!got) { dc_zr_vabort(); zls.nroom++; } else zls.take++;
    bg_lent = dc_zr_vlent() && (!got || bg_lent);
    for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u;
    anon_used_update();
    irq_restore(o);
    return got != 0;
}
void dc_vm_zram_report(void) {
    if (!fown) return;
    uint64_t now = timer_ns_gettime64();
    uint32_t dt_ms = (uint32_t)((now - zs.win_ns) / 1000000u);
    uint32_t pages = zs.pcur + zs.zcur, ratio = zs.bytes ? (uint32_t)((uint64_t)zs.pcur * 65536u * 100u / zs.bytes) : 0;
    uint64_t cpu = zs.cns + zs.rns + zs.dns, wcpu = cpu - zs.win_cpu;
    unsigned nz = 0;
    for (unsigned i = 0; i < zn; i++) if (fown[i] != NOWN && (fref[i] & FR_NZ)) nz++;
    printf("zram: pages %lu (zero %lu, hw %lu) packed %lu KiB in %lu zframes ratio %lu.%02lux; stored %lu restored %lu (%lu/%lu in last %lu ms) refused %lu full %lu;"
           " compress %lu us avg, refused %lu us avg, decompress %lu us avg; cpu %lu ms/s; nz frames %u skips %lu (touched %lu) cleared %lu\n", (unsigned long)pages, (unsigned long)zs.zcur, (unsigned long)zs.hw_pcur,
           (unsigned long)(zs.bytes >> 10), (unsigned long)dc_zr_frames(), (unsigned long)(ratio / 100), (unsigned long)(ratio % 100),
           (unsigned long)zs.stored, (unsigned long)zs.restored, (unsigned long)zs.store_win, (unsigned long)zs.restore_win, (unsigned long)dt_ms,
           (unsigned long)zs.refused, (unsigned long)zs.full,
           (unsigned long)(zs.stored ? zs.cns / 1000 / zs.stored : 0), (unsigned long)(zs.refused ? zs.rns / 1000 / zs.refused : 0),
           (unsigned long)(zs.restored ? zs.dns / 1000 / zs.restored : 0), (unsigned long)(dt_ms ? wcpu / 1000 / dt_ms : 0),
           nz, (unsigned long)zs.nzskip, (unsigned long)zs.nzref, (unsigned long)zs.nzwrite);
    {   /* KOS side: free = unclaimed sbrk space + malloc free bytes (the SE bounce / IOP staging / stacks are in used) */
        struct mallinfo mi = mallinfo();
        uint32_t kfree = (uint32_t)(_arch_mem_top - ((uintptr_t)sbrk(0) | 0x80000000u)) + (uint32_t)mi.fordblks;
        if (!zs.kfree_low || kfree < zs.kfree_low) zs.kfree_low = kfree;
        printf("zram: frames free %lu of %lu (bump %lu, free list %lu, high water %lu used), max fault service: restore %lu us reclaim %lu us; KOS heap free %lu KiB low %lu KiB used %lu KiB\n",
               (unsigned long)((abytes - aused) / DC_VM_FRAME + nafree), (unsigned long)(dc_vm_stats.anon_frames), (unsigned long)((abytes - aused) / DC_VM_FRAME),
               (unsigned long)nafree, (unsigned long)dc_vm_stats.anon_frames_hw, (unsigned long)(zs.max_rest / 1000), (unsigned long)(zs.max_recl / 1000),
               (unsigned long)(kfree >> 10), (unsigned long)(zs.kfree_low >> 10), (unsigned long)(mi.uordblks >> 10));
    }
    zs.restore_win = 0; zs.store_win = 0; zs.win_ns = now; zs.win_cpu = cpu;
}
/* TLB entry for a backed ANON page: 1 MiB when the region's grain is 1 MiB and the whole group lies inside it */
static void anon_load(region_t *r, uint32_t off) {
    uint32_t g = off & ~0xFFFFFu;
    unsigned fi = fref && r->ashift == 16 ? fidx(r->apt[off >> 16]) : 0;
    if (fref && r->ashift == 16) {
        if (fref[fi] & FR_PF) { fref[fi] &= ~FR_PF; pfs.hit++; pf_event(r, off >> 16); }   /* a prefetch saved this fault's restore */
        fref[fi] |= FR_REF;
        bg_mark(fi);
        if (ftrk && ftrk[fi] && (ftrk[fi] >> 16) == (((((uint32_t)(r - reg) << 16) | (off >> 16)) + 1u) & 0xFFFFu)) {   /* touch census */
            if (!lk.on && (uint16_t)(now64() - ftrt[fi]) >= TRK64) {   /* (a look, lk_step, ends all of its own) */
                trk_end(fi, r, off >> 16);
                tlb_flush_dyn();                         /* its 4 KiB entries would overlap the 64 KiB one (UTLB multiple hit) */
            }
        } else if (ftrk) ftrk[fi] = 0;                   /* another owner's stale census */
        if (ftrk && ftrk[fi]) {
            ftrk[fi] |= 1u << ((off >> 12) & 15u);
            ldtlb_d(r->va + (off & ~0xFFFu), r->apt[off >> 16] + (off & 0xF000u), DC_VM_4K, DC_VM_RW, r->cached,
                    !(r->pst && (r->pst[off >> 16] == PST_CLEAN || r->pst[off >> 16] == PST_TEX || (fref[fi] & FR_NZ))));
            return;
        }
    }
    if (r->ashift == 12) ldtlb(r->va + (off & ~0xFFFu), r->apt[off >> 12], DC_VM_4K, DC_VM_RW, r->cached);
    else if (agrain == (1u << 20) && g + (1u << 20) <= r->size && !((r->va + g) & 0xFFFFFu))
        ldtlb(r->va + g, r->apt[g >> 16], DC_VM_1M, DC_VM_RW, r->cached);
    else
        ldtlb_d(r->va + (off & ~0xFFFFu), r->apt[off >> 16], DC_VM_64K, DC_VM_RW, r->cached,
               !(r->pst && (r->pst[off >> 16] == PST_CLEAN || r->pst[off >> 16] == PST_TEX || (fref && (fref[fi] & FR_NZ)))));
}
/* ---- TLB-miss fast path: a resident 64 KiB ANON page is refilled in the exception vector itself ----
 * KOS sends every TLB miss through _irq_save_regs (all GPRs, both FPU banks, control registers saved and restored, ~200
 * instructions), irq_handle_exception, the fault hook chain (dc_mips_rt.c: hw_emulate, dc_vm_owns) and miss() -> find()
 * -> anon_load. Most ANON misses are refills of resident pages (the UTLB has 64 entries, the game touches more 64 KiB
 * pages than that, and every eviction sweep flushes it). dc_vm_vbr is a copy of the KOS vector table whose TLB-miss
 * vector does exactly what miss() + anon_load do for such a page -- atw = awin, fref |= FR_REF, bg_mark, D bit from
 * pst / FR_NZ, LDTLB, dc_vm_stats.miss_anon++ -- in register bank 1 (free in a vector: SR.RB = 1, the thread runs in
 * bank 0) with SR.BL = 1, touching only P1 / P4 addresses, and returns with RTE. Anything else goes to _irq_save_regs
 * exactly as before: another region kind, a non-resident page (restore, SP part, dropped file page), a prefetched frame
 * (FR_PF: the C path counts the hit), a frame under the 4 KiB touch census (ftrk), or vmf.off set (no frame tracking,
 * 1 MiB grain). A fault inside a KOS handler (bank 1 live) cannot happen: handlers touch P1 only (KOS has no nested
 * TLB misses either). */
typedef struct { uint32_t va, size; uint32_t *apt; uint8_t *pst; uint16_t *atw; } vmf_rg_t;
#define VMF_NRG 4u
struct dc_vm_fast {                     /* offsets are used by the vector below */
    uint32_t off;                       /* 0: nonzero = every miss takes the C path */
    uint32_t nrg;                       /* 4 */
    uint32_t poolpa;                    /* 8: apool & 0x1FFFFFFF */
    uint8_t *fref;                      /* 12 */
    uint16_t *awin;                     /* 16 */
    uint32_t ptel;                      /* 20: PTEL bits other than PPN and D (V, SZ 64 KiB, PR RW, C, SH) */
    unsigned *bgv;                      /* 24 */
    volatile uint8_t *bgt;              /* 28 */
    uint32_t *nmiss;                    /* 32: &dc_vm_stats.miss_anon */
    uint32_t *ftrk;                     /* 36 */
    uint32_t hits;                      /* 40: misses served by the vector */
    vmf_rg_t rg[VMF_NRG];               /* 44, 20 bytes each */
};
struct dc_vm_fast dc_vm_fast = { .off = 1 };
_Static_assert(__builtin_offsetof(struct dc_vm_fast, rg) == 44 && sizeof(vmf_rg_t) == 20, "dc_vm_fast layout (vector)");
_Static_assert(PST_CLEAN == 1 && PST_TEX == 3 && FR_REF == 1 && FR_NZ == 2 && FR_PF == 0x80, "dc_vm_fast constants (vector)");
static void vmf_add(const region_t *r) {               /* a 64 KiB ANON region (or alias) the vector serves */
    if (r->kind != K_ANON || r->ashift != 16 || dc_vm_fast.nrg >= VMF_NRG) return;
    vmf_rg_t *g = &dc_vm_fast.rg[dc_vm_fast.nrg];
    g->va = r->va; g->size = r->size; g->apt = r->apt; g->pst = r->pst; g->atw = r->atw;
    dc_vm_fast.poolpa = (uint32_t)(uintptr_t)apool & 0x1FFFFFFFu; dc_vm_fast.fref = fref; dc_vm_fast.awin = &awin;
    dc_vm_fast.ptel = 0x100u | ((uint32_t)(DC_VM_64K & 2) << 6) | ((uint32_t)DC_VM_RW << 5) | ((uint32_t)(DC_VM_64K & 1) << 4) | (1u << 3) | 0x2u;
    dc_vm_fast.bgv = &bg_v; dc_vm_fast.bgt = &bg_touched; dc_vm_fast.nmiss = &dc_vm_stats.miss_anon; dc_vm_fast.ftrk = ftrk;
    int o = irq_disable();
    dc_vm_fast.nrg++;
    dc_vm_fast.off = !fref || agrain != DC_VM_FRAME || !r->cached || r->prot != DC_VM_RW;
    irq_restore(o);
}
/* PAGED regions (.cold code, overlay windows) in the same vector: a UTLB read / instruction-fetch miss on a resident page
 * does exactly what miss() does for it -- fr.ref = 1, fr.ld = tlb_gen, a 64 KiB RO cached entry (D = 1, SH),
 * dc_vm_stats.miss_paged_resident++ -- and returns with RTE (b194p DR: 28 % of the .cold PROF samples sat on function
 * entries and 25 % after call returns, the deferred cost of these refills through _irq_save_regs + the hook chain).
 * A write miss (EXPEVT 0x060: the C path reports it), a page that is not resident (pt NONE: the pager), or an address
 * outside both regions takes the C path as before. Checked after the ANON regions, so their path is unchanged. */
typedef struct { uint32_t va, size; uint16_t *pt; } vmf_pg_t;
#define VMF_NPG 2u
struct dc_vm_fpg {                      /* offsets are used by the vector below */
    uint32_t n;                         /* 0: PAGED regions served */
    uint32_t poolpa;                    /* 4: pool & 0x1FFFFFFF (frame i at poolpa + i * 64 KiB) */
    frame_t *fr;                        /* 8 */
    uint32_t *gen;                      /* 12: &tlb_gen */
    uint32_t *nmiss;                    /* 16: &dc_vm_stats.miss_paged_resident */
    uint32_t ptel;                      /* 20: PTEL bits other than PPN (V, SZ 64 KiB, PR RO, C, D, SH) */
    uint32_t hits;                      /* 24: misses served by the vector */
    vmf_pg_t rg[VMF_NPG];               /* 28, 12 bytes each */
};
struct dc_vm_fpg dc_vm_fpg;
_Static_assert(__builtin_offsetof(struct dc_vm_fpg, rg) == 28 && sizeof(vmf_pg_t) == 12, "dc_vm_fpg layout (vector)");
_Static_assert(sizeof(frame_t) == 12 && __builtin_offsetof(frame_t, ref) == 2 && __builtin_offsetof(frame_t, ld) == 8 && NONE == 0xFFFFu,
               "frame_t / pt layout (vector)");
static void vmf_pool(void) { dc_vm_fpg.poolpa = (uint32_t)(uintptr_t)pool & 0x1FFFFFFFu; dc_vm_fpg.fr = fr; }   /* IRQs off */
static void vmf_add_paged(const region_t *r) {
    if (r->kind != K_PAGED || r->pgsz != DC_VM_64K || r->prot != DC_VM_RO || !r->cached || dc_vm_fpg.n >= VMF_NPG) return;
    vmf_pg_t *g = &dc_vm_fpg.rg[dc_vm_fpg.n];
    int o = irq_disable();
    g->va = r->va; g->size = r->size; g->pt = r->pt;
    vmf_pool(); dc_vm_fpg.gen = &tlb_gen; dc_vm_fpg.nmiss = &dc_vm_stats.miss_paged_resident;
    dc_vm_fpg.ptel = 0x100u | ((uint32_t)(DC_VM_64K & 2) << 6) | ((uint32_t)DC_VM_RO << 5) | ((uint32_t)(DC_VM_64K & 1) << 4) | (1u << 3) | (1u << 2) | 0x2u;
    dc_vm_fpg.n++;
    irq_restore(o);
}
uint32_t dc_vm_paged_vector_hits(void) { return dc_vm_fpg.hits; }
__asm__(
"    .section .text.dc_vm_vbr,\"ax\"\n"
"    .align 5\n"
"    .global _dc_vm_vbr\n"
"_dc_vm_vbr:\n"
"    .org    0x100\n"                    /* general exceptions: as KOS */
"    nop\n"
"    mov.l   .Lvb_save1,r0\n"
"    jmp     @r0\n"
"    mov     #1,r4\n"
"    .align 2\n"
".Lvb_save1:\n"
"    .long   _irq_save_regs\n"
"    .org    0x400\n"                    /* TLB miss */
"    nop\n"
"    mov.l   .Lvb_fast,r2\n"
"    mov.l   .Lvb_tea,r1\n"
"    mov.l   @r1,r1\n"
"    mov     r1,r0\n"
"    shlr16  r0\n"
"    shlr8   r0\n"
"    cmp/eq  #0x40,r0\n"                /* .cold (0x40xxxxxx, no ANON region there): half of the misses, straight to the PAGED regions */
"    bt      .Lvb_go\n"
"    mov.l   @r2,r0\n"
"    tst     r0,r0\n"
"    bt      .Lvb_an\n"
".Lvb_go:\n"
"    bra     .Lvb_pg\n"                    /* ANON fast path off: the PAGED regions still are served */
"    nop\n"
".Lvb_an:\n"
"    mov.l   @(4,r2),r6\n"
"    mov     r2,r3\n"
"    add     #44,r3\n"
".Lvb_rg:\n"
"    tst     r6,r6\n"
"    bf      .Lvb_rg1\n"
"    bra     .Lvb_pg\n"                    /* no ANON region holds va: the PAGED regions */
"    nop\n"
".Lvb_rg1:\n"
"    mov.l   @r3,r4\n"
"    mov     r1,r5\n"
"    sub     r4,r5\n"
"    mov.l   @(4,r3),r4\n"
"    cmp/hs  r4,r5\n"
"    bf      .Lvb_in\n"
"    add     #20,r3\n"
"    bra     .Lvb_rg\n"
"    add     #-1,r6\n"
".Lvb_in:\n"                            /* r1 va, r2 vmf, r3 region, r5 offset */
"    mov     r5,r0\n"
"    shlr16  r0\n"
"    mov     r0,r7\n"                    /* r7 page */
"    shll2   r0\n"
"    mov.l   @(8,r3),r4\n"
"    mov.l   @(r0,r4),r4\n"              /* r4 frame (physical), 0 = not resident */
"    tst     r4,r4\n"
"    bt      .Lvb_slow\n"
"    mov.l   @(8,r2),r0\n"
"    mov     r4,r5\n"
"    sub     r0,r5\n"
"    shlr16  r5\n"                       /* r5 frame index */
"    mov.l   @(36,r2),r6\n"
"    tst     r6,r6\n"
"    bt      .Lvb_nt\n"
"    mov     r5,r0\n"
"    shll2   r0\n"
"    mov.l   @(r0,r6),r0\n"
"    tst     r0,r0\n"
"    bf      .Lvb_slow\n"                /* 4 KiB touch census on this frame */
".Lvb_nt:\n"
"    mov.l   @(12,r2),r6\n"
"    add     r5,r6\n"
"    mov.b   @r6,r0\n"
"    cmp/pz  r0\n"
"    bf      .Lvb_slow\n"                /* FR_PF */
"    or      #1,r0\n"
"    mov.b   r0,@r6\n"                   /* FR_REF; r0 keeps fref for FR_NZ */
"    mov.l   @(24,r2),r6\n"
"    mov.l   @r6,r6\n"
"    cmp/eq  r5,r6\n"
"    bf      .Lvb_nb\n"
"    mov.l   @(28,r2),r6\n"
"    mov     #1,r5\n"
"    mov.b   r5,@r6\n"                   /* bg_mark */
".Lvb_nb:\n"
"    mov.l   @(16,r3),r6\n"
"    tst     r6,r6\n"
"    bt      .Lvb_na\n"
"    mov.l   @(16,r2),r5\n"
"    mov.w   @r5,r5\n"
"    add     r7,r6\n"
"    add     r7,r6\n"
"    mov.w   r5,@r6\n"                   /* atw[page] = awin */
".Lvb_na:\n"
"    mov     #4,r5\n"                    /* D = 1 */
"    mov.l   @(12,r3),r6\n"
"    tst     r6,r6\n"
"    bt      .Lvb_d\n"
"    tst     #2,r0\n"
"    bf      .Lvb_d0\n"                  /* FR_NZ: D = 0 */
"    add     r7,r6\n"
"    mov.b   @r6,r0\n"
"    cmp/eq  #1,r0\n"                    /* PST_CLEAN */
"    bt      .Lvb_d0\n"
"    cmp/eq  #3,r0\n"                    /* PST_TEX */
"    bf      .Lvb_d\n"
".Lvb_d0:\n"
"    mov     #0,r5\n"
".Lvb_d:\n"
"    mov.l   @(20,r2),r6\n"
"    or      r6,r4\n"
"    or      r5,r4\n"                    /* PTEL */
"    mov.l   .Lvb_pteh,r6\n"
"    mov.l   @r6,r0\n"
"    extu.b  r0,r0\n"
"    mov.l   .Lvb_hi,r5\n"
"    and     r5,r1\n"
"    or      r0,r1\n"
"    mov.l   r1,@r6\n"                   /* PTEH: VPN of the 64 KiB page, ASID kept */
"    mov.l   r4,@(4,r6)\n"               /* PTEL */
"    mov     #0,r0\n"
"    mov.l   r0,@(52,r6)\n"              /* PTEA */
"    ldtlb\n"
"    nop\n"
#ifndef DC_NOSTATS
"    mov.l   @(32,r2),r6\n"
"    mov.l   @r6,r0\n"
"    add     #1,r0\n"
"    mov.l   r0,@r6\n"                   /* dc_vm_stats.miss_anon++ */
"    mov.l   @(40,r2),r0\n"
"    add     #1,r0\n"
"    mov.l   r0,@(40,r2)\n"             /* dc_vm_fast.hits++ */
#endif
"    rte\n"
"    nop\n"
".Lvb_slow:\n"
"    mov.l   .Lvb_save2,r0\n"
"    jmp     @r0\n"
"    mov     #2,r4\n"
"    .align 2\n"
".Lvb_save2:\n"
"    .long   _irq_save_regs\n"
".Lvb_fast:\n"
"    .long   _dc_vm_fast\n"
".Lvb_tea:\n"
"    .long   0xFF00000C\n"
".Lvb_pteh:\n"
"    .long   0xFF000000\n"
".Lvb_hi:\n"
"    .long   0xFFFF0000\n"
".Lvb_pg:\n"                            /* PAGED: r1 va */
"    mov.l   .Lvp_expevt,r0\n"
"    mov.l   @r0,r0\n"
"    cmp/eq  #64,r0\n"                   /* 0x040: read / instruction fetch (0x060 write: C path) */
"    bf      .Lvb_slow\n"
"    mov.l   .Lvp_fpg,r2\n"
"    mov.l   @r2,r6\n"                   /* n */
"    mov     r2,r3\n"
"    add     #28,r3\n"
".Lvp_rg:\n"
"    tst     r6,r6\n"
"    bt      .Lvb_slow\n"
"    mov.l   @r3,r4\n"
"    mov     r1,r5\n"
"    sub     r4,r5\n"
"    mov.l   @(4,r3),r4\n"
"    cmp/hs  r4,r5\n"
"    bf      .Lvp_in\n"
"    add     #12,r3\n"
"    bra     .Lvp_rg\n"
"    add     #-1,r6\n"
".Lvp_in:\n"                            /* r2 fpg, r3 region, r5 offset */
"    shlr16  r5\n"
"    mov     r5,r0\n"
"    add     r0,r0\n"
"    mov.l   @(8,r3),r4\n"
"    mov.w   @(r0,r4),r7\n"              /* frame index; NONE (0xFFFF) reads as -1 */
"    cmp/pz  r7\n"
"    bf      .Lvb_slow\n"                /* not resident: the pager */
"    mov     r7,r0\n"
"    shll2   r0\n"
"    mov     r0,r5\n"
"    add     r0,r0\n"
"    add     r5,r0\n"                    /* i * 12 */
"    mov.l   @(8,r2),r4\n"
"    add     r0,r4\n"                    /* &fr[i] */
"    mov     #1,r0\n"
"    mov.b   r0,@(2,r4)\n"               /* ref = 1 */
"    mov.l   @(12,r2),r6\n"
"    mov.l   @r6,r6\n"
"    mov.l   r6,@(8,r4)\n"               /* ld = tlb_gen */
"    mov.l   @(4,r2),r4\n"
"    mov     r7,r0\n"
"    shll16  r0\n"
"    add     r0,r4\n"
"    mov.l   @(20,r2),r6\n"
"    or      r6,r4\n"                    /* PTEL */
"    mov.l   .Lvp_pteh,r6\n"
"    mov.l   @r6,r0\n"
"    extu.b  r0,r0\n"
"    mov.l   .Lvp_hi,r5\n"
"    and     r5,r1\n"
"    or      r0,r1\n"
"    mov.l   r1,@r6\n"                   /* PTEH: VPN of the 64 KiB page, ASID kept */
"    mov.l   r4,@(4,r6)\n"
"    mov     #0,r0\n"
"    mov.l   r0,@(52,r6)\n"              /* PTEA */
"    ldtlb\n"
"    nop\n"
#ifndef DC_NOSTATS
"    mov.l   @(16,r2),r6\n"
"    mov.l   @r6,r0\n"
"    add     #1,r0\n"
"    mov.l   r0,@r6\n"                   /* dc_vm_stats.miss_paged_resident++ */
"    mov.l   @(24,r2),r0\n"
"    add     #1,r0\n"
"    mov.l   r0,@(24,r2)\n"              /* dc_vm_fpg.hits++ */
#endif
"    rte\n"
"    nop\n"
"    .align 2\n"
".Lvp_fpg:\n"
"    .long   _dc_vm_fpg\n"
".Lvp_expevt:\n"
"    .long   0xFF000024\n"
".Lvp_pteh:\n"
"    .long   0xFF000000\n"
".Lvp_hi:\n"
"    .long   0xFFFF0000\n"
"    .org    0x600\n"                    /* interrupts: as KOS */
"    nop\n"
"    mov.l   .Lvb_save3,r0\n"
"    jmp     @r0\n"
"    mov     #3,r4\n"
"    .align 2\n"
".Lvb_save3:\n"
"    .long   _irq_save_regs\n"
"    .previous\n"
);
extern char dc_vm_vbr[];
/* Give back the frames of the backed 64 KiB pages that lie wholly inside [va, va+size) (64 KiB grain regions only;
 * 4 KiB and 1 MiB-grain regions are left alone). The pages read as zero again on their next touch. Caller: the game
 * heap release (src/mem/dc_heaprel.c) for memory the game's allocator holds as free and no allocated block covers.
 * Cache: a frame and every VA page it backs are 64 KiB aligned, so a line of the old mapping has the same operand
 * cache index and physical tag as the P1 zero fill of the next use (movca.l overwrites it; no synonym). */
int dc_vm_anon_release(uint32_t va, uint32_t size) {
    region_t *r = find(va);
    if (!afree || agrain != DC_VM_FRAME || !r || r->kind != K_ANON || r->ashift != 16 || !size) return 0;
    uint32_t lo = (va - r->va + 0xFFFFu) & ~0xFFFFu, hi = va - r->va + size;
    if (hi > r->size || hi < size) hi = r->size;
    hi &= ~0xFFFFu;
    int n = 0, spr = 0, o = irq_disable();
    for (uint32_t off = lo; off < hi; off += DC_VM_FRAME) {
        uint32_t f = r->apt[off >> 16], pg = off >> 16;
        if (!f && !(r->czh && r->czh[pg]) && !(r->fsa && r->fsa[pg]) && !(r->spi && r->spi[pg]) && !(r->rti && r->rti[pg]) && !(r->xwi && r->xwi[pg]))
            continue;                                    /* nothing there: a free in a heap that is nearly empty names all its pages each time */
        xc_unwant(r, off >> 16);
        pev_add(r, off >> 16, PE_RELEASE, 0);
        fforget(r, off >> 16);                           /* free game memory: a DROPPED page reads as zero again */
        if (r->spi && r->spi[off >> 16]) { sp_release(r, off >> 16); spr = 1; zs.dead++; continue; }
        if (r->rti && r->rti[off >> 16]) { rt_free(r->rti[off >> 16] - 1u); zs.dead++; continue; }   /* raw tier: the slot is free */
        if (r->czh && r->czh[off >> 16]) {                /* compressed copy: drop it */
            if (f) zr_unkeep(r, off >> 16);
            else { zr_drop(r->czh[off >> 16]); r->czh[off >> 16] = 0; zs.dead++; continue; }   /* census: a store never restored */
        }
        if (!f) continue;
        r->apt[off >> 16] = 0;
        if (r->pst) r->pst[off >> 16] = PST_NONE;
        if (fown) fown[fidx(f)] = NOWN;
        afree[nafree++] = f | 0x80000000u;
        n++;
    }
    if (spr) { tlb_flush_dyn(); slab_reap(); }           /* their parts' 4 KiB entries */
    if (n) {
        tlb_flush_dyn();
        dc_vm_stats.anon_pages -= n; dc_vm_stats.anon_released += n;
        anon_used_update();
    }
    irq_restore(o);
    return n;
}
int dc_vm_anon_pool(void *p, uint32_t bytes, int grain) {
    uint32_t g = grain == DC_VM_1M ? 1u << 20 : DC_VM_FRAME;
    if (apool || !p || ((uintptr_t)p & (g - 1)) || !bytes || (bytes & (g - 1))) return -1;
    if (g == DC_VM_FRAME && !(afree = malloc((bytes >> 16) * sizeof *afree))) return -1;
    apool = p; abytes = bytes; atop = bytes; aused = 0; agrain = g; ncv = 0; carved = 0;
    dc_vm_stats.anon_frames = bytes >> 16;
    if (g == DC_VM_FRAME && bytes >= 4 * DC_VM_FRAME && (fown = malloc((bytes >> 16) * 4))) {
        zn = bytes >> 16;
        fref = calloc(zn, 1); fpin = calloc(zn, 4); fkh = calloc(zn, 4); fseen = calloc(zn, 2); fks = calloc(zn, 4 * NSUBB); fkt = calloc(zn, 2);
        { uint8_t *pb = calloc(zn, 12); if (pb) { pown = (uint32_t *)(uintptr_t)pb; flr = pown + zn; fjd = (uint16_t *)(uintptr_t)(flr + zn); fprot = (uint8_t *)(fjd + zn); fnzw = fprot + zn; } }
        ftrk = calloc(zn, 4); ftrt = calloc(zn, 2); lkm = calloc(zn, 4);
        if (!ftrk || !ftrt || !lkm) { free(ftrk); free(ftrt); free(lkm); ftrk = NULL; ftrt = NULL; lkm = NULL; }
        if (!fref || !fpin || !fkh || !fseen) { free(fown); free(fref); free(fpin); free(fkh); free(fseen); fown = NULL; fref = NULL; fpin = NULL; fkh = NULL; fseen = NULL; }
        else {
            memset(fown, 0xFF, zn * 4);
            zscratch = (uint8_t *)(uintptr_t)anon_frame_raw();       /* 64 KiB: 32 KiB compress output, the block store
                                                                      * metadata, the dc_vm_peek snapshot lines */
            dc_zr_init(zscratch + DC_ZR_MAXLEN, DC_ZR_META);
            xln = (uint8_t (*)[XL])(void *)(zscratch + DC_ZR_MAXLEN + DC_ZR_META);
            zs.win_ns = timer_ns_gettime64();
            printf("zram: enabled, %u frames tracked, scratch %08lx\n", zn, (unsigned long)(uintptr_t)zscratch);
            static kthread_attr_t at = { .create_detached = true, .stack_size = 6144, .prio = PRIO_DEFAULT, .label = "anonrate" };
            sem_init(&ra_sem, 0); mutex_init(&ra_mtx, MUTEX_TYPE_NORMAL); cond_init(&ra_cv);
            ra_thd = thd_create_ex(&at, anon_rate, NULL);
            static kthread_attr_t ae = { .create_detached = true, .stack_size = 6144, .prio = PRIO_MAX, .label = "anonevict" };
            bg_thd = thd_create_ex(&ae, anon_evict, NULL);
        }
    }
    return 0;
}
/* A block of at least `bytes` (64 KiB multiple, 64 KiB aligned, P1) from the ANON pool, NULL when the pool has no
 * room. First fit among the zone's free blocks, else the zone grows down by whole grains (abytes, the ANON limit,
 * drops). dc_vm_anon_uncarve gives it back; free blocks merge, and a free lowest block returns to ANON. */
/* Loose carve block of n bytes when neither the zone nor a run of free frames has room (dc_vm_anon_carve, IRQs off): the
 * window of n / 64 KiB adjacent frames below the bump pointer that holds only free frames and pages that can be evicted
 * (not zframes, sub frames, carves, DMA-pinned or incompressible pages) and the fewest pages; its pages are compressed
 * (or dropped, file-backed) and the frames leave the free list. Before, a carve gave up when the frame at the bump top
 * was a zframe or pinned ("Out of memory ... diff 40960", no stage music: aica_ast.c loop buffers, stage 0x12).
 * IRQs are let in after every evicted page (*o = the caller's saved state; TLB flushed first), so the section is one
 * page store long, not k: the slot is reserved meanwhile, the window is re-checked at the end and picked again if
 * another thread took one of its frames. */
static int carve_fit(unsigned i, const uint8_t *isfree) {   /* 2 free, 1 evictable, 0 neither */
    if (isfree[i]) return 2;
    if (fown[i] == NOWN || fpinned(i, now_ms())) return 0;
    if ((fref[i] & FR_NZ) && !ffile(i)) return !frec(i) && rt_room() ? 1 : 0;   /* refused: the raw tier, else stuck */
    return 1;
}
static void *carve_evict(uint32_t n, int *o) {
    uint32_t k = n >> 16, nf;
    int slot = -1;
    for (int i = 0; i < NLOOSE && slot < 0; i++) if (!lb[i].size) slot = i;
    if (slot < 0 || !k || k > aused >> 16) return NULL;
    lb[slot].f = 0; lb[slot].size = n;                   /* reserved (f 0 matches no block) */
    uint8_t isfree[256];
    for (int pass = 0; pass < 8; pass++) {
        nf = aused >> 16;
        memset(isfree, 0, sizeof isfree);
        for (uint32_t q = 0; q < nafree; q++) { unsigned i = fidx(afree[q]); if (i < 256) isfree[i] = 1; }
        int best = -1; unsigned bcost = ~0u;
        for (uint32_t s = 0; s + k <= nf && s + k <= 256; s++) {
            unsigned cost = 0, w;
            for (w = 0; w < k; w++) { int c = carve_fit(s + w, isfree); if (!c) break; cost += c == 1; }
            if (w == k && cost < bcost) { bcost = cost; best = (int)s; if (!cost) break; }
        }
        if (best < 0) break;
        int stuck = 0;
        for (uint32_t w = 0; w < k && !stuck; w++) {
            unsigned i = best + w;
            if (isfree[i] || fown[i] == NOWN) continue;
            int rc = fdrop(i, 2) ? 1 : (fref[i] & FR_NZ) && !frec(i) ? rt_store(i) : zr_store(i, 0);
            if (rc < 0) {                                /* no room in the store: reclaim elsewhere, then retry */
                uint32_t x = zr_reclaim();
                if (!x) { stuck = 2; break; }
                afree[nafree++] = x | 0x80000000u;
                rc = fown[i] == NOWN ? 1 : zr_store(i, 0);
            }
            if (rc <= 0) { if (!rc) fref[i] = FR_REF | FR_NZ; stuck = 1; }
            tlb_flush_dyn();                             /* IRQ window: no stale translation of the evicted page */
            irq_restore(*o); *o = irq_disable();
        }
        if (stuck == 2) break;
        tlb_flush_dyn();
        if (stuck) continue;                             /* a page refused / the window changed: pick again */
        memset(isfree, 0, sizeof isfree);
        for (uint32_t q = 0; q < nafree; q++) { unsigned i = fidx(afree[q]); if (i < 256) isfree[i] = 1; }
        uint32_t w;
        for (w = 0; w < k && isfree[best + w]; w++) ;
        if (w < k) continue;                             /* a frame of the window became a zframe: pick again */
        uint32_t lo = (uint32_t)(uintptr_t)apool + ((uint32_t)best << 16), q2 = 0;
        for (uint32_t q = 0; q < nafree; q++) { unsigned i = fidx(afree[q]); if (i < (unsigned)best || i >= best + k) afree[q2++] = afree[q]; }
        nafree = q2;
        lb[slot].f = lo;
        anon_used_update();
        return (void *)(uintptr_t)lo;
    }
    lb[slot].size = 0;
    return NULL;
}
void *dc_vm_anon_carve(uint32_t bytes) {
    if (!apool || !bytes) return NULL;
    uint32_t n = (bytes + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1);
    void *ret = NULL;
    uint32_t got = 0;
    int o = irq_disable();
    for (int i = 0; i < ncv && !ret; i++) {
        if (cv[i].used || cv[i].size < n) continue;
        if (cv[i].size > n && ncv < NCARVE) {           /* split: the upper part stays free */
            for (int k = ncv; k > i + 1; k--) cv[k] = cv[k - 1];
            cv[i + 1].off = cv[i].off + n; cv[i + 1].size = cv[i].size - n; cv[i + 1].used = 0; ncv++;
            cv[i].size = n;
        }
        cv[i].used = 1; ret = apool + cv[i].off; got = cv[i].size;
    }
    if (!ret) {
        uint32_t low = ncv && !cv[0].used ? cv[0].size : 0;   /* a free lowest block grows instead of a new one */
        uint32_t grow = (n - low + agrain - 1) & ~(agrain - 1);
        for (int k = 0; agrain == DC_VM_FRAME && k < (int)nafree && aused + grow > abytes; k++)   /* released frames at the */
            if ((afree[k] & 0x1FFFFFFFu) == (((uint32_t)(uintptr_t)apool + aused - DC_VM_FRAME) & 0x1FFFFFFFu)) {   /* bump top */
                afree[k] = afree[--nafree]; aused -= DC_VM_FRAME; k = -1;   /* go back below the bump pointer */
            }
        if (fown && agrain == DC_VM_FRAME && aused + grow > abytes) {   /* compressed store: free the frames below the bump pointer */
            int moved = 0;
            for (int guard = 0; aused + grow > abytes && aused >= DC_VM_FRAME && guard < 96; guard++) {
                uint32_t tf = (uint32_t)(uintptr_t)apool + aused - DC_VM_FRAME;
                unsigned ti = fidx(tf), k;
                for (k = 0; k < nafree; k++) if ((afree[k] & 0x1FFFFFFFu) == (tf & 0x1FFFFFFFu)) break;
                if (k < nafree) { afree[k] = afree[--nafree]; aused -= DC_VM_FRAME; continue; }
                if (fown[ti] == NOWN || fpinned(ti, now_ms())) break;   /* zframe / sub frame / DMA page */
                if (fdrop(ti, 2)) { moved = 1; continue; }  /* file-backed: dropped, the frame is on the free list */
                int rc = zr_store(ti, 0);
                if (rc < 0) {                                /* no room: another cold page makes a zframe first */
                    uint32_t x = zr_reclaim();
                    if (!x) break;
                    afree[nafree++] = x | 0x80000000u;
                    if (fown[ti] == NOWN) { moved = 1; continue; }   /* the clock took this very frame (free now, or a zframe) */
                    rc = zr_store(ti, 0);
                }
                if (rc <= 0) break;
                moved = 1;
            }
            if (moved) { tlb_flush_dyn(); anon_used_update(); }
        }
        if (aused + grow <= abytes && (low || ncv < NCARVE)) {
            abytes -= grow;
            if (low) { cv[0].off = abytes; cv[0].size = low + grow; }
            else { for (int k = ncv; k > 0; k--) cv[k] = cv[k - 1]; cv[0].off = abytes; cv[0].size = grow; ncv++; }
            if (cv[0].size > n && ncv < NCARVE) {         /* the block takes the top n bytes of cv[0]... */
                for (int k = ncv; k > 1; k--) cv[k] = cv[k - 1];
                cv[1].off = cv[0].off + cv[0].size - n; cv[1].size = n; cv[1].used = 1; ncv++;
                cv[0].size -= n; cv[0].used = 0; ret = apool + cv[1].off; got = n;
            } else { cv[0].used = 1; ret = apool + cv[0].off; got = cv[0].size; }   /* ...or all of it */
        }
    }
    if (!ret && agrain == DC_VM_FRAME && afree && zscratch && nafree && nafree <= LOOSE_SCAN) {
        uint32_t k = n >> 16, m = nafree, *lscan = (uint32_t *)(void *)zscratch;
        int slot = -1;
        for (int i = 0; i < NLOOSE && slot < 0; i++) if (!lb[i].size) slot = i;
        if (slot >= 0 && m >= k) {
            for (uint32_t i = 0; i < m; i++) {            /* insertion sort of the free frames' addresses */
                uint32_t v = afree[i], j = i;
                while (j && lscan[j - 1] > v) { lscan[j] = lscan[j - 1]; j--; }
                lscan[j] = v;
            }
            for (uint32_t i = 0, run = 1; i < m; i++) {
                run = i && lscan[i] == lscan[i - 1] + DC_VM_FRAME ? run + 1 : 1;
                if (run >= k) {
                    uint32_t lo = lscan[i] - (k - 1) * DC_VM_FRAME, w = 0;
                    for (uint32_t q = 0; q < nafree; q++) if (afree[q] < lo || afree[q] >= lo + n) afree[w++] = afree[q];
                    nafree = w;
                    lb[slot].f = lo; lb[slot].size = n;
                    ret = (void *)(uintptr_t)lo; got = n;
                    anon_used_update();
                    break;
                }
            }
        }
    }
    if (!ret && agrain == DC_VM_FRAME && afree && fown)   /* no free run: make one out of evictable pages */
        ret = carve_evict(n, &o), got = ret ? n : 0;
    if (ret) {
        carved += got;
        dc_vm_stats.anon_frames = abytes >> 16;
    }
    irq_restore(o);
    return ret;
}
int dc_vm_anon_uncarve(void *p) {
    for (int i = 0; i < NLOOSE; i++) if (lb[i].size && (uintptr_t)p == lb[i].f) {
        int o = irq_disable();
        for (uint32_t off = 0; off < lb[i].size; off += DC_VM_FRAME) afree[nafree++] = lb[i].f + off;
        carved -= lb[i].size; lb[i].size = 0;
        anon_used_update();
        irq_restore(o);
        return 1;
    }
    if (!apool || (uint8_t *)p < apool || (uint8_t *)p >= apool + atop) return 0;
    uint32_t off = (uint32_t)((uint8_t *)p - apool);
    int o = irq_disable(), i;
    for (i = 0; i < ncv && cv[i].off != off; i++) ;
    if (i == ncv || !cv[i].used) { irq_restore(o); return 0; }
    cv[i].used = 0; carved -= cv[i].size;
    if (i + 1 < ncv && !cv[i + 1].used) {               /* merge with the next block */
        cv[i].size += cv[i + 1].size;
        for (int k = i + 1; k < ncv - 1; k++) cv[k] = cv[k + 1];
        ncv--;
    }
    if (i > 0 && !cv[i - 1].used) {                     /* and with the previous one */
        cv[i - 1].size += cv[i].size;
        for (int k = i; k < ncv - 1; k++) cv[k] = cv[k + 1];
        ncv--;
    }
    if (ncv && !cv[0].used) {                           /* free lowest block: whole grains back to ANON */
        uint32_t back = cv[0].size & ~(agrain - 1);
        abytes += back; cv[0].off += back; cv[0].size -= back;
        if (!cv[0].size) { for (int k = 0; k < ncv - 1; k++) cv[k] = cv[k + 1]; ncv--; }
        dc_vm_stats.anon_frames = abytes >> 16;
    }
    irq_restore(o);
    return 1;
}
/* P0/U0 H'7C000000-H'7FFFFFFF is never TLB-translated (SH-4 OC RAM area): a region there gets no miss, so no backing */
#define VA_OK(va, size) ((va) < 0x7C000000u && (size) <= 0x7C000000u - (va))
int dc_vm_add_anon(uint32_t va, uint32_t size) {
    if (nreg >= NREG || !apool || (va & 0xFFFFu) || !size || (size & 0xFFFFu) || !VA_OK(va, size)) return -1;
    uint32_t *apt = calloc(size >> 16, sizeof *apt);
    if (!apt) return -1;
    uint8_t *pst = agrain == DC_VM_FRAME ? calloc(size >> 16, 1) : NULL;   /* NULL = no tracking (1 MiB grain) */
    uint16_t *czh = agrain == DC_VM_FRAME ? calloc(size >> 16, 2) : NULL;
    uint32_t *fsa = agrain == DC_VM_FRAME && fown ? calloc(size >> 16, 16) : NULL;   /* file records: fsa, fsb, feo, fhs */
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = size; r->kind = K_ANON; r->pgsz = DC_VM_64K; r->prot = DC_VM_RW; r->cached = 1; r->apt = apt; r->pst = pst; r->czh = czh;
    if (fsa && pst) { r->fsa = fsa; r->fsb = fsa + (size >> 16); r->feo = fsa + 2 * (size >> 16); r->fhs = fsa + 3 * (size >> 16); } else free(fsa);
    if (fsa && pst && (r->apc = calloc(size >> 16, 19))) {   /* attribution: apc, anx, atw, ars, aes, fsi; xwi; alu; rti */
        r->anx = r->apc + (size >> 16);
        r->atw = (uint16_t *)(r->anx + (size >> 16)); r->ars = r->atw + (size >> 16); r->aes = r->ars + (size >> 16); r->fsi = (uint8_t *)(r->aes + (size >> 16));
        r->xwi = r->fsi + (size >> 16);
        r->alu = (uint16_t *)(uintptr_t)(r->xwi + (size >> 16));
        r->rti = (uint8_t *)(r->alu + (size >> 16));
        if (dc_prof_dump) r->atm = calloc(size >> 16, 2);
        if ((r->spi = calloc(size >> 16, 4))) { r->spx = r->spi + (size >> 16); r->spl = (uint16_t *)(uintptr_t)(r->spi + 2 * (size >> 16)); }
        r->pev = calloc(size >> 16, PEV_N * 2);
    }
    r->ashift = 16;
    vmf_add(r);
    /* test harness (tools/input/input_engine.c in_anon_pa): reads PS2 data through this live page table */
    printf("vmem: anon table va %08lx size %08lx shift %u apt %08lx\n", (unsigned long)va, (unsigned long)size, 16u,
           (unsigned long)(uintptr_t)apt);
    return nreg++;
}
int dc_vm_add_anon4k(uint32_t va, uint32_t size) {
    if (nreg >= NREG || !apool || agrain != DC_VM_FRAME || (va & 0xFFFu) || !size || (size & 0xFFFu) || !VA_OK(va, size)) return -1;
    uint32_t *apt = calloc(size >> 12, sizeof *apt);
    if (!apt) return -1;
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = size; r->kind = K_ANON; r->pgsz = DC_VM_4K; r->prot = DC_VM_RW; r->cached = 1; r->apt = apt;
    r->ashift = 12;
    /* test harness (tools/input/input_engine.c in_anon_pa): reads PS2 data through this live page table */
    printf("vmem: anon table va %08lx size %08lx shift %u apt %08lx\n", (unsigned long)va, (unsigned long)size, 12u,
           (unsigned long)(uintptr_t)apt);
    return nreg++;
}
int dc_vm_add_alias(uint32_t va, int id) {
    if (nreg >= NREG || id < 0 || id >= nreg || reg[id].kind != K_ANON || (va & ((1u << reg[id].ashift) - 1))
        || !VA_OK(va, reg[id].size)) return -1;
    if (reg[id].ashift == 12 && ((va ^ reg[id].va) & 0x3000u)) return -1;    /* same cache colour */
    if (agrain == (1u << 20) && ((va ^ reg[id].va) & 0xFFFFFu)) return -1;   /* same 1 MiB phase as the region */
    reg[nreg] = reg[id];
    reg[nreg].va = va;
    vmf_add(&reg[nreg]);
    return nreg++;
}
int dc_vm_anon_peek(uint32_t va, uint32_t *pa) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON) return -1;
    uint32_t off = va - r->va, p = r->apt[off >> r->ashift];
    if (!p) return 0;
    if (pa) *pa = p + (off & ((1u << r->ashift) - 1));
    return 1;
}
void dc_vm_anon_report(void) {
    if (!apool) return;
    uint32_t p = dc_vm_stats.anon_pages;
    uint32_t p4 = dc_vm_stats.anon_4k_pages, kib = p * 64 + p4 * 4;
    printf("vmem: anon %lu pages backed (%lu KiB; %lu of them 4 KiB pages) in %lu of %lu frames (grain %lu KiB), dma-backed %lu,"
           " zero fill %lu us (%lu us per 64 KiB); misses: anon %lu (vector %lu) direct %lu paged-resident %lu; carved %lu KiB in %d blocks;"
           " released %lu, frames high water %lu\n",
           (unsigned long)(p + p4), (unsigned long)kib, (unsigned long)p4, (unsigned long)dc_vm_stats.anon_frames_used,
           (unsigned long)dc_vm_stats.anon_frames, (unsigned long)(agrain >> 10), (unsigned long)dc_vm_stats.anon_dma_backed,
           (unsigned long)(dc_vm_stats.anon_zero_ns / 1000), (unsigned long)(kib ? dc_vm_stats.anon_zero_ns / 1000 * 64 / kib : 0),
           (unsigned long)dc_vm_stats.miss_anon, (unsigned long)dc_vm_fast.hits, (unsigned long)dc_vm_stats.miss_direct,
           (unsigned long)dc_vm_stats.miss_paged_resident, (unsigned long)(carved >> 10), ncv,
           (unsigned long)dc_vm_stats.anon_released, (unsigned long)dc_vm_stats.anon_frames_hw);
    dc_vm_zram_report();
    dc_vm_census("report");
}

/* ---- mixed frames (docs/MEMORY_FIT.md 20.12) ----
 * A code page that cycles runs 1.8 of its 16 parts per stay, so a frame given to one page is nearly empty. In stage play, once the stage list is
 * pinned, 4 frames hold 4 KiB parts of any pages that L2 holds: 64 parts instead of 4 pages; outside play up to MX_N (dc_vm_mix: a stage's
 * restart, a load and a menu run 40 pages, a few parts of each). A part keeps bits 12-13 of its address (cache colour), so each frame has 4 places per colour. They are filled in turn; when the colour is full the frame filled longest ago gives up
 * all its parts: one UTLB flush and one CCR.ICI per 4-16 parts, not per page. What is dropped is still in L2, nothing is written. A page has
 * its parts here or a frame of its own (frame_map), never both: SH-4 stops on two UTLB entries for one address. */
#define MX_N 8u
static uint8_t mx_f[MX_N], mx_cnt[4];                     /* their frames (busy 3); places taken per colour in the one being filled */
static uint32_t mx_n, mx_cur, mx_ld[MX_N], mx_own[MX_N][16];   /* mx_own: address of the part, 0 = none; mx_ld as fr[].ld */
static uint32_t mx_solid;                                 /* page that is to get a frame of its own (dc_vm_pin) */
static uint8_t *mx_at(uint32_t va, uint32_t *m) {         /* where the part at va is, NULL = in no mixed frame */
    for (*m = 0; *m < mx_n; ++*m)
        for (uint32_t s = va >> 12 & 3u; s < 16; s += 4) if (mx_own[*m][s] == (va & ~(DC_VM_PART - 1))) return pool + mx_f[*m] * DC_VM_FRAME + s * DC_VM_PART;
    return NULL;
}
static void mx_empty(uint32_t m) {                        /* IRQs masked, as all below */
    memset(mx_own[m], 0, sizeof mx_own[m]);
    if (mx_ld[m] == tlb_gen) tlb_flush_dyn();
}
static void mx_off(void) {
    for (uint32_t m = 0; m < mx_n; m++) { mx_empty(m); fr[mx_f[m]].busy = 0; }
    mx_n = 0;
}
static int mx_page(uint32_t va, int drop) {               /* has the page at va parts here (drop: no longer) */
    int n = 0, fl = 0;
    for (uint32_t m = 0; m < mx_n; m++)
        for (uint32_t s = 0; s < 16; s++) {
            if ((mx_own[m][s] ^ va) >= DC_VM_FRAME) continue;
            n++;
            if (drop) { mx_own[m][s] = 0; fl |= mx_ld[m] == tlb_gen; }
        }
    if (fl) tlb_flush_dyn();
    return n;
}
static uint32_t mx_want;                                  /* how many there are to be (dc_vm_mix) */
static uint8_t mx_lent;                                   /* frame + 1 that dc_vm_frame_take has out of them */
static void mx_add(unsigned i) {                          /* IRQs masked; CCR.ICI comes before its first part (mx_miss) */
    if (!mx_n) { mx_cur = 0; memset(mx_cnt, 4, sizeof mx_cnt); }   /* the first miss begins a frame */
    memset(mx_own[mx_n], 0, sizeof mx_own[0]); mx_ld[mx_n] = 0; fr[i].busy = 3; mx_f[mx_n++] = (uint8_t)i;
}
static int mx_miss(region_t *r, uint32_t va) {            /* TLB-miss exception, the page has no frame: 1 = the part is mapped */
    const uint32_t a = va & ~(DC_VM_PART - 1), c = a >> 12 & 3u, base = a & ~(DC_VM_FRAME - 1);
    uint32_t m;
    if (!mx_n || !r->part) return 0;
    uint8_t *d = mx_at(a, &m);
    if (!d) {
        if (base == mx_solid || r->part(NULL, a, 1)) return 0;
        if (mx_cnt[c] == 4) {
            mx_cur = (mx_cur + 1) % mx_n;
            mx_empty(mx_cur); memset(mx_cnt, 0, sizeof mx_cnt);
            icache_drop();                                /* no translation leads there: nothing of the frame comes back into the I-cache */
        }
        const uint32_t s = c + 4u * mx_cnt[c];
        m = mx_cur; d = pool + mx_f[m] * DC_VM_FRAME + s * DC_VM_PART;
        if (r->part(d - (a - base), a, mx_page(base, 0) ? 0 : 2)) return 0;
        dcache_wback_range((uintptr_t)d, DC_VM_PART);
        mx_own[m][s] = a; mx_cnt[c]++;
    }
    ldtlb(a, (uintptr_t)d & 0x1FFFFFFFu, DC_VM_4K, DC_VM_RO, 1);
    mx_ld[m] = tlb_gen;
    return 1;
}

/* clock replacement; frames being filled by a thread are skipped */
/* second chance, and for two turns of the hand a frame loaded into the UTLB since the last flush also counts as used
 * (it is: and evicting it costs a flush, i.e. a refill of every dynamic translation) */
static unsigned pick_victim(void) {
    for (unsigned spins = 0; spins < 4 * nfr; spins++) {
        unsigned i = hand; frame_t *f = &fr[i];
        hand = (hand + 1) % nfr;
        if (f->busy) continue;
        if (f->region < 0) return i;
        if (f->ref) { f->ref = 0; continue; }
        if (f->ld == tlb_gen && spins < 2 * nfr) continue;
        return i;
    }
    if (!mx_n) return nfr;
    hand = mx_f[0]; mx_off();                             /* every other frame is busy */
    return pick_victim();
}
static void evict(unsigned i) {
    frame_t *f = &fr[i];
    if (f->region < 0) return;
    region_t *r = &reg[f->region];
    r->pt[f->page] = NONE;
    if (f->ld == tlb_gen) { tlb_flush_dyn(); tfs.done++; } else tfs.skip++;   /* no load since the last flush: no translation */
    f->region = -1;
    dc_vm_stats.evictions++;
}
/* the filled frame to memory and out of the I-cache, before it is mapped. The frame is busy and unmapped until
 * frame_map (no translation since its eviction: nothing can fetch or load from it), so a thread fill does this with IRQs
 * on (~50 us of IRQ masking per page-in otherwise: 2048 lines + CCR.ICI) */
static void frame_clean(unsigned i) {
    dcache_wback_range((uintptr_t)(pool + i * DC_VM_FRAME), DC_VM_FRAME);
    icache_drop();
}
static void frame_map(unsigned i, region_t *r, uint32_t page) {
    if (mx_n) mx_page(r->va + page * DC_VM_FRAME, 1);
    fr[i].region = (int16_t)(r - reg); fr[i].page = (uint16_t)page; fr[i].ref = 1; fr[i].busy = 0; fr[i].have = 0xFFFF;
    r->pt[page] = (uint16_t)i;
}
static void frame_publish(unsigned i, region_t *r, uint32_t page) { frame_clean(i); frame_map(i, r, page); }
/* ---- partly filled frames (docs/MEMORY_FIT.md 20.12) ----
 * A code page that cycles through the frames runs 1.8 of its 16 4 KiB parts per stay, and a copy of all 16 out of VRAM costs 2 ms. So a page-in
 * from L2 copies the part that faulted, pt gets PT_PART (the vector takes it for "not resident": the C path), the part gets a 4 KiB entry, and the
 * next part is copied by its own miss, in the exception (sp_fault does the same for ANON). I-cache: CCR.ICI runs when the page gets its frame;
 * from then on nothing can fetch from a part that is not mapped, so a later part only needs its lines written back.
 * SH-4 stops on two UTLB entries for one address: a frame filled up goes to its 64 KiB entry only after a flush since its last load (ld). */
static int pg_has(const region_t *r, uint32_t page, uint32_t va) {
    const uint32_t p = r->pt[page];
    uint32_t m;
    if (p == NONE) return mx_at(va, &m) != NULL;
    return !(p & PT_PART) || (fr[p & ~PT_PART].have >> (va >> 12 & 15u) & 1u);
}
static int part_fill(region_t *r, uint32_t page, unsigned i, uint32_t k) {   /* IRQs masked; 1 = part k is there */
    frame_t *f = &fr[i];
    const uint16_t have = (uint16_t)(f->have | 1u << k);
    if (have == f->have) return 1;
    uint8_t *d = pool + i * DC_VM_FRAME;
    if (!r->part || r->part(d, r->va + page * DC_VM_FRAME + k * DC_VM_PART, have == 0xFFFF)) return 0;
    dcache_wback_range((uintptr_t)(d + k * DC_VM_PART), DC_VM_PART);
    f->have = have;
    return 1;
}
static int part_miss(region_t *r, uint32_t page, uint32_t va) {              /* exception; 0 = the pager */
    const unsigned i = r->pt[page] & ~PT_PART;
    frame_t *f = &fr[i];
    const uint32_t pa = ((uintptr_t)pool + i * DC_VM_FRAME) & 0x1FFFFFFFu, k = va >> 12 & 15u;
    if (!part_fill(r, page, i, k)) return 0;
    if (f->have == 0xFFFF && f->ld != tlb_gen) {
        r->pt[page] = (uint16_t)i;
        ldtlb(r->va + page * DC_VM_FRAME, pa, DC_VM_64K, DC_VM_RO, 1);
    } else ldtlb(va & ~(DC_VM_PART - 1), pa + k * DC_VM_PART, DC_VM_4K, DC_VM_RO, 1);
    f->ref = 1; f->ld = tlb_gen;
    return 1;
}
static void pg_whole(region_t *r, uint32_t page) {      /* a part at a time, IRQs let in between */
    for (uint32_t k = 0; k < 16; k++) {
        int o = irq_disable();
        const uint32_t p = r->pt[page];
        const int go = p != NONE && (p & PT_PART) && part_fill(r, page, p & ~PT_PART, k);
        irq_restore(o);
        if (!go) return;
    }
}
void dc_vm_whole(uint32_t va) {
    region_t *r = find(va);
    if (r && r->kind == K_PAGED) pg_whole(r, (va - r->va) / DC_VM_FRAME);
}
int dc_vm_set_part(uint32_t va, dc_vm_part_fn part) {
    region_t *r = find(va);
    if (!r || r->kind != K_PAGED) return -1;
    r->part = part;
    return 0;
}

int (*dc_vm_fatal_hook)(const dc_vm_fatal_t *f, void *irq_ctx);
dc_vm_fatal_t dc_vm_last_fatal;
static char noblock[4][32];
int dc_vm_noblock_thread(const char *label) {
    for (int i = 0; i < 4; i++)
        if (!noblock[i][0] || !strcmp(noblock[i], label)) { strncpy(noblock[i], label, sizeof noblock[i] - 1); return 0; }
    return -1;
}
static int is_noblock(void) {
    kthread_t *t = thd_current;
    if (!t) return 0;
    for (int i = 0; i < 4 && noblock[i][0]; i++) if (!strcmp(t->label, noblock[i])) return 1;
    return 0;
}
int dc_vm_owns(uint32_t va) { return find(va) != NULL; }
static void pin_put(unsigned i, uint32_t stamp) { if (fpin[i] != PIN_HELD) fpin[i] = stamp; bg_mark(i); }
/* The frames of [pa, pa + n) stay while a transfer into or out of them runs, however long (a drive command has no time limit: spin-up, repeated
 * reads after an error); off: PIN_MS from now on, as any DMA page. For addresses of dc_vm_phys; one holder a frame (the disc reader). */
void dc_vm_hold(uint32_t pa, uint32_t n, int on) {
    const uint32_t lo = (uint32_t)(uintptr_t)apool & 0x1FFFFFFFu;
    if (!fpin || !n) return;
    const int o = irq_disable();
    for (uint32_t f = (pa & 0x1FFFFFFFu) & ~0xFFFFu; f < (pa & 0x1FFFFFFFu) + n; f += DC_VM_FRAME)
        if (f >= lo && (f - lo) >> 16 < zn) { fpin[(f - lo) >> 16] = on ? PIN_HELD : (now_ms() - 1u) | 1u; bg_mark((f - lo) >> 16); }
    irq_restore(o);
}
/* Physical address of va for DMA engines (they bypass the MMU): DIRECT regions always (the UTLB holds only the
 * recently used part of them, so a UTLB scan is not enough), PAGED pages only while resident. *run = bytes physically
 * contiguous from va (to the region end / frame end). 0xFFFFFFFF = no backing. */
uint32_t dc_vm_phys(uint32_t va, uint32_t *run) {
    region_t *r = find(va);
    if (!r) return 0xFFFFFFFFu;
    if (r->kind == K_ANON) {                             /* DMA bypasses the MMU: back an untouched page first */
        uint32_t sh = r->ashift, pg = 1u << sh, off = va - r->va, page = off >> sh, np = r->size >> sh;
        cur_pc = (uint32_t)(uintptr_t)__builtin_return_address(0) | 1u;   /* attribution: DMA / P1 copy path */
        if (r->atw) r->atw[page] = awin;
        int o;
    look:
        if (sh == 16 && fdropped(r, page)) {             /* DMA source/target is a DROPPED file page: re-read it first */
            uint32_t sr; __asm__ volatile("stc sr, %0" : "=r"(sr));
            int blk = can_block(sr);
            if (blk || file_refill(r, page, cur_pc)) {
                dc_vm_stats.fatal++;
                dbglog(DBG_DEAD, "dc_vmem: FATAL dropped file page %08lx for DMA: %s (thread '%s')\n", (unsigned long)va,
                       blk ? "thread cannot block" : "re-read failed", thd_current ? thd_current->label : "?");
                arch_abort();
            }
        }
        o = irq_disable();
        if (sh == 16 && fdropped(r, page)) { irq_restore(o); goto look; }   /* dropped since the look: anon_back would forget the file and give zeros */
        uint32_t had = r->apt[page], pa = anon_back(r, off, 1);
        if (!had && pa) dc_vm_stats.anon_dma_backed++;
        uint32_t stamp = pa && fpin && sh == 16 ? (now_ms() - 1u) | 1u : 0;   /* one clock read for the run (IRQs are off) */
        if (stamp) pin_put(fidx(pa), stamp);   /* DMA / P1 copy: not evictable for PIN_MS
                                                         * (the stamp is never ahead of now_ms(): now | 1 was, for an even now) */
        if (pa && run) {                                 /* extend over following backed, physically adjacent pages */
            uint32_t n = pg - (off & (pg - 1));
            for (uint32_t q = page + 1; q < np && r->apt[q] == pa + (q - page) * pg; q++) {
                n += pg;
                if (stamp) pin_put(fidx(r->apt[q]), stamp);
            }
            *run = n;
        }
        irq_restore(o);
        if (!pa) {
            dc_vm_stats.fatal++;
            dbglog(DBG_DEAD, "dc_vmem: FATAL out of ANON frames (DMA to %08lx, thread '%s')\n", (unsigned long)va,
                   thd_current ? thd_current->label : "?");
            arch_abort();
        }
        return pa + (off & (pg - 1));
    }
    if (r->kind == K_DIRECT) {
        if (run) *run = r->size - (va - r->va);
        return (r->pa + (va - r->va)) & 0x1FFFFFFFu;
    }
    uint32_t page = (va - r->va) / DC_VM_FRAME, off = (va - r->va) % DC_VM_FRAME;
    uint32_t pa = 0xFFFFFFFFu, n = 0;
    const int o = irq_disable();                          /* one look: in between, the page can leave and come back without this part */
    if (pg_has(r, page, va)) {
        const uint16_t p = r->pt[page];
        const uint32_t part = off % DC_VM_PART;
        if (p == NONE) {                                  /* a part in a mixed frame */
            uint32_t m;
            const uint8_t *d = mx_at(va, &m);
            if (d) { pa = ((uintptr_t)d & 0x1FFFFFFFu) + part; n = DC_VM_PART - part; }
        } else {
            pa = (((uintptr_t)pool + (p & ~PT_PART) * DC_VM_FRAME) & 0x1FFFFFFFu) + off;
            n = p & PT_PART ? DC_VM_PART - part : DC_VM_FRAME - off;
        }
    }
    irq_restore(o);
    if (run && n) *run = n;
    return pa;
}
int dc_vm_resident(uint32_t va) {
    region_t *r = find(va);
    return r && r->kind == K_PAGED && pg_has(r, (va - r->va) / DC_VM_FRAME, va);
}
const void *dc_vm_code_at(uint32_t va) {                  /* dc_vmem.h; looks only, so it can run in a fault's report */
    region_t *const r = find(va);
    if (!r || r->kind != K_PAGED) return NULL;
    const uint32_t page = (va - r->va) / DC_VM_FRAME, p = r->pt[page];
    uint32_t m;
    if (p == NONE) return mx_at(va, &m);
    if ((p & PT_PART) && !(fr[p & ~PT_PART].have >> (va >> 12 & 15u) & 1u)) return NULL;
    return pool + (p & ~PT_PART) * DC_VM_FRAME + (va % DC_VM_FRAME & ~(DC_VM_PART - 1u));
}
static void pg_touch(uint32_t va) { (void)*(volatile uint32_t *)(uintptr_t)va; }
/* pinned frame: busy 2 (pick_victim skips busy frames; a thread fill marks its frame busy 1 until frame_publish) */
static uint8_t pin_use[256];                            /* per code frame: dc_vm_pin_sample; a new pin starts high, judged from the next window on */
int dc_vm_pin(uint32_t va, uint32_t size, int on) {
    region_t *r = find(va);
    if (!r || r->kind != K_PAGED || !size) return 0;
    uint32_t p = (va - r->va) / DC_VM_FRAME, e = (va + size - 1 - r->va) / DC_VM_FRAME, np = r->size / DC_VM_FRAME;
    unsigned held = 0;
    if (on) {
        for (unsigned i = 0; i < nfr; i++) held += fr[i].busy == 2;
        if (held + DC_VM_PIN_SPARE >= nfr) return 0;     /* none could be pinned: no copies for nothing */
    }
    if (on) for (uint32_t q = p; q <= e && q < np; q++) {
        if (mx_n && r->part && r->pt[q] == NONE) {        /* out of the mixed frames, into one of its own */
            mx_solid = r->va + q * DC_VM_FRAME;
            int o = irq_disable();
            mx_page(mx_solid, 1);
            irq_restore(o);
            pg_touch(mx_solid);
            mx_solid = 0;
        }
        pg_whole(r, q);
    }   /* a pinned page lends its L2 slot (dc_cold.c l2_lend): the frame must hold all of it */
    int n = 0, o = irq_disable();
    held = 0;
    for (unsigned i = 0; i < nfr; i++) held += fr[i].busy == 2;
    for (; p <= e && p < np; p++) {
        uint16_t i = r->pt[p];
        if (i == NONE) continue;
        i &= (uint16_t)~PT_PART;
        if (on && fr[i].have != 0xFFFF) continue;
        if (on && !fr[i].busy && held + DC_VM_PIN_SPARE < nfr) { fr[i].busy = 2; held++; n++; if (i < sizeof pin_use) pin_use[i] = 255; }
        else if (!on && fr[i].busy == 2) { fr[i].busy = 0; fr[i].ref = 1; n++; }
    }
    irq_restore(o);
    return n;
}
/* A frame of the PAGED pool for work of the caller (dc_cold.c next_keep: a page read ahead into VRAM): its page is unmapped and shown to
 * out() first; until dc_vm_frame_give the clock skips it (busy 1, as a frame being filled). No lock is held in between, so page-ins go on
 * with one frame less. NULL = every frame is busy. Threads only. */
void *dc_vm_frame_take(void (*out)(void *frame)) {
    mutex_lock(&pager_mtx);
    int o = irq_disable();
    unsigned i;
    if (mx_n && mx_n == mx_want && !mx_lent) {           /* one of the mixed frames: with 6 left over the pins, whole pages keep 2 during the read, not 1
                                                           * (code on one page that reads another: each fill would evict the other until the disc is done) */
        mx_empty(mx_n - 1);
        i = mx_f[--mx_n]; mx_lent = (uint8_t)(i + 1);
        if (mx_cur == mx_n) { mx_cur--; memset(mx_cnt, 4, sizeof mx_cnt); }   /* it was the one being filled: the next miss begins another */
        fr[i].busy = 1;
    } else {
        i = pick_victim();
        if (i < nfr) { evict(i); fr[i].busy = 1; }
    }
    irq_restore(o);
    void *f = i < nfr ? pool + i * DC_VM_FRAME : NULL;
    if (f) out(f);
    mutex_unlock(&pager_mtx);
    return f;
}
void dc_vm_frame_give(void *frame) {                      /* holds no page: back to the mixed frames, or the next victim */
    const unsigned i = ((uint8_t *)frame - (uint8_t *)pool) / DC_VM_FRAME;
    int o = irq_disable();
    fr[i].busy = 0;
    if (mx_lent == i + 1) { mx_lent = 0; if (mx_n && mx_n < mx_want) mx_add(i); }
    irq_restore(o);
}
void dc_vm_mix(void (*out)(void *frame), uint32_t want) {
    int o;
    uint32_t pins = 0;
    if (want > MX_N) want = MX_N;
    for (unsigned i = 0; i < nfr; i++) pins += fr[i].busy == 2;
    if (pins + 2 + want > nfr) want = nfr > pins + 2 ? nfr - pins - 2 : 0;   /* two at least for whole pages (from the disc) */
    if (!out || mx_n > want) {
        o = irq_disable();
        if (mx_n) mx_off();
        irq_restore(o);
    }
    mx_want = out ? want : 0;
    for (uint32_t k = 0; k < mx_want && mx_n + (mx_lent != 0) < mx_want; k++) {
        uint8_t *f = dc_vm_frame_take(out);              /* fewer than wanted there: never one of them */
        if (!f) return;
        o = irq_disable();
        mx_add((unsigned)(f - pool) / DC_VM_FRAME);
        irq_restore(o);
    }
}
/* Use of the pinned code frames: a sample every 250 ms (dc_cold.c play_watch) counts the frames whose translation was
 * loaded after one of the last two flushes, i.e. code run in the last few frames (a flush empties the UTLB, every page of
 * the current frame loads again). 8 samples = one window of play_hot. */
void dc_vm_pin_sample(void) {
    int o = irq_disable();
    for (unsigned i = 0; i < nfr && i < sizeof pin_use; i++) if (fr[i].busy == 2 && fr[i].ld + 1 >= tlb_gen && pin_use[i] < 255) pin_use[i]++;
    irq_restore(o);
}
uint32_t dc_vm_tlb_gen(void) { return tlb_gen; }
void dc_vm_pin_window(void) { memset(pin_use, 0, sizeof pin_use); }
uint32_t dc_vm_pin_old(uint32_t gen, unsigned skip) {
    uint32_t va = 0;
    int o = irq_disable();
    for (unsigned i = 0; i < nfr && !va; i++) {
        if (fr[i].busy != 2 || fr[i].region < 0 || fr[i].ld >= gen) continue;
        unsigned k = 0;                                     /* its rank: pinned pages loaded longer ago */
        for (unsigned j = 0; j < nfr; j++) k += fr[j].busy == 2 && fr[j].region >= 0 && (fr[j].ld < fr[i].ld || (fr[j].ld == fr[i].ld && j < i));
        if (k == skip) va = reg[fr[i].region].va + fr[i].page * DC_VM_FRAME;
    }
    irq_restore(o);
    return va;
}
uint32_t dc_vm_pin_cool(unsigned max, unsigned skip) {
    uint32_t va = 0;
    int o = irq_disable();
    for (unsigned u = 0; u <= max && !va; u++)
        for (unsigned i = 0; i < nfr && i < sizeof pin_use && !va; i++) {
            if (fr[i].busy != 2 || fr[i].region < 0 || pin_use[i] != u) continue;
            if (skip) { skip--; continue; }
            va = reg[fr[i].region].va + fr[i].page * DC_VM_FRAME;
        }
    irq_restore(o);
    return va;
}

/* Unserviceable fault: report and stop (or let a test hook repair the context). Returns 1 if the hook repaired it
 * (the caller returns from the exception), never returns otherwise. */
void dc_vm_census(const char *tag);
void dc_vm_zram_report(void);
extern void dc_hw_fatal(const char *why, uint32_t addr) __attribute__((weak));   /* dc_hwwatch.c: on-screen report */
static int fatal_r(int reason, const char *why, uint32_t va, irq_context_t *ctx) {
    dc_vm_stats.fatal++;
    DC_CRUMB(CR_ABORT, va, ctx->pc);
    dc_vm_fatal_t *f = &dc_vm_last_fatal;
    f->reason = reason; f->why = why; f->va = va; f->page = va & ~(DC_VM_FRAME - 1);
    f->pc = ctx->pc; f->pr = ctx->pr; f->sr = ctx->sr;
    f->thread = thd_current ? thd_current->label : "?";
    if (dc_vm_fatal_hook && dc_vm_fatal_hook(f, ctx)) return 1;
    if (dc_hw_fatal) dc_hw_fatal(why, va);               /* before the dump: dbglog can block on the stdout lock */
    if (reason == DC_VM_F_NOFRAME) { dc_vm_zram_report(); dc_vm_census("fatal"); }
    for (int k = 0; k < 16; k++) {                       /* registers pointing into 64 KiB ANON pages: page state */
        region_t *q = find(ctx->r[k]);
        if (!q || q->kind != K_ANON || q->ashift != 16) continue;
        uint32_t pg = (ctx->r[k] - q->va) >> 16;
        dbglog(DBG_DEAD, "dc_vmem: r%d %08lx: page apt %08lx pst %u czh %u file %08lx/%08lx+%lx hash %08lx now %08lx |", k, (unsigned long)ctx->r[k],
               (unsigned long)q->apt[pg], q->pst ? q->pst[pg] : 9u, q->czh ? q->czh[pg] : 0u, q->fsa ? (unsigned long)q->fsa[pg] : 0ul,
               q->fsb ? (unsigned long)q->fsb[pg] : 0ul, q->feo ? (unsigned long)q->feo[pg] : 0ul, q->fhs ? (unsigned long)q->fhs[pg] : 0ul,
               q->apt[pg] ? (unsigned long)fhash(q->apt[pg] | 0x80000000u) : 0ul);
        if (q->apt[pg]) {                                /* words around the address (P1) */
            uint32_t a = ((ctx->r[k] - q->va) & 0xFFFCu) & ~0x1Fu;
            for (uint32_t w = 0; w < 16 && a + w * 4 < DC_VM_FRAME; w++) dbglog(DBG_DEAD, " %08lx", (unsigned long)*(volatile uint32_t *)(uintptr_t)((q->apt[pg] | 0x80000000u) + a + w * 4));
        }
        dbglog(DBG_DEAD, "\n");
        if (q->pev) {                                    /* its last transitions, oldest first: letter[part] @ seconds mod 256 */
            const uint16_t *h = q->pev + pg * PEV_N;
            dbglog(DBG_DEAD, "dc_vmem: r%d page history (Z zero-fill S store C clean P patch N refused R restore p part W part back F part freed L flat E SP release V/v raw D drop d re-read X release B evictor M raw back x dead):", k);
            for (unsigned j = 0; j < PEV_N - 1u; j++) {
                uint16_t e = h[(h[PEV_N - 1] + j) % (PEV_N - 1u)];
                unsigned ev = e >> 11, x = e >> 8 & 7u;
                if (!ev) continue;
                dbglog(DBG_DEAD, " %c%u@%u", ev < sizeof pe_c - 1 ? pe_c[ev] : '?', (ev == PE_SPPART8 || ev == PE_SPWB8 || ev == PE_SPFREE8) ? x + 8u : x, e & 0xFFu);
            }
            dbglog(DBG_DEAD, " (now %lu)\n", (unsigned long)((timer_ms_gettime64() >> 10) & 0xFFu));
        }
    }
    dbglog(DBG_DEAD, "dc_vmem: file events (%lu, oldest first):", (unsigned long)fevn);
    for (uint32_t k = fevn > 64 ? fevn - 64 : 0; k < fevn; k++) dbglog(DBG_DEAD, " %08lx", (unsigned long)fev[k & 63]);
    dbglog(DBG_DEAD, "\n");
    dbglog(DBG_DEAD, "dc_vmem: FATAL %s: va %08lx page %08lx pc %08lx pr %08lx sr %08lx thread '%s'\n", why,
           (unsigned long)va, (unsigned long)f->page, (unsigned long)ctx->pc, (unsigned long)ctx->pr,
           (unsigned long)ctx->sr, f->thread);
    dbglog(DBG_DEAD, "dc_vmem: pageins sync %lu thread %lu, evictions %lu, resident reloads %lu\n",
           (unsigned long)dc_vm_stats.pageins_sync, (unsigned long)dc_vm_stats.pageins_thread,
           (unsigned long)dc_vm_stats.evictions, (unsigned long)dc_vm_stats.miss_paged_resident);
    arch_abort();
    return 0;
}
static void fatal(const char *why, uint32_t va, irq_context_t *ctx) { fatal_r(DC_VM_F_FILL, why, va, ctx); }

/* thread context: page-in that may block, then resume the original context through a trap */
volatile uint32_t dc_vm_fault_va;       /* faulting address of the thread fill in progress (dc_cold: "cold: pi" lines) */
static void pager_entry(fault_t *f) {
    DC_CRUMB(CR_PAGER, f->va, 0x1);
    region_t *r = &reg[f->region];
    uint32_t page = (f->va - r->va) / DC_VM_FRAME;
    tcg_t tg; tcg_save(&tg);
    mutex_lock(&pager_mtx);
    dc_vm_fault_va = f->va;
    for (;;) {
        int o = irq_disable();
        if (pg_has(r, page, f->va)) { irq_restore(o); break; }
        unsigned i = r->pt[page] == NONE ? pick_victim() : r->pt[page] & ~PT_PART;   /* partly there and L2 lost the rest: again, into its frame */
        if (i < nfr) { evict(i); fr[i].busy = 1; }
        irq_restore(o);
        if (i >= nfr) fatal_r(DC_VM_F_NOFRAME, "no frame for thread fill", f->va, &f->ctx);
        uint64_t t0 = DC_STAT_NS();
        const int rc = r->thread_fill(pool + i * DC_VM_FRAME, r->va + page * DC_VM_FRAME, DC_VM_FRAME, r->arg);
        if (rc && rc != DC_VM_FILL_PART) fatal("thread fill failed", f->va, &f->ctx);
        dc_vm_stats.thread_fill_ns += DC_STAT_NS() - t0;
        DC_CRUMB(CR_PAGER, f->va, 0x2);
        const uint32_t k = f->va >> 12 & 15u;
        if (rc) { dcache_wback_range((uintptr_t)(pool + i * DC_VM_FRAME + k * DC_VM_PART), DC_VM_PART); icache_drop(); }
        else frame_clean(i);
        DC_CRUMB(CR_PAGER, f->va, 0x3);
        o = irq_disable();
        if (rc && r->part(NULL, r->va + page * DC_VM_FRAME, 0)) { fr[i].busy = 0; irq_restore(o); continue; }   /* L2 lost the page meanwhile: whole, from the disc */
        frame_map(i, r, page);
        if (rc) { fr[i].have = (uint16_t)(1u << k); r->pt[page] = (uint16_t)(i | PT_PART); }
        dc_vm_stats.pageins_thread++;
        irq_restore(o);
    }
    mutex_unlock(&pager_mtx);
    tcg_restore(&tg);
    register fault_t *a4 __asm__("r4") = f;
    __asm__ volatile("trapa %1" :: "r"(a4), "i"(VM_RESUME_TRAP) : "memory");
    for (;;) ;
}
/* ---- re-read of a DROPPED file page (thread context, may block) ----
 * Frames: the page's frame plus up to two scratch frames for the reader (window + inflate context, compressed input),
 * taken from the pool for the re-read only and given back at once. anon_frame squeezes the caches and CLEAN file pages
 * when the clock finds nothing; when the three are still short (pins, the evictor's in-flight frame) they go back and
 * the re-read waits RF_WAIT_MS at most (one DMA pin period), 10 ms at a time, unlocked. A reader error is retried once with the same frames. The publish re-checks the record: a page released
 * or rewritten (dc_vm_note_write) meanwhile keeps its new state and the frame goes back. A DELTA-DROPPED page gets its
 * changed sub-blocks back from the compressed store (IRQs off, with the publish) and must then hash to what it was when
 * dropped. 0 = page backed (or no longer DROPPED), -1 = read failed / no frame. */
#define RF_WAIT_MS (PIN_MS + 500u)             /* past one DMA pin period: pinned frames are evictable again */
static uint64_t rf_us;                         /* time in file_refill, lock wait included (dc_vm_slow_us) */
void dc_vm_slow_us(uint32_t v[3]) {            /* totals for the "slow:" line (src/prof/dc_hud.c) */
    v[0] = (uint32_t)((zs.cns + zs.rns + zs.dns) / 1000u); v[1] = (uint32_t)rf_us; v[2] = ad.ms * 1000u;
}
static int file_refill_(region_t *r, uint32_t pg, uint32_t pc);
static int file_refill(region_t *r, uint32_t pg, uint32_t pc) {
    uint64_t t0 = timer_us_gettime64();
    int rc = file_refill_(r, pg, pc);
    rf_us += timer_us_gettime64() - t0;
    return rc;
}
/* ---- reading on (hw-spike 2026-12-23) ----
 * Pages dropped together come back together: after a re-read from the disc in play the drive stands where the entry's next page begins,
 * and a fault on that page a moment later cost a seek of its own (70-200 ms). The re-read leaves its two temp frames, with the sectors
 * it read last, to the anon thread (ra_pass), which reads on into a VRAM slot nobody needs while nobody else wants the drive
 * (dc_disc_read_on), page after page while the next one is dropped too. A fault that comes first takes the frames back; one on
 * the page being read waits for it.
 * A stage with a list of the pages its plays ask for (dc_fileorder.h): in the entry only pages of the list, then the list in its order, from the
 * page asked for last on, with seeks. The lists know only the first half minute of a stage: when nothing of the list is left to read, a run goes
 * on in the entry after the game's own re-read all the same, RA_MORE pages at most. That needs no re-read before it: from the play start (the countdown) on, whenever pages of the list are
 * neither in RAM nor in VRAM, the evictor's reserve of free frames is whole and a VRAM slot costs nothing. */
extern int adxf_dc_refill_on(void *dst, uint32_t sa, uint32_t sb, uint32_t eoff, void *t1, void *t2, int seek) __attribute__((weak));   /* src/platform/cri_adxf_dc.c */
extern int dc_cold_file_ahead(uint32_t sa, uint32_t eo, const void *src) __attribute__((weak));   /* src/mem/dc_cold.c */
/* The idle drive has two readers: the sweep that fetches code pages (dc_cold.c) and this one. Code goes first and keeps the drive until it is done: no
 * page is begun here while dc_cold_code_due(), and the sweep begins only when dc_vm_ahead_on() is 0. Each sets its own mark before it looks at the other's. */
extern int dc_cold_code_due(void) __attribute__((weak));   /* src/mem/dc_cold.c: code pages the sweep still wants */
int dc_vm_ahead_on(void) { return ra.on != 0; }
static inline int code_due(void) { return dc_cold_code_due && dc_cold_code_due(); }
static void ra_set(uint32_t on, uint32_t sa, uint32_t eo) {
    mutex_lock(&ra_mtx);
    ra.on = on; ra.sa = sa; ra.eo = eo; dc_vm_ahead_asked = 0;
    thd_set_prio(ra_thd, PRIO_MAX);                      /* a fault that waited had raised it */
    if (!on) cond_broadcast(&ra_cv);
    mutex_unlock(&ra_mtx);
}
static int ra_next(const region_t *r, uint32_t pg) {     /* page pg + 1 is the file's next and dropped (IRQs off) */
    return r->kind == K_ANON && r->fsa && pg + 1 < r->size >> 16 && r->fsa[pg] && r->fsa[pg + 1] == r->fsa[pg] && r->fsb[pg + 1] == r->fsb[pg]
           && r->feo[pg + 1] == r->feo[pg] + DC_VM_FRAME && fdropped(r, pg + 1);
}
static int fl_page(uint32_t sa, uint32_t off, int i, region_t **rp, uint32_t *pp) {   /* where page i of the list is */
    static struct { uint8_t r; uint16_t pg; } at[FO_MAX];   /* where it was last */
#define FL_IS(r, pg) ((r)->fsa[pg] == sa && (r)->feo[pg] - off + 0x7FFFu < 0xFFFFu)
    region_t *r = &reg[at[i].r];
    uint32_t pg = at[i].pg;
    if (!(at[i].r < nreg && r->kind == K_ANON && r->fsa && pg < r->size >> 16 && FL_IS(r, pg))) {
        int k = 0;
        for (r = 0; k < nreg && !r; k++) {
            region_t *q = &reg[k];
            if (q->kind != K_ANON || !q->fsa) continue;
            for (pg = 0; pg < q->size >> 16 && !FL_IS(q, pg); pg++) ;
            if (pg < q->size >> 16) { r = q; at[i].r = (uint8_t)k; at[i].pg = (uint16_t)pg; }
        }
        if (!r) return 0;                                /* not loaded, or written over since */
    }
#undef FL_IS
    *rp = r; *pp = pg;
    return 1;
}
static int fl_next(region_t **rp, uint32_t *pp) {        /* the next page of the list to read: its place, -1 = none */
    uint32_t sa, off;
    for (uint32_t k = 0; ; k++) {
        const int i = dc_fo_next(k, &sa, &off);
        if (i < 0) return -1;
        if (fl_page(sa, off, i, rp, pp) && fdropped(*rp, *pp) && !back_held(*rp, *pp)) return i;
    }
}
static int fl_due(void) {                                /* anon thread: is there one, with frames to spare */
    region_t *r; uint32_t pg;
    return adxf_dc_refill_on && dc_cold_file_ahead && dc_cold_playing && dc_cold_playing() && fo_count() && !code_due() && frames_free() >= BG_RESERVE && fl_next(&r, &pg) >= 0;
}
static int ra_give(void) {                               /* the frames left, back to the pool (IRQs off): 1 = there were some */
    if (!ra.t1) return 0;
    afree[nafree++] = ra.t1 | 0x80000000u; afree[nafree++] = ra.t2 | 0x80000000u;
    ra.t1 = ra.t2 = 0;
    return 1;
}
/* A run takes only the time nobody else wants, as anon_evict: KOS gives a READY thread a turn at every tick whatever its priority, so it
 * also looks before each piece of work (2 KiB of input, ~0.3 ms). Not while the game waits for this very page. 1 = the run ends */
int dc_vm_ahead_pause(void) {
    for (;;) {
        if (dc_vm_ahead_stop) return 1;
        if (dc_vm_ahead_asked) return 0;
        int o = irq_disable(), busy = thd_each(ready_cb, NULL);
        irq_restore(o);
        if (!busy) return 0;
        thd_sleep(2);
    }
}
#define RA_MORE 4                       /* 42 plays of 24 Dec, first 35 s: of 137 pages first asked for after 5 s the one, two, four after an earlier ask were 23, 33, 39 */
static void ra_pass(void) {                              /* anon thread */
    region_t *lr = 0;
    uint32_t lp = 0;
    int i = fl_due() ? fl_next(&lr, &lp) : -1, fresh = 0, more = RA_MORE;
    thd_set_prio(ra_thd, PRIO_MAX);
    int o = irq_disable();
    dc_vm_ahead_stop = 0;                                /* what was asked before these frames were left does not count */
    region_t *r = ra.r;
    uint32_t pg = ra.pg, t1 = ra.t1, t2 = ra.t2, f = 0;
    ra.t1 = ra.t2 = 0;
    if (!t1 && i >= 0 && frames_free() >= BG_RESERVE) {  /* nothing was re-read: frames of its own */
        f = anon_frame_raw(); t1 = f ? anon_frame_raw() : 0; t2 = t1 ? anon_frame_raw() : 0;
        if (!t2) { if (t1) afree[nafree++] = t1 | 0x80000000u; t1 = 0; }
        else { fown[fidx(t1)] = fown[fidx(t2)] = NOWN; fresh = 1; }
        r = 0;
    }
    while (t1 && !dc_vm_ahead_stop) {
        int seek = 0;
        i = -1;
        const int next = r && ra_next(r, pg);
        if (next && (!fo_count() || (dc_fo_left(i = fo_find(r->fsa[pg + 1], r->feo[pg + 1])) && !back_held(r, pg + 1)))) pg++;
        else {
            const int on = next && more && i < 0 && !back_held(r, pg + 1);   /* not a page of the list */
            irq_restore(o);
            i = dc_cold_playing() ? fl_next(&lr, &lp) : -1;
            o = irq_disable();
            if (i >= 0 && fdropped(lr, lp)) { r = lr; pg = lp; seek = fresh ? 2 : 1; more = 0; }
            else if (i < 0 && on && dc_cold_playing() && ra_next(r, pg)) { pg++; more--; }   /* nothing of the list is left to read */
            else break;
        }
        const uint32_t sa = r->fsa[pg], sb = r->fsb[pg], eo = r->feo[pg], h = r->fhs[pg];
        if (!f && frames_free() > 1) f = anon_frame_raw();   /* no page leaves its frame for this */
        if (!f) break;
        fown[fidx(f)] = NOWN;
        anon_used_update();
        irq_restore(o);
        int rc = -1;
        if (dc_cold_file_ahead(sa, eo, NULL)) {
            ra_set(1, sa, eo);
            if (code_due()) { ra_set(0, 0, 0); o = irq_disable(); break; }   /* the page was not tried */
            rc = adxf_dc_refill_on((void *)(uintptr_t)f, sa, sb, eo, (void *)(uintptr_t)t1, (void *)(uintptr_t)t2, seek);
            fresh = 0;
            const int busy = rc > 0;                     /* the game re-reads now: the run ends, the page was not tried */
            if (rc || dc_vm_ahead_pause() || fhash(f) != h) { rc = -1; ra.stop++; }
            else if (dc_cold_file_ahead(sa, eo, (const void *)(uintptr_t)f)) ra.n++;
            else if (dc_vm_ahead_asked) dc_cold_file_put(sa, eo, (const void *)(uintptr_t)f);   /* the slot went meanwhile: the game's page, by its rank */
            else rc = -1;
            if (i >= 0 && !busy && (!rc || !dc_vm_ahead_stop)) dc_fo_tried(i, !rc);   /* not given up for the game's own reads */
            ra_set(0, 0, 0);
        }
        o = irq_disable();
        if (rc) break;
    }
    if (f) afree[nafree++] = f | 0x80000000u;
    if (t1) { afree[nafree++] = t1 | 0x80000000u; afree[nafree++] = t2 | 0x80000000u; }
    anon_used_update();
    irq_restore(o);
    thd_set_prio(ra_thd, PRIO_DEFAULT);
}
static int file_refill_(region_t *r, uint32_t pg, uint32_t pc) {
    int rc = 0;
    tcg_t tg; tcg_save(&tg);                             /* before the first native wait or unlock: another EE thread may run there */
    if (ra.on) {                                         /* this page is being read ahead: its end is nearer than that of a new read */
        const uint32_t sa = r->fsa[pg], eo = r->feo[pg];
        mutex_lock(&ra_mtx);
        while (ra.on && ra.sa == sa && ra.eo == eo) {
            if (!dc_vm_ahead_asked) ra.wait++;
            dc_vm_ahead_asked = 1;
            thd_set_prio(ra_thd, PRIO_DEFAULT - 1);      /* no pauses now, and before the other game threads */
            cond_wait(&ra_cv, &ra_mtx);
        }
        mutex_unlock(&ra_mtx);
    }
    mutex_lock(&refill_mtx);
    uint32_t f, t1, t2, waited = 0;
    int o, one, disc = 0, own;                           /* own: 1 = the page itself (own_held); one: VRAM holds the bytes, no temp frames (a third frame pushed another page out) */
again:
    waited = 0;
    for (;;) {
        o = irq_disable();
        ra_give();
        if (!fdropped(r, pg)) { anon_used_update(); irq_restore(o); mutex_unlock(&refill_mtx); tcg_restore(&tg); return 0; }
        one = !disc && dc_cold_file_get && base_held(r, pg, -1) && !(r->czh && r->czh[pg] && (sdm[r->fsi[pg] - 1u] & SDM_AD));   /* an AD is inflated into t2 */
        own = !disc && !one && dc_cold_file_get && raw_delta(r, pg) && own_held(r, pg, -1);
        one |= own;
        f = anon_frame(); t1 = f && !one ? anon_frame() : 0; t2 = t1 ? anon_frame() : 0;
        if (t2 || (one && f) || waited >= RF_WAIT_MS) break;
        if (t1) afree[nafree++] = t1 | 0x80000000u;      /* short: back to the pool while this thread waits */
        if (f) afree[nafree++] = f | 0x80000000u;
        dc_vm_ahead_stop = 1;                            /* a run holds three frames */
        irq_restore(o);
        mutex_unlock(&refill_mtx);
        thd_sleep(10); waited += 10; fs.rr_wait++;
        mutex_lock(&refill_mtx);
    }
    uint32_t sa = r->fsa[pg], sb = r->fsb[pg], eo = r->feo[pg];
    if (dc_fo_asked && !disc) dc_fo_asked(sa, eo);
    uint16_t dh = r->czh ? r->czh[pg] : 0;              /* DELTA-DROPPED: the changed sub-blocks */
    const uint32_t want = own ? sdh[r->fsi[pg] - 1u] : r->fhs[pg];
    if (f) fown[fidx(f)] = NOWN;
    if (t1) fown[fidx(t1)] = NOWN;
    if (t2) fown[fidx(t2)] = NOWN;
    anon_used_update();
    irq_restore(o);
    uint64_t t0 = timer_ns_gettime64();
    uint32_t hv = 0;                                     /* hash of what came */
    int vr = 0;                                          /* from VRAM (the hash of the read confirms it), no disc */
    if (!t2 && !(one && f)) rc = -1;
    else if (!disc && dc_cold_file_get && !dc_cold_file_get(sa, eo + (uint32_t)own, (void *)(uintptr_t)f, 1) && (hv = fhash(f)) == want) { vr = 1; fs.vrr++; fs.own += (uint32_t)own; }
    else if (one) {                                      /* the slot went meanwhile, or its copy was bad: from the disc */
        o = irq_disable();
        afree[nafree++] = f | 0x80000000u;
        anon_used_update();
        irq_restore(o);
        disc = 1;
        goto again;
    } else {
        if (dc_cold_file_missed) dc_cold_file_missed(sa, eo);
        /* A page that is not what the first read brought is read again. The same other bytes twice in a row: the disc is right and the page's
         * record was wrong (a store before dc_vm_note_file): taken, and counted below. Else it is never used. */
        uint32_t last = want;
        for (unsigned tr = 0; tr < 6; tr++) {
            if (!(rc = refill_fn((void *)(uintptr_t)f, sa, sb, eo, (void *)(uintptr_t)t1, (void *)(uintptr_t)t2))) {
                hv = fhash(f);
                if (hv == want) break;
                if (tr && hv == last) { dc_perf_gd[2]--; break; }   /* (its first read was counted as wrong) */
                last = hv;
            } else last = want;
            fs.rr_retry++; dc_perf_gd[2]++;
            dbglog(DBG_ERROR, "dc_vmem: re-read of page %08lx %s (file %08lx/%08lx+%lx), read %u\n", (unsigned long)(r->va + (pg << 16)), rc ? "failed" : "is wrong",
                   (unsigned long)sa, (unsigned long)sb, (unsigned long)eo, tr + 1);
            rc = -1;
        }
    }
    if (!rc && !vr && hv == r->fhs[pg] && dc_cold_file_put) dc_cold_file_put(sa, eo, (const void *)(uintptr_t)f);   /* it came back once */
    if (!rc) dcache_wback_range(f, DC_VM_FRAME);          /* DMA readers of the page (dc_dma wbacks too) */
    int on = !rc && !vr && adxf_dc_refill_on && dc_cold_file_ahead && dc_cold_playing && dc_cold_playing()
             && (fo_count() || dc_cold_file_ahead(sa, eo + DC_VM_FRAME, NULL));
    uint64_t d = timer_ns_gettime64() - t0;
    o = irq_disable();
    if (!rc && fdropped(r, pg) && r->fsa[pg] == sa && r->feo[pg] == eo && (r->czh ? r->czh[pg] : 0) == dh) {
        int bad = hv != want;                            /* the re-read differs from what the read wrote: loader/format bug */
        if (dh) {                                        /* delta: the sub-blocks stored to since the read, or the AD */
            unsigned slot = r->fsi[pg] - 1u;
            uint32_t m = sdm[slot], q = 0;
            if (m & SDM_AD) {                            /* page = file + AD, word by word (t2: the inflated AD; t1 keeps the sectors for ra_pass) */
                uint32_t *pw = (uint32_t *)(uintptr_t)f;
                const uint32_t *dw = (const uint32_t *)(uintptr_t)t2;
                int zb;
                const uint8_t *zp = dc_zr_data(dh, zscratch, &zb);
                if (!zb) dc_lz_decompress(zp, dc_zr_len(dh), (uint8_t *)(uintptr_t)t2);
                else dc_lz_decompress_bad(zp, dc_zr_len(dh), (uint8_t *)(uintptr_t)t2, DC_VM_FRAME);
                for (unsigned k = 0; k < DC_VM_FRAME / 4; k++) pw[k] += dw[k];
                zs.dcur--; zs.dbytes -= zr_len(dh); r->czh[pg] = 0; sdm[slot] = 0;
                adh[slot] = dh; adv[slot] = sdh[slot]; adq[slot] = 1; ad.cur++; ad.bytes += zr_len(dh);   /* kept for the next drop */
            } else {
                int zb;
                const uint8_t *zp = own ? NULL : dc_zr_data(dh, zscratch, &zb);   /* own: they are in */
                for (unsigned k = 0; zp && k < NSUBB; k++) if (m & (1u << k)) { memcpy((void *)(uintptr_t)(f + (k << 12)), zp + q, 4096); q += 4096; }
                dz_free(r, pg);
            }
            bad |= fhash(f) != sdh[slot];
            dcache_wback_range(f, DC_VM_FRAME);
            fs.drr++;
        }
        r->apt[pg] = f & 0x1FFFFFFFu;
        xc_free(r, pg);
        r->pst[pg] = dh ? PST_DIRTIED : PST_CLEAN;       /* CLEAN: D=0 from the next miss, a store makes it DIRTIED */
        fown[fidx(f)] = ((uint32_t)(r - reg) << 16) | pg;
        if (own) own_held(r, pg, 1);
        if (dh && !vr && playing()) adu[r->fsi[pg] - 1u] = 1;
        if (!dh && dc_cold_file_held) dc_cold_file_held(sa, eo, 1);   /* its VRAM copy is a spare one now (with an AD: the base) */
        fref[fidx(f)] = vr ? FR_REF : FR_REF | FR_RR;    /* RR (compress, not drop, next time) is the price of a disc read */
        if (!vr && !fhot_has(sa)) { fhot[fhotn++ % FHOT_N] = sa; fhotb |= fhot_bit(sa); fh.add++; }   /* its entry's other pages: not dropped from now on */
        bg_mark(fidx(f));
        fseen[fidx(f)] = use64();
        dc_vm_stats.anon_pages++;
        if (bad) {
            fs.rr_bad++;
            if (fs.rr_bad <= 8) dbglog(DBG_ERROR, "dc_vmem: re-read MISMATCH page %08lx file %08lx/%08lx+%lx%s\n", (unsigned long)(r->va + (pg << 16)),
                                       (unsigned long)sa, (unsigned long)sb, (unsigned long)eo, dh ? " (delta)" : "");
        }
        fs.rereads++; FEV(r, pg, 2); pev_add(r, pg, PE_REREAD, 0); fs.rr_ns += d; if (d > fs.rr_max) fs.rr_max = d;
        if (r->ars) { r->ars[pg]++; r->apc[pg] = pc; }
        rd_note(r, pg, zs.stored);
        rre[rren & 15].va = r->va + (pg << 16); rre[rren & 15].pc = pc; rre[rren & 15].tid = thd_current ? (int)thd_current->tid : -1; rren++;
    } else {
        if (f) afree[nafree++] = f | 0x80000000u;
        if (rc) {
            fs.rr_fail++;
            dbglog(DBG_ERROR, "dc_vmem: re-read of page %08lx failed: %s (file %08lx/%08lx+%lx; waited %lu ms, frames free %lu, zframes %lu, "
                   "squeezes %lu found %lu)\n", (unsigned long)(r->va + (pg << 16)), t2 ? "failed or wrong each time" : "no frames", (unsigned long)sa,
                   (unsigned long)sb, (unsigned long)eo, (unsigned long)waited, (unsigned long)((abytes - aused) / DC_VM_FRAME + nafree),
                   (unsigned long)dc_zr_frames(), (unsigned long)zs.squeeze, (unsigned long)zs.squeezed);
        }
    }
    if (on && !ra.t1 && (fo_count() || ra_next(r, pg))) { ra.r = r; ra.pg = pg; ra.t1 = t1; ra.t2 = t2; t1 = t2 = 0; }
    else on = 0;
    if (t2) afree[nafree++] = t2 | 0x80000000u;
    if (t1) afree[nafree++] = t1 | 0x80000000u;
    anon_used_update();
    irq_restore(o);
    if (on) sem_signal(&ra_sem);
    mutex_unlock(&refill_mtx);
    tcg_restore(&tg);
    return rc;
}
/* May the current thread block here (re-read)? Not with SR.BL, not on a no-block thread (the disc reader), not inside
 * an IRQ, and with interrupts masked only on the EE token holder (game DI: its native waits keep the token, so no other
 * game code runs; dc_ps2k_thread.c). */
static int can_block(uint32_t sr) {
    if (sr & 0x10000000u) return DC_VM_F_BL;
    if (is_noblock()) return DC_VM_F_NOBLOCK;
    if ((sr & 0xF0u) && !(&dc_ee_run_k && thd_current && thd_current == dc_ee_run_k)) return DC_VM_F_MASKED;
    return 0;
}
static void anon_pager_entry(fault_t *f) {
    region_t *r = &reg[f->region];
    if (file_refill(r, (f->va - r->va) >> 16, f->ctx.pc)) fatal_r(DC_VM_F_FILL, "re-read of a dropped file page failed", f->va, &f->ctx);
    register fault_t *a4 __asm__("r4") = f;
    __asm__ volatile("trapa %1" :: "r"(a4), "i"(VM_RESUME_TRAP) : "memory");
    for (;;) ;
}
/* dc_vmem.h: an access that an exception hook answers in software. fn may load and store any address, block, and change the saved context (step
 * over the access); the thread goes on from that context. */
static void defer_entry(fault_t *f) {
    tcg_t tg; tcg_save(&tg);
    f->fn(&f->ctx, f->va);
    tcg_restore(&tg);
    register fault_t *a4 __asm__("r4") = f;
    __asm__ volatile("trapa %1" :: "r"(a4), "i"(VM_RESUME_TRAP) : "memory");
    for (;;) ;
}
void dc_vm_defer(irq_context_t *ctx, uint32_t va, void (*fn)(irq_context_t *, uint32_t)) {
    fault_t *f = NULL;
    for (int k = 0; k < NFAULT; k++) if (!faults[k].used) { f = &faults[k]; break; }
    if (!f) { fatal_r(DC_VM_F_NFAULT, "too many concurrent page faults", va, ctx); return; }
    memcpy(&f->ctx, ctx, sizeof *ctx);
    f->va = va; f->fn = fn; f->used = 1;
    ctx->pc = (uint32_t)(uintptr_t)defer_entry;
    ctx->r[4] = (uint32_t)(uintptr_t)f;
    ctx->pr = 0;
    ctx->r[15] = (ctx->r[15] - 32) & ~7u;
    ctx->fpscr = pager_fpscr;
}
static void resume_trap(irq_t code, irq_context_t *ctx, void *data) {
    (void)code; (void)data;
    fault_t *f = (fault_t *)ctx->r[4];
    DC_CRUMB(CR_RESUME, f->va, f->ctx.pc);
    memcpy(ctx, &f->ctx, sizeof *ctx);                  /* complete original state; retries the faulting access */
    f->used = 0;
}

static void miss(irq_t code, irq_context_t *ctx, void *data) {
    (void)data;
    uint32_t va = TEA;
    DC_CRUMB(CR_MISS, va, ctx->pc);
    region_t *r = find(va);
    if (!r) {                                            /* not ours: previous handler (KOS: unhandled exception) */
        irq_cb_t *p = code == EXC_DTLB_MISS_WRITE ? &prev_w : &prev_r;
        if (p->hdl) { p->hdl(code, ctx, p->data); return; }
        fatal_r(DC_VM_F_OUTSIDE, "TLB miss outside dc_vmem regions", va, ctx);
        return;
    }
    if (r->kind == K_DIRECT) {
        uint32_t m = pg_bytes(r->pgsz) - 1, page = va & ~m;
        ldtlb(page, r->pa + (page - r->va), r->pgsz, r->prot, r->cached);
        dc_vm_stats.miss_direct++;
        return;
    }
    if (r->kind == K_ANON) {
        uint32_t off = va - r->va;
        if (r->atw) r->atw[off >> 16] = awin;
        cur_pc = ctx->pc;
        if (r->apt[off >> r->ashift]) dc_vm_stats.miss_anon++;
        else if (r->ashift == 16 && fdropped(r, off >> 16)) {   /* DROPPED file page: re-read in the thread's context */
            int blk = ctx->sr & 0x10000000u ? DC_VM_F_BL : is_noblock() ? DC_VM_F_NOBLOCK
                    : (ctx->sr & 0xF0u) && !(&dc_ee_run_k && thd_current && thd_current == dc_ee_run_k) ? DC_VM_F_MASKED : 0;
            if (blk) { fatal_r(blk, "dropped file page touched where the thread cannot block", va, ctx); return; }
            fault_t *f = NULL;
            for (int k = 0; k < NFAULT; k++) if (!faults[k].used) { f = &faults[k]; break; }
            if (!f) { fatal_r(DC_VM_F_NFAULT, "too many concurrent page faults", va, ctx); return; }
            memcpy(&f->ctx, ctx, sizeof *ctx);
            f->va = va; f->region = (int16_t)(r - reg); f->used = 1;
            ctx->pc = (uint32_t)(uintptr_t)anon_pager_entry;
            ctx->r[4] = (uint32_t)(uintptr_t)f;
            ctx->pr = 0;
            ctx->r[15] = (ctx->r[15] - 32) & ~7u;
            ctx->fpscr = pager_fpscr;
            return;
        }
        else if (r->ashift == 16 && r->spi && r->spi[off >> 16]) {   /* SP page: its 4 KiB part */
            if (!sp_fault(r, off)) fatal_r(DC_VM_F_NOFRAME, "out of ANON frames (demand-backed PS2 memory)", va, ctx);
            return;
        }
        else if (!anon_back(r, off, 0)) { fatal_r(DC_VM_F_NOFRAME, "out of ANON frames (demand-backed PS2 memory)", va, ctx); return; }
        anon_load(r, off);
        return;
    }
    if (code == EXC_DTLB_MISS_WRITE) { fatal_r(DC_VM_F_WRITE, "write to a paged (read-only) region", va, ctx); return; }
    uint32_t page = (va - r->va) / DC_VM_FRAME;
    uint16_t i = r->pt[page];
    if (i != NONE && (i & PT_PART)) {
        if (part_miss(r, page, va)) { dc_vm_stats.miss_paged_resident++; return; }
    } else if (i != NONE) {
        fr[i].ref = 1; fr[i].ld = tlb_gen;
        ldtlb(r->va + page * DC_VM_FRAME, ((uintptr_t)pool + i * DC_VM_FRAME) & 0x1FFFFFFFu, DC_VM_64K, DC_VM_RO, 1);
        dc_vm_stats.miss_paged_resident++;
        return;
    } else if (mx_miss(r, va)) { dc_vm_stats.miss_paged_resident++; return; }
    /* a page-in is needed: may this context block? */
    int blk = ctx->sr & 0x10000000u ? DC_VM_F_BL : ctx->sr & 0xF0u ? DC_VM_F_MASKED : is_noblock() ? DC_VM_F_NOBLOCK : 0;
    if (r->thread_fill && !blk) {                        /* redirect the thread to the pager */
        fault_t *f = NULL;
        for (int k = 0; k < NFAULT; k++) if (!faults[k].used) { f = &faults[k]; break; }
        if (!f) { fatal_r(DC_VM_F_NFAULT, "too many concurrent page faults", va, ctx); return; }
        memcpy(&f->ctx, ctx, sizeof *ctx);
        f->va = va; f->region = (int16_t)(r - reg); f->used = 1;
        ctx->pc = (uint32_t)(uintptr_t)pager_entry;
        ctx->r[4] = (uint32_t)(uintptr_t)f;
        ctx->pr = 0;
        ctx->r[15] = (ctx->r[15] - 32) & ~7u;
        ctx->fpscr = pager_fpscr;
        return;
    }
    if (!r->sync_fill) {
        fatal_r(blk, blk == DC_VM_F_BL ? "paged fault with SR.BL set" : blk == DC_VM_F_MASKED
                ? "paged fault with interrupts masked (SR.IMASK), no sync fill" : "paged fault on a no-block thread (disc reader), no sync fill", va, ctx);
        return;
    }
    unsigned v = pick_victim();
    if (v >= nfr) { fatal_r(DC_VM_F_NOFRAME, "no frame", va, ctx); return; }
    evict(v);
    uint64_t t0 = DC_STAT_NS();
    if (r->sync_fill(pool + v * DC_VM_FRAME, r->va + page * DC_VM_FRAME, DC_VM_FRAME, r->arg)) { fatal("sync fill failed", va, ctx); return; }
    dc_vm_stats.sync_fill_ns += DC_STAT_NS() - t0;
    frame_publish(v, r, page);
    dc_vm_stats.pageins_sync++;
    fr[v].ld = tlb_gen;
    ldtlb(r->va + page * DC_VM_FRAME, ((uintptr_t)pool + v * DC_VM_FRAME) & 0x1FFFFFFFu, DC_VM_64K, DC_VM_RO, 1);
}


/* ---- file-read tracking and census (docs/MEMORY_FIT.md sections 17, 19) ----
 * dc_vm_note_file(va, len, sa, sb, eoff): the loader (cri_adxf_dc.c) finished a file read into [va, va+len); byte va + k
 * is byte eoff + k of the file's content. Every backed 64 KiB ANON page wholly inside the range is CLEAN: its UTLB entry
 * is loaded with D=0, so the first store raises an initial-page-write exception (iwrite) that marks it DIRTIED. With
 * sa != 0 the page also gets a file record {sa, sb, offset of the page}: under frame pressure it is dropped instead of
 * compressed and re-read through the registered refill function on its next touch. Partially covered pages lose any
 * record (dc_vm_note_write at the read's start). */
uint32_t dc_vm_clean_notes, dc_vm_dirtied;
void dc_vm_set_refill(dc_vm_refill_fn fn) { refill_fn = fn; }
void dc_vm_note_file(uint32_t va, uint32_t len, uint32_t sa, uint32_t sb, uint32_t eoff) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->pst || r->ashift != 16 || !len) return;
    uint32_t lo = (va - r->va + 0xFFFFu) & ~0xFFFFu, hi = va - r->va + len;
    if (hi > r->size) hi = r->size;
    hi &= ~0xFFFFu;
    int n = 0;
    for (uint32_t off = lo; off < hi; off += DC_VM_FRAME) {   /* IRQs off per page (the hash takes about 0.3 ms) */
        uint32_t pg = off >> 16;
        int o = irq_disable();
        if (r->apt[pg]) {
            zr_unkeep(r, pg);                            /* the read rewrote it: a retained copy is stale */
            if (r->pst[pg] != PST_CLEAN) { r->pst[pg] = PST_CLEAN; n++; }
            if (r->fsa) {
                if (r->fsi && r->fsi[pg]) ad_free(r->fsi[pg] - 1u);   /* the read rewrote it: an AD is stale */
                if (sa && refill_fn) {
                    if (r->fsa[pg]) base_held(r, pg, 1);   /* the old record goes */
                    r->fsa[pg] = sa; r->fsb[pg] = sb; r->feo[pg] = eoff + (off - (va - r->va));
                    base_held(r, pg, 1);                 /* the frame holds the file's bytes */
                    r->fhs[pg] = fhash_sub(r->apt[pg] | 0x80000000u, fsub_get(r, pg));
                } else fforget(r, pg);
            }
        }
        irq_restore(o);
    }
    if (n) { dc_vm_flush(); dc_vm_clean_notes += n; }
#ifndef DC_NOSTATS
    if (sa && lo < hi) printf("anon: file %lu at %08lx+%lx page offset %lu\n", (unsigned long)sa, (unsigned long)va, (unsigned long)len, (unsigned long)((eoff + lo - (va - r->va)) & 0xFFFFu));   /* for the chunk grid of tools / assets */
#endif
}
/* dc_vm_note_write(va, len): a writer that raises no TLB exception (GD-ROM DMA to physical pages) or a file read will
 * store into [va, va+len). Every page it touches stops being file-backed: a DROPPED page wholly inside is forgotten (its
 * bytes are all rewritten; it reads as zero until then), one partly inside is re-read first (blocking; caller's thread),
 * a resident CLEAN page loses its record and class. Called before the transfer starts. */
void dc_vm_note_write(uint32_t va, uint32_t len) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->fsa || r->ashift != 16 || !len) return;
    uint32_t a = va - r->va, b = a + len;
    if (b > r->size || b < a) b = r->size;
    int flush = 0;
    for (uint32_t off = a & ~0xFFFFu; off < b; off += DC_VM_FRAME) {
        uint32_t pg = off >> 16;
        int whole = off >= a && off + DC_VM_FRAME <= b;
        if (!r->fsa[pg]) continue;
        int o;
    look:
        if (fdropped(r, pg) && !whole) {
            uint32_t sr; __asm__ volatile("stc sr, %0" : "=r"(sr));
            if (can_block(sr) || file_refill(r, pg, (uint32_t)(uintptr_t)__builtin_return_address(0) | 1u)) {
                extern void dc_dbgio_sync(void) __attribute__((weak));
                if (dc_dbgio_sync) dc_dbgio_sync();   /* the text goes straight to the line */
                dbglog(DBG_DEAD, "dc_vmem: FATAL dropped file page %08lx partly rewritten by a transfer: %s (thread '%s')\n",
                       (unsigned long)(r->va + off), can_block(sr) ? "thread cannot block" : "re-read failed", thd_current ? thd_current->label : "?");
                dc_vm_stats.fatal++;
                arch_abort();
            }
            fs.prefill++;
        }
        o = irq_disable();
        if (fdropped(r, pg) && !whole) { irq_restore(o); goto look; }   /* dropped since the look: the bytes beside the transfer would be lost */
        if (r->fsa[pg]) {
            fforget(r, pg);
            if (r->apt[pg] && (r->pst[pg] == PST_CLEAN || r->pst[pg] == PST_TEX)) { r->pst[pg] = PST_NONE; flush = 1; }
        }
        irq_restore(o);
    }
    if (flush) dc_vm_flush();
}
/* Owner attribution of the ANON working set, one report window (always on, printed with "anon: rate"):
 *  "anon: own": per owner (the 12 PS2 heaps of D_00877280, img = window data / bss below 0x9B0000, oth = the rest)
 *   res/touched/cold = resident pages / resident pages missed in this window / resident pages not missed for 4 windows,
 *   nz/nzt = resident codec-refused pages / of them missed in this window, z = pages in the compressed store, rs = restores +
 *   re-reads in this window.
 *  "anon: hot": the pages with the most restores + re-reads in the window: page:count@PC of the last one (PC | 1 = DMA path).
 *  "anon: rr": re-reads since the last line (page@PC/thread); "anon: delta": hash misses of file pages, changed sub-blocks. */
static const char *const heapn[12] = { "HSM", "STATIC", "MESSAGE", "PLAYER", "CSD", "PARTICLE", "AREA1", "AREA2", "AREA3", "AREA4", "TEMP_SMALL", "TEMP" };
#ifndef DC_NOSTATS
static void anon_attr(void) {
    static uint32_t hd[12][2];                           /* heap descriptors (base, size), last readable values */
    enum { NO = 14 };
    unsigned res[NO], tch[NO], cold[NO], nz[NO], nzt[NO], z[NO], rs[NO], pin[NO], fr[NO], fd[NO];
    uint32_t now = now_ms();
    struct { uint32_t va, pc, n; } top[8];
    memset(res, 0, sizeof res); memset(tch, 0, sizeof tch); memset(cold, 0, sizeof cold); memset(nz, 0, sizeof nz);
    memset(nzt, 0, sizeof nzt); memset(z, 0, sizeof z); memset(rs, 0, sizeof rs); memset(top, 0, sizeof top); memset(pin, 0, sizeof pin); memset(fr, 0, sizeof fr); memset(fd, 0, sizeof fd);
    for (int h = 0; h < 12; h++) for (int k = 0; k < 2; k++) {
        uint32_t pa;
        if (dc_vm_anon_peek(0x877280u + h * 0x30 + k * 4, &pa) == 1) hd[h][k] = *(volatile uint32_t *)(0x80000000u | pa);
    }
    uint16_t w = awin;
    static char pgl[600];                                /* "anon: pg" lines (PROF builds) */
    int pgn = 0;
    for (int i = 0; i < nreg; i++) {
        region_t *r = &reg[i];
        int dup = 0;
        for (int k = 0; k < i; k++) if (reg[k].apt == r->apt) dup = 1;
        if (dup || r->kind != K_ANON || !r->ars) continue;
        for (uint32_t pg = 0; pg < r->size >> 16; pg++) {
            uint32_t va = r->va + (pg << 16), n = r->ars[pg];
            int o = -1;
            for (int h = 0; h < 12 && o < 0; h++) if (hd[h][1] && va - hd[h][0] < hd[h][1]) o = h;
            if (o < 0) o = va < 0x9B0000u ? 12 : 13;
            if (r->apt[pg]) {
                int t = r->atw[pg] == w, f = fref && (fref[fidx(r->apt[pg])] & FR_NZ);
                res[o]++; tch[o] += t; cold[o] += (uint16_t)(w - r->atw[pg]) >= 4; nz[o] += f; nzt[o] += f && t;
                { unsigned fi = fidx(r->apt[pg]); pin[o] += fpin && fpinned(fi, now); }
            } else if ((r->czh && r->czh[pg]) || (r->rti && r->rti[pg])) z[o]++;
            if (r->fsa && r->fsa[pg]) { if (r->apt[pg]) fr[o]++; else fd[o]++; }
            if (!n) continue;
            if (r->atm) {                                /* restores this window + 4 KiB parts their residencies touched */
                uint32_t m = r->atm[pg];
                if (r->apt[pg] && ftrk) { unsigned fi = fidx(r->apt[pg]); if ((ftrk[fi] >> 16) == ((((uint32_t)i << 16 | pg) + 1u) & 0xFFFFu)) m |= ftrk[fi] & 0xFFFFu; }
                if (!pgn) pgn = snprintf(pgl, sizeof pgl, "anon: pg w%u", (unsigned)w);
                pgn += snprintf(pgl + pgn, sizeof pgl - pgn, " %08lx:%lu:%04lx", (unsigned long)va, (unsigned long)n, (unsigned long)m);
                if (pgn > 520) { printf("%s\n", pgl); pgn = 0; }
                r->atm[pg] = 0;
            }
            r->ars[pg] = 0; rs[o] += n;
            for (int k = 0; k < 8; k++) if (n > top[k].n) {
                for (int q = 7; q > k; q--) top[q] = top[q - 1];
                top[k].va = va; top[k].pc = r->apc[pg]; top[k].n = n;
                break;
            }
        }
    }
    if (pgn) printf("%s\n", pgl);
    static char b[1024];                                 /* anonrate thread only */
    int n = snprintf(b, sizeof b, "anon: own w%u (res/touched/cold nz/nzt z pin file res/dropped rs):", (unsigned)w);
    for (int o = 0; o < NO && n < 900; o++) if (res[o] + z[o] + rs[o] + fd[o])
        n += snprintf(b + n, sizeof b - n, " %s %u/%u/%u %u/%u z%u p%u f%u/%u rs%u", o < 12 ? heapn[o] : o == 12 ? "img" : "oth", res[o], tch[o], cold[o], nz[o], nzt[o], z[o], pin[o], fr[o], fd[o], rs[o]);
    n += snprintf(b + n, sizeof b - n, "\nanon: hot");
    for (int k = 0; k < 8 && top[k].n; k++) n += snprintf(b + n, sizeof b - n, " %08lx:%lu@%08lx", (unsigned long)top[k].va, (unsigned long)top[k].n, (unsigned long)top[k].pc);
    n += snprintf(b + n, sizeof b - n, " | reuse (evictions) <16 %lu <32 %lu <64 %lu <128 %lu <256 %lu <1k %lu more %lu first %lu",
                  (unsigned long)rdh[0], (unsigned long)rdh[1], (unsigned long)rdh[2], (unsigned long)rdh[3], (unsigned long)rdh[4],
                  (unsigned long)rdh[5], (unsigned long)rdh[6], (unsigned long)rdh[7]);
    memset(rdh, 0, sizeof rdh);
    printf("%s\n", b);
    printf("anon: peek resident %lu (want scans %lu) snapshot %lu SP %lu miss %lu (SP %lu, no want %lu, no snapshot %lu, lines %lu) | snapshots %lu (lines %lu, hw %lu of %u, no room %lu), want pages %lu (full %lu)\n",
           (unsigned long)xs.res, (unsigned long)xs.mmiss, (unsigned long)xs.snap, (unsigned long)xs.spk, (unsigned long)xs.miss,
           (unsigned long)xs.msp, (unsigned long)xs.mnw, (unsigned long)xs.mns, (unsigned long)xs.mnl, (unsigned long)xs.cap, (unsigned long)xs.lines,
           (unsigned long)xs.lines_hw, NXL, (unsigned long)xs.capfail, (unsigned long)xs.wpages, (unsigned long)xs.wfull);
    static uint32_t rrl, dll;
    if (rren != rrl) {
        n = snprintf(b, sizeof b, "anon: rr");
        for (uint32_t k = rren - rrl > 16 ? rren - 16 : rrl; k != rren; k++) n += snprintf(b + n, sizeof b - n, " %08lx@%08lx/%d", (unsigned long)rre[k & 15].va, (unsigned long)rre[k & 15].pc, rre[k & 15].tid);
        printf("%s\n", b);
        rrl = rren;
    }
    if (dlogn != dll) {
        n = snprintf(b, sizeof b, "anon: delta hist");
        for (unsigned k = 0; k <= NSUBB; k++) n += snprintf(b + n, sizeof b - n, " %lu", (unsigned long)dhist[k]);
        n += snprintf(b + n, sizeof b - n, " (no slot %lu) |", (unsigned long)sbfull);
        for (uint32_t k = dlogn - dll > 16 ? dlogn - 16 : dll; k != dlogn; k++) n += snprintf(b + n, sizeof b - n, " %08lx:%04lx@%08lx", (unsigned long)dlog[k & 15].va, (unsigned long)dlog[k & 15].m, (unsigned long)dlog[k & 15].pc);
        printf("%s\n", b);
        dll = dlogn;
    }
    awin = (uint16_t)(w + 1);
}
#else
/* Game disc: instead of the reports one line every 2 s, "pg" and these numbers in hex, totals since the start but where it says now;
 * tools/prof/pgline.py names them (same order) and makes differences. No printf: it takes stdout's lock and 1 ms. */
extern int dc_cold_raw(uint32_t *v) __attribute__((weak));   /* dc_cold.c: the last 7 */
static void raw_line(void) {
    uint32_t vb = 0, v[] = { (uint32_t)timer_ms_gettime64(), zs.stored, zs.restored, (uint32_t)((zs.cns + zs.rns + zs.dns) / 1000u),
        fs.drops, fs.rereads, (uint32_t)(fs.rr_ns / 1000u), (uint32_t)(fs.rr_max / 1000u), fs.rr_wait, frames_free(),
        dc_zr_frames(), dc_zr_vblocks(&vb), 0, bg.ev, nrt, rts.held, rts.taken, 0, 0, 0, 0, 0, 0, 0 };
    char b[sizeof v / 4 * 9 + 4], *p = b;
    v[12] = vb;
    if (dc_cold_raw) dc_cold_raw(v + 17);
    *p++ = 'p'; *p++ = 'g';
    for (unsigned i = 0; i < sizeof v / 4; i++) {
        int k = 28;
        *p++ = ' ';
        while (k && !(v[i] >> k)) k -= 4;
        for (; k >= 0; k -= 4) *p++ = "0123456789abcdef"[v[i] >> k & 15];
    }
    *p++ = '\n'; *p = 0;
    dbgio_write_str(b);
}
#endif
/* Always on: one line every 2 s while the ANON store works ("anon: rate ..."): compressed stores / restores, file page
 * drops / re-reads per second and the CPU time they took (cumulative counters, window deltas). */
static int ad_same(const region_t *r, uint32_t pg, unsigned slot, uint32_t sa, uint32_t eo) {   /* still that page, resident, without an AD (IRQs off) */
    return r->apt[pg] && r->fsa[pg] == sa && r->feo[pg] == eo && r->fsi[pg] == slot + 1u && !adh[slot];
}
/* The work of an AD, interrupts on (it was one stretch of about 5 ms with them off: subtract, two hashes, a full compress; no thread and no
 * sound or disc interrupt got in). f: the file's bytes, becomes page - file; out: a frame of the caller's, the compressed delta. The page is
 * read a 4 KiB part at a time with IRQs off, only while the frame is still this page's: a line of a frame read after it changed hands
 * would stay in the cache over what a DMA brings. The game may store to the page between two parts: *h is the hash of the words that
 * were subtracted (the sums a and b are linear: file + delta), and ad_store takes the delta only if the page still has that hash.
 * *cp: its frame. Returns the length, 0 refused, -1 not that page (any more) / not the file's bytes. */
static void (*ad_mid)(void);                            /* tests: called between the work and the commit */
static int32_t ad_work(const region_t *r, uint32_t pg, unsigned slot, uint32_t sa, uint32_t eo, uint32_t f, uint32_t out, uint32_t *cp, uint32_t *h) {
    uint32_t ab[2 * NSUBB], d[2];
    fhash_ab(f, ab);
    *h = ab_hash(ab, NULL); *cp = 0;
    for (unsigned k = 0; k < NSUBB; k++) {
        uint32_t *const dw = (uint32_t *)(uintptr_t)(f + (k << 12));
        const int o = irq_disable();
        if (!k && ad_same(r, pg, slot, sa, eo) && *h == r->fhs[pg]) *cp = r->apt[pg] | 0x80000000u;
        const int ok = *cp && ad_same(r, pg, slot, sa, eo) && (r->apt[pg] | 0x80000000u) == *cp;
        if (ok) { const uint32_t *const cw = (const uint32_t *)(uintptr_t)(*cp + (k << 12)); for (unsigned q = 0; q < 1024; q++) dw[q] = cw[q] - dw[q]; }
        irq_restore(o);
        if (!ok) return -1;
        part_ab(f + (k << 12), d);
        ab[2 * k] += d[0]; ab[2 * k + 1] += d[1];
    }
    *h = ab_hash(ab, NULL);
    const uint32_t len = dc_lz_compress((const uint8_t *)(uintptr_t)f, (uint8_t *)(uintptr_t)out, DC_ZR_MAXLEN);
    if (ad_mid) ad_mid();
    return (int32_t)len;
}
static int ad_store(region_t *r, uint32_t pg, unsigned slot, uint32_t sa, uint32_t eo, uint32_t cp, uint32_t h, uint32_t out, uint32_t len, uint32_t *t2) {   /* 0: the page changed meanwhile (IRQs off). *t2: a frame for a full store, not `out` */
    if (!ad_same(r, pg, slot, sa, eo) || (r->apt[pg] | 0x80000000u) != cp || fhash(cp) != h) return 0;
    r->pst[pg] = PST_DIRTIED;
    if (!len) { adq[slot] = 2; ad.refused++; return 1; }
    if (!dc_zr_fits(len)) { dc_zr_addframe(*t2); *t2 = 0; }   /* store full: a temp frame becomes a zframe (as zr_store conv) */
    if (!(adh[slot] = dc_zr_put((const uint8_t *)(uintptr_t)out, len))) { ad.nofit++; for (uint32_t zf; (zf = dc_zr_reap()); ) afree[nafree++] = zf | 0x80000000u; }
    else { base_held(r, pg, 0); adv[slot] = h; ad.made++; ad.cur++; ad.bytes += len; }
    return 1;
}
/* AD (see adq): make the deltas of queued pages FCOLD_MS unseen, at most 2 per call (anon thread, can block). The file's
 * bytes are re-read into a fresh frame (+ the 2 refill temps, as file_refill), then with IRQs off the page minus them is
 * stored compressed with the page hash (ad_work: IRQs on but for the look and the commit). In stage play only with the bytes in VRAM: an AD's read is 2 drive commands (~370 ms
 * with their seeks) in front of the code page-ins of the game thread, which wait for the drive (Dragon Road: one update of
 * 1.1 s, 3 page-ins behind a 590 ms AD). A page whose bytes are not there keeps its frame (rt_last if it is needed). */
static void ad_pass(void) {
    static uint32_t sq_seen;                             /* a squeeze since the last pass: memory is short, no optional work */
    uint32_t sq = zs.squeeze;
    if (sq != sq_seen) { sq_seen = sq; ad.starved++; return; }
    if (!refill_fn || !fown || !afree) return;
    for (int done = 0; done < 2; done++) {
        mutex_lock(&refill_mtx);
        const int play = play_raw();                     /* asked with the lock held: play may start during the wait for it */
        if (play && rt_room()) { mutex_unlock(&refill_mtx); return; }   /* a queued page goes there with no codec */
        int o = irq_disable();
        uint16_t n64 = use64();
        unsigned i;
        for (i = 0; i < zn; i++)
            if (fown[i] != NOWN && (fref[i] & FR_NZ) && !(fref[i] & FR_REF) && frec(i) && adpend(i) && (uint16_t)(n64 - fseen[i]) >= FCOLD64
                && (!play || base_held(&reg[fown[i] >> 16], fown[i] & 0xFFFFu, -1))) break;
        if (i == zn) { irq_restore(o); mutex_unlock(&refill_mtx); return; }
        region_t *r = &reg[fown[i] >> 16];
        uint32_t pg = fown[i] & 0xFFFFu, slot = r->fsi[pg] - 1u, sa = r->fsa[pg], sb = r->fsb[pg], eo = r->feo[pg];
        uint32_t f = anon_frame_opt(), t1 = f ? anon_frame_opt() : 0, t2 = t1 ? anon_frame_opt() : 0;
        if (f) fown[fidx(f)] = NOWN;
        if (t1) fown[fidx(t1)] = NOWN;
        if (t2) fown[fidx(t2)] = NOWN;
        anon_used_update();
        irq_restore(o);
        uint64_t t0 = timer_ns_gettime64();
        int rc = -1, vr = t2 && dc_cold_file_get && !dc_cold_file_get(sa, eo, (void *)(uintptr_t)f, 0) && fhash(f) == r->fhs[pg];   /* from VRAM, */
        if (vr) rc = 0;
        else if (t2 && !play) rc = refill_fn((void *)(uintptr_t)f, sa, sb, eo, (void *)(uintptr_t)t1, (void *)(uintptr_t)t2);   /* else the disc */
        if (!rc && !vr && dc_cold_file_put) dc_cold_file_put(sa, eo, (const void *)(uintptr_t)f);   /* the base of this page's refill */
        uint32_t cp, h;
        const int32_t len = rc ? -1 : ad_work(r, pg, slot, sa, eo, f, t1, &cp, &h);
        o = irq_disable();
        if (len < 0 || adq[slot] != 1 || !ad_store(r, pg, slot, sa, eo, cp, h, t1, (uint32_t)len, &t2)) ad.raced++;
        if (t2) afree[nafree++] = t2 | 0x80000000u;
        if (t1) afree[nafree++] = t1 | 0x80000000u;
        if (f) afree[nafree++] = f | 0x80000000u;
        anon_used_update();
        ad.ms += (uint32_t)((timer_ns_gettime64() - t0) / 1000000u);
        irq_restore(o);
        mutex_unlock(&refill_mtx);
    }
}
/* The same from the disc, in the drive's and the CPU's idle time (as ra_pass: 8 sectors a command, the end when the game reads or memory is
 * short; in a load it begins when nobody has asked for the drive for three looks, 250 ms each, and any request ends it): in a load for every
 * refused page the game has stored to all over and left alone since the last look (a list made too early shows at the drop: hash), page after page
 * of a file; in play for one that is out of use (cold_use) and has none yet. */
static volatile uint8_t ad_load, ad_quiet;              /* ad_ahead runs in a load; looks since the last request for the drive */
void dc_vm_disc_asked(void) { ad_quiet = 0; if (ad_load) dc_vm_ahead_stop = 1; }   /* src/platform/dc_disc.c: somebody asks for sectors */
static int ad_due(uint32_t *rg, uint32_t *pgp) {        /* the next such page from (rg, pg) on, in the order of the files: 1 = there is one */
    const int play = play_raw();
    for (; *rg < (uint32_t)nreg; ++*rg, *pgp = 0) {
        region_t *r = &reg[*rg];
        int dup = 0;
        for (uint32_t k = 0; k < *rg; k++) dup |= reg[k].fsa == r->fsa;
        if (dup || r->kind != K_ANON || !r->fsa || !r->fsi) continue;
        for (; *pgp < r->size >> 16; ++*pgp) {
            const uint32_t pg = *pgp;
            uint32_t cur[NSUBB], n = 0;
            int o = irq_disable();
            const uint32_t pa = r->apt[pg], slot = r->fsi[pg] - 1u;
            int ok = pa && r->fsa[pg] && r->fsi[pg] && !adh[slot] && adq[slot] != 2 && adt[slot] < 2 && (fref[fidx(pa)] & FR_NZ) && (!play || cold_use(fidx(pa)));
            if (ok) {
                const uint32_t h = fhash_sub(pa | 0x80000000u, cur);
                for (unsigned k = 0; k < NSUBB; k++) n += cur[k] != sbh[slot][k];
                ok = n > DELTA_MAX && adv[slot] == h;    /* adv without an AD: the hash at the last look */
                adv[slot] = h;
            }
            irq_restore(o);
            if (ok) return 1;
        }
    }
    return 0;
}
static void ad_ahead(void) {                            /* anon thread */
    uint32_t rg = 0, pg = 0, f = 0, t1 = 0, t2 = 0;
    if (!adxf_dc_refill_on || !fown || !afree || code_due() || (play_raw() && !playing()) || !ad_due(&rg, &pg)) return;
    int o = irq_disable();
    if (frames_free() >= BG_RESERVE) { f = anon_frame_raw(); t1 = f ? anon_frame_raw() : 0; t2 = t1 ? anon_frame_raw() : 0; }
    anon_used_update();
    dc_vm_ahead_stop = 0;
    ad_load = !play_raw();
    if (ad_load && !ad_quiet) dc_vm_ahead_stop = 1;      /* asked for since the look */
    irq_restore(o);
    if (!t2) ad.starved++;
    /* t1 holds the sectors of the page before for the next read (seek 1), so the list is packed into t2, which each read builds anew, and a full
     * store gets t1: then this is the last page */
    uint64_t t0 = timer_ns_gettime64();
    thd_set_prio(ra_thd, PRIO_MAX);
    for (int seek = 2; t1 && t2 && !dc_vm_ahead_stop && !code_due(); seek = 1) {
        region_t *r = &reg[rg];
        o = irq_disable();
        const uint32_t sa = r->fsa[pg], sb = r->fsb[pg], eo = r->feo[pg], slot = r->fsi[pg] - 1u;
        const int ok = r->fsi[pg] && ad_same(r, pg, slot, sa, eo);
        irq_restore(o);
        if (ok) {
            ra_set(1, ~0u, 0);                           /* the sweep for code pages waits its turn; no fault waits for this */
            if (code_due()) { ra_set(0, 0, 0); break; }  /* each reader sets its mark before it looks at the other's */
            const int rc = adxf_dc_refill_on((void *)(uintptr_t)f, sa, sb, eo, (void *)(uintptr_t)t1, (void *)(uintptr_t)t2, seek);
            ra_set(0, 0, 0);
            if (rc || dc_vm_ahead_pause()) { ad.cut++; break; }
            uint32_t cp, h;
            const int32_t len = ad_work(r, pg, slot, sa, eo, f, t2, &cp, &h);
            o = irq_disable();
            const uint8_t q0 = adq[slot];
            adq[slot] = 1;
            if (len < 0 || !ad_store(r, pg, slot, sa, eo, cp, h, t2, (uint32_t)len, &t1)) { adq[slot] = q0; ad.raced++; }
            if (r->fsi[pg] == slot + 1u && !adh[slot]) adt[slot]++;
            irq_restore(o);
        }
        pg++;
        if (!ad_due(&rg, &pg)) break;
    }
    ad_load = 0;
    thd_set_prio(ra_thd, PRIO_DEFAULT);
    o = irq_disable();
    if (t2) afree[nafree++] = t2 | 0x80000000u;
    if (t1) afree[nafree++] = t1 | 0x80000000u;
    if (f) afree[nafree++] = f | 0x80000000u;
    anon_used_update();
    irq_restore(o);
    ad.ms += (uint32_t)((timer_ns_gettime64() - t0) / 1000000u);
}
/* A death: the fade, then the restart asks for all of them at once.  The pages that left as lists come back, one behind the other as they lie on
 * the disc, for AD_BACK_MS in all; the rest at their next touch.  Not when the stage was left (goal, menu). */
#define AD_BACK_MS 1000u
extern int dc_cold_restarting(void) __attribute__((weak));   /* src/mem/dc_cold.c */
static void ad_back(void) {                             /* anon thread, every 250 ms */
    static uint32_t t0;
    static uint8_t on;
    if (!dc_cold_restarting || !dc_cold_restarting()) { on = 0; return; }
    if (!on) { on = 1; t0 = now_ms(); }
    for (int i = 0; i < nreg; i++) {
        region_t *r = &reg[i];
        int dup = 0;
        for (int k = 0; k < i; k++) dup |= reg[k].fsa == r->fsa;
        if (dup || r->kind != K_ANON || !r->fsa || !r->fsi) continue;
        for (uint32_t pg = 0; pg < r->size >> 16; pg++) {
            if (now_ms() - t0 >= AD_BACK_MS || code_due() || !dc_cold_restarting()) return;
            int o = irq_disable();
            const int go = fdelta(r, pg) && (sdm[r->fsi[pg] - 1u] & SDM_AD);
            irq_restore(o);
            if (go && !file_refill(r, pg, 0)) ad.back++;
        }
    }
}
static void *anon_rate(void *a) {
    (void)a;
#ifndef DC_NOSTATS
    uint32_t l_st = 0, l_rs = 0, l_dr = 0, l_rr = 0, l_ma = 0, l_mv = 0;
    uint64_t l_cpu = 0, l_rns = 0, t0 = timer_ms_gettime64();
#endif
    for (;;) {
        for (uint64_t due = timer_ms_gettime64() + 2000, now; (now = timer_ms_gettime64()) < due; ) {
            const int oi = irq_disable();
            play_edge();
            ad_quiet = ad_quiet < 250 ? ad_quiet + 1 : 247;
            irq_restore(oi);
            if (!play_raw()) { if (ad_quiet > 2 && (ad_quiet & 3) == 3) ad_ahead(); }   /* a load: once a second, the drive free */
            ad_back();
            const uint32_t w = due - now > 250 ? 250u : (uint32_t)(due - now);   /* look for a quiet moment for the stage's list 4 times a second */
            if (!sem_wait_timed(&ra_sem, (int)w) || fl_due()) ra_pass();
        }
        ad_pass();
        /* in play a page leaves as its list only after a raw slot was refused (list_ok): else the list is no use, and its read keeps the game's own
         * waiting (Apotos, late: cut after 406 ms, an update of 438 ms) */
        if (play_raw() && dry && (uint16_t)(use64() - dry64) < FWARM64 && ad_quiet > 3) ad_ahead();
#ifndef DC_NOSTATS
        {   /* every 20 s: does the game's free list, and the walk an allocation makes over it, grow over a stage? */
            extern void dc_heapshadow_report(void) __attribute__((weak));
            static uint8_t hk;
            if (dc_heapshadow_report && ++hk >= 10) { hk = 0; dc_heapshadow_report(); }
        }
        uint64_t t1 = timer_ms_gettime64(), cpu = zs.cns + zs.rns + zs.dns, rns = fs.rr_ns;
        uint32_t st = zs.stored, rs = zs.restored, dr = fs.drops, rr = fs.rereads, ms = (uint32_t)(t1 - t0), ma = dc_vm_stats.miss_anon, mv = dc_vm_fast.hits;
        if (ms && (st != l_st || rs != l_rs || dr != l_dr || rr != l_rr)) {
            unsigned fp = 0, fd = 0, nz = 0;
            for (unsigned i = 0; i < zn; i++) if (fown[i] != NOWN && (fref[i] & FR_NZ)) nz++;
            for (int i = 0; i < nreg; i++) {
                region_t *r = &reg[i];
                int dup = 0;
                for (int k = 0; k < i; k++) if (reg[k].fsa == r->fsa) dup = 1;
                if (dup || r->kind != K_ANON || !r->fsa) continue;
                for (uint32_t pg = 0; pg < r->size >> 16; pg++) if (r->fsa[pg]) { if (r->apt[pg]) fp++; else fd++; }
            }
            uint32_t zms = (uint32_t)((cpu - l_cpu) / 1000000u), rms = (uint32_t)((rns - l_rns) / 1000000u);
            printf("anon: rate st %lu rs %lu drop %lu reread %lu /s (%lu/%lu/%lu/%lu in %lu ms) cpu %lu ms/s (zram %lu ms, reread %lu ms,"
                   " max reread %lu ms) | file pages %u resident %u dropped, frames free %lu, reread fail %lu bad %lu, written %lu, delta %lu (%lu KiB) drops %lu rereads %lu kept from the disc %lu big %lu | kept %lu (%lu KiB) clean re-evictions %lu changed %lu aged out %lu, %lu for %lu frames (reuse ~%lu) | store %lu pages %lu KiB in %lu zframes, nz %u | refills %lu/s (vector %lu/s) | squeeze %lu (found %lu), re-read waits %lu retries %lu, hot entries %lu (pages kept %lu), in use passed over %lu, changed pages back from VRAM %lu\n",
                   (unsigned long)((st - l_st) * 1000u / ms), (unsigned long)((rs - l_rs) * 1000u / ms), (unsigned long)((dr - l_dr) * 1000u / ms),
                   (unsigned long)((rr - l_rr) * 1000u / ms), (unsigned long)(st - l_st), (unsigned long)(rs - l_rs), (unsigned long)(dr - l_dr),
                   (unsigned long)(rr - l_rr), (unsigned long)ms, (unsigned long)((zms + rms) * 1000u / ms), (unsigned long)zms, (unsigned long)rms,
                   (unsigned long)(fs.rr_max / 1000000u), fp, fd, (unsigned long)((abytes - aused) / DC_VM_FRAME + nafree), (unsigned long)fs.rr_fail, (unsigned long)fs.rr_bad, (unsigned long)fs.hashmiss,
                   (unsigned long)zs.dcur, (unsigned long)(zs.dbytes >> 10), (unsigned long)fs.ddrops, (unsigned long)fs.drr, (unsigned long)fs.keep, (unsigned long)fs.dbig,
                   (unsigned long)zs.kcur, (unsigned long)(zs.kbytes >> 10), (unsigned long)zs.khit, (unsigned long)zs.kmiss, (unsigned long)kage, (unsigned long)kfd, (unsigned long)kfr, (unsigned long)((rd16 + 8) >> 4),
                   (unsigned long)zs.pcur, (unsigned long)(zs.bytes >> 10), (unsigned long)dc_zr_frames(), nz,
                   (unsigned long)((ma - l_ma) * 1000u / ms), (unsigned long)((mv - l_mv) * 1000u / ms), (unsigned long)zs.squeeze,
                   (unsigned long)zs.squeezed, (unsigned long)fs.rr_wait, (unsigned long)fs.rr_retry, (unsigned long)fh.add, (unsigned long)fh.kept, (unsigned long)fs.warm, (unsigned long)fs.own);
            if (fprot) printf("anon: prot %lu frames protected (of %u), admitted %lu swapped %lu rejected %lu went cold %lu, returns left by the evictor %lu\n",
                              (unsigned long)prs.np, zn, (unsigned long)prs.adm, (unsigned long)prs.swap, (unsigned long)prs.rej, (unsigned long)prs.cold,
                              (unsigned long)prs.ret);
            if (ra.n || ra.stop) printf("anon: read on: %lu pages, given up %lu, the game waited for %lu\n", (unsigned long)ra.n, (unsigned long)ra.stop, (unsigned long)ra.wait);
            if (nrt || rts.st) {                         /* raw tier: slots, pages in them, copies out and back */
                printf("anon: raw %u VRAM slots, %lu pages held (hw %lu) | stores %lu (%lu us each), restores %lu (%lu us each) ahead %lu,"
                       " moved back %lu (failed %lu), slots added %lu given back %lu, grow failed %lu, taken from the code cache %lu back %lu\n",
                       nrt, (unsigned long)rts.held, (unsigned long)rts.hw, (unsigned long)rts.st, (unsigned long)(rts.st ? rts.sns / rts.st / 1000u : 0),
                       (unsigned long)rts.rs, (unsigned long)(rts.rs + rts.pf + rts.mig ? rts.rns / (rts.rs + rts.pf + rts.mig) / 1000u : 0),
                       (unsigned long)rts.pf, (unsigned long)rts.mig, (unsigned long)rts.migfail, (unsigned long)rts.grown, (unsigned long)rts.freed,
                       (unsigned long)rts.gfail, (unsigned long)rts.taken, (unsigned long)rts.back);
            }
            if (fnzw) {                                  /* resident refused pages: why, projected size, touched in this window, file */
                unsigned c[7] = { 0 }, tw = 0, fl = 0, tot = 0;
                for (unsigned i = 0; i < zn; i++) {
                    if (fown[i] == NOWN || !(fref[i] & FR_NZ)) continue;
                    const region_t *r = &reg[fown[i] >> 16];
                    uint32_t pg = fown[i] & 0xFFFFu, e = fnzw[i];
                    tot++; tw += r->atw && r->atw[pg] == awin; fl += r->fsa && r->fsa[pg];
                    c[!e ? 0 : e == 1 ? 1 : e < 2 + 40 ? 2 : e < 2 + 48 ? 3 : e < 2 + 56 ? 4 : e < 2 + 64 ? 5 : 6]++;
                }
                if (tot) printf("anon: nz %u resident (%u touched this window, %u with a file record): no word repeats %u, over the cap %u"
                                " (projected <40 KiB %u, <48 %u, <56 %u, <64 %u, more %u)\n", tot, tw, fl, c[1], c[2] + c[3] + c[4] + c[5] + c[6],
                                c[2], c[3], c[4], c[5], c[6]);
            }
            anon_attr();
            if (zs.kmiss) {
                printf("anon: kchg (changed re-evictions by changed 4 KiB sub-blocks 0-16)");
                for (unsigned k = 0; k <= NSUBB; k++) printf(" %lu", (unsigned long)kchg[k]);
                printf(" | patched stores %lu held %lu failed %lu | released while compressed %lu\n", (unsigned long)zs.ptst, (unsigned long)zs.ptcur,
                       (unsigned long)zs.ptfail, (unsigned long)zs.dead);
            }
            if (ftrn) {
                printf("anon: touch (restored pages by 4 KiB parts touched in ~200 ms 0-16, %lu pages)", (unsigned long)ftrn);
                for (unsigned k = 0; k <= 16; k++) printf(" %lu", (unsigned long)ftrh[k]);
                printf("\n");
            }
            if (sps.dm) {
                unsigned np = 0, nd = 0, nparts = 0;
                for (int i = 0; i < nreg; i++) {
                    region_t *r = &reg[i];
                    int dup = 0;
                    for (int k = 0; k < i; k++) if (reg[k].spi == r->spi) dup = 1;
                    if (dup || r->kind != K_ANON || !r->spi) continue;
                    for (uint32_t pg = 0; pg < r->size >> 16; pg++) np += r->spi[pg] != 0;
                }
                for (unsigned d = 0; d < NSPD; d++) if (spd[d].res) { nd++; nparts += (unsigned)__builtin_popcount(spd[d].res); }
                printf("anon: sp pages %u (%u with %u parts resident in %u slabs) | demoted %lu, part restores %lu (%lu us avg) hits %lu,"
                       " slot evictions %lu (written back %lu, failed %lu), promoted %lu fallback %lu released %lu, slabs packed %lu shrunk %lu grown %lu, clock flushes %lu"
                       " | parts prefetched %lu (%lu ms) hit %lu wasted %lu | looks %lu: sparse %lu dense %lu, by parts %lu refused %lu, heat %lu\n",
                       np, nd, nparts, nslab, (unsigned long)sps.dm, (unsigned long)sps.pr, (unsigned long)(sps.pr ? sps.ns / 1000u / sps.pr : 0),
                       (unsigned long)sps.hit, (unsigned long)sps.ev, (unsigned long)sps.wb, (unsigned long)sps.wfail, (unsigned long)sps.pm,
                       (unsigned long)sps.fb, (unsigned long)sps.rel, (unsigned long)sps.mv, (unsigned long)sps.shrink,
                       (unsigned long)sps.grow, (unsigned long)sps.gfl, (unsigned long)sps.pf, (unsigned long)(sps.pfns / 1000000u), (unsigned long)sps.pfhit, (unsigned long)sps.pfwaste,
                       (unsigned long)lk.looks, (unsigned long)lk.sparse, (unsigned long)lk.dense, (unsigned long)lk.taken, (unsigned long)lk.refused, (unsigned long)lk.heat);
            }
            if (pfs.pf) printf("anon: prefetch %lu (%lu ms) hit %lu wasted %lu\n", (unsigned long)pfs.pf, (unsigned long)(pfs.ns / 1000000u),
                               (unsigned long)pfs.hit, (unsigned long)pfs.waste);
            if (bg.ev | bg.cheap | bg.sync) printf("anon: bg evict: compressed %lu (%lu ms wall, IRQs on; thread cpu %lu ms) cheap %lu sync %lu raced %lu refused %lu yielded %lu waited %lu, free frames %lu"
                                                   " | zframes %lu compacted %lu, free blocks %lu, lent %lu (migrated %lu, back %lu, no room %lu) | zero-fill backings %lu | TLB flushes: code evictions %lu (saved %lu), commits saved %lu\n",
                                                   (unsigned long)bg.ev, (unsigned long)(bg.ns / 1000000u), (unsigned long)(bg_thd ? thd_get_cpu_time(bg_thd) : 0), (unsigned long)bg.cheap, (unsigned long)bg.sync,
                                                   (unsigned long)bg.raced, (unsigned long)bg.nz, (unsigned long)bg.yield, (unsigned long)bg.held, (unsigned long)frames_free(), (unsigned long)dc_zr_frames(),
                                                   (unsigned long)bg.compact, (unsigned long)dc_zr_free_blocks(), (unsigned long)dc_zr_vlent(), (unsigned long)zls.migr, (unsigned long)zls.take,
                                                   (unsigned long)zls.nroom, (unsigned long)bg.zfill, (unsigned long)tfs.done, (unsigned long)tfs.skip, (unsigned long)tfs.bg);
            if (ad.q | ad.made | ad.cut) printf("anon: ad cut %lu back %lu queued %lu made %lu refused %lu nofit %lu raced %lu | held %lu (%lu KiB) drops %lu | %lu ms, passes skipped (squeeze) %lu\n", (unsigned long)ad.cut, (unsigned long)ad.back, (unsigned long)ad.q,
                             (unsigned long)ad.made, (unsigned long)ad.refused, (unsigned long)ad.nofit, (unsigned long)ad.raced, (unsigned long)ad.cur,
                             (unsigned long)(ad.bytes >> 10), (unsigned long)ad.drops, (unsigned long)ad.ms, (unsigned long)ad.starved);
            l_st = st; l_rs = rs; l_dr = dr; l_rr = rr;
        }
        l_cpu = cpu; l_rns = rns; t0 = t1; l_ma = ma; l_mv = mv;
#else
        raw_line();
#endif
    }
    return NULL;
}
/* dc_vm_note_consumed(va, len): the GS emulation loaded [va, va+len) into VRAM (native texture leaf) and will not read it
 * again except for the 64-byte fingerprint at its ends; backed pages wholly inside become TEX (D=0 from the next miss on; a later store makes them DIRTIED). Census class only. */
uint32_t dc_vm_tex_notes;
void dc_vm_note_consumed(uint32_t va, uint32_t len) {
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->pst || r->ashift != 16 || !len) return;
    uint32_t lo = (va - r->va + 0xFFFFu) & ~0xFFFFu, hi = va - r->va + len;
    if (hi > r->size) hi = r->size;
    hi &= ~0xFFFFu;
    for (uint32_t off = lo; off < hi; off += DC_VM_FRAME)
        if (r->apt[off >> 16] && (r->pst[off >> 16] == PST_CLEAN || r->pst[off >> 16] == PST_NONE)) { r->pst[off >> 16] = PST_TEX; dc_vm_tex_notes++; }
}
static void iwrite(irq_t code, irq_context_t *ctx, void *data) {
    (void)code; (void)data;
    uint32_t va = TEA;
    region_t *r = find(va);
    if (!r || r->kind != K_ANON || !r->pst || r->ashift != 16) { fatal_r(DC_VM_F_OUTSIDE, "initial page write outside tracked ANON", va, ctx); return; }
    uint32_t off = va - r->va;
    if (r->pst[off >> 16] == PST_CLEAN || r->pst[off >> 16] == PST_TEX) {
        r->pst[off >> 16] = PST_DIRTIED; dc_vm_dirtied++;
        if (r->fsi && r->fsi[off >> 16]) base_held(r, off >> 16, 0);   /* the frame no longer holds the file's bytes */
    }
    if (!r->fsi || !r->fsi[off >> 16]) fforget(r, off >> 16);   /* written: no longer what the file gave; with sub-block hashes
                                                                 * the record stays (a later drop keeps the changed ones) */
    if (fref && r->apt[off >> 16] && (fref[fidx(r->apt[off >> 16])] & FR_NZ)) { fref[fidx(r->apt[off >> 16])] &= ~FR_NZ; zs.nzwrite++; }
    tlb_flush_dyn();                                     /* drops the D=0 entry; the retry misses and reloads with D=1 */
}
/* "census <tag>: ..." one line: backed 64 KiB pages by class, and per 1 MiB of PS2 address space: clean/dirtied/other */
void dc_vm_census(const char *tag) {
    unsigned tot[4] = {0, 0, 0, 0}, mb[32][4];
    memset(mb, 0, sizeof mb);
    for (int i = 0; i < nreg; i++) {
        region_t *r = &reg[i];
        if (r->kind != K_ANON || r->ashift != 16 || !r->pst || (r->va >> 20) < 8) continue;
        int dup = 0;
        for (int k = 0; k < i; k++) if (reg[k].apt == r->apt) dup = 1;
        if (dup) continue;
        for (uint32_t pg = 0; pg < r->size >> 16; pg++) if (r->apt[pg]) {
            unsigned c = r->pst[pg], m = ((r->va + (pg << 16)) >> 20) - 8;
            tot[c]++; if (m < 32) mb[m][c]++;
        }
    }
    printf("census %s: backed %u = other %u + clean %u + tex %u + dirtied %u (frames in use %lu, clean notes %lu, dirtied %lu) MiB(o/c/d/t):",
           tag, tot[0] + tot[1] + tot[2] + tot[3], tot[0], tot[1], tot[3], tot[2], (unsigned long)dc_vm_stats.anon_frames_used,
           (unsigned long)dc_vm_clean_notes, (unsigned long)dc_vm_dirtied);
    for (int m = 0; m < 24; m++) if (mb[m][0] + mb[m][1] + mb[m][2] + mb[m][3]) printf(" %d:%u/%u/%u/%u", m + 8, mb[m][0], mb[m][1], mb[m][2], mb[m][3]);
    printf("\n");
    /* per PS2 heap (descriptors D_00877280: +0 base, +4 size), backed pages: other/clean/tex/dirtied, zN pages in the compressed store, nzN resident pages refused by the codec */
    const char *const *hn = heapn;
    printf("census %s heaps:", tag);
    for (int h = 0; h < 12; h++) {
        uint32_t d[2] = {0, 0};
        for (int k = 0; k < 2; k++) { uint32_t pa; if (dc_vm_anon_peek(0x877280u + h * 0x30 + k * 4, &pa) == 1) d[k] = *(volatile uint32_t *)(0x80000000u | pa); }
        unsigned c[4] = {0, 0, 0, 0}, z = 0, nz = 0;
        for (int i = 0; i < nreg && d[1]; i++) {
            region_t *r = &reg[i];
            int dup = 0;
            for (int k = 0; k < i; k++) if (reg[k].apt == r->apt) dup = 1;
            if (dup || r->kind != K_ANON || r->ashift != 16 || !r->pst) continue;
            for (uint32_t pg = 0; pg < r->size >> 16; pg++) {
                uint32_t pv = r->va + (pg << 16);
                if (pv + 0xFFFFu < d[0] || pv >= d[0] + d[1]) continue;
                if (r->apt[pg]) { c[r->pst[pg]]++; if (fref && (fref[fidx(r->apt[pg])] & FR_NZ)) nz++; }
                else if ((r->czh && r->czh[pg]) || (r->rti && r->rti[pg])) z++;
            }
        }
        if (c[0] + c[1] + c[2] + c[3] + z) printf(" %s %u/%u/%u/%u z%u nz%u", hn[h], c[0], c[1], c[3], c[2], z, nz);
    }
    printf("\n");
}
int dc_vm_init(void *frame_pool, unsigned nframes) {
    static frame_t frames[256];
    static int inited;
    if (((uintptr_t)frame_pool & (DC_VM_FRAME - 1)) || nframes > 256 || (nframes && !frame_pool)) return -1;
    if (inited) {                                        /* later call (e.g. dc_cold after dc_psmem): set the pool only */
        for (unsigned i = 0; i < nfr; i++) if (fr[i].region >= 0) return -1;
        int o = irq_disable();
        pool = frame_pool; nfr = nframes; hand = 0; vmf_pool();
        irq_restore(o);
        for (unsigned i = 0; i < nframes; i++) { fr[i].region = -1; fr[i].busy = 0; fr[i].ref = 0; }
        return 0;
    }
    inited = 1;
    if (!(*(volatile uint32_t *)0xFF000010u & 1u))      /* MMUCR.AT off: P0 would hit physical memory untranslated */
        mmu_init_basic();                                /* MMU on, SQ entries wired (62-63); once only (resets KOS static map count) */
    pool = frame_pool; nfr = nframes; fr = frames; hand = 0; vmf_pool();
    for (unsigned i = 0; i < nframes; i++) { fr[i].region = -1; fr[i].busy = 0; fr[i].ref = 0; }
    pager_fpscr = __builtin_sh_get_fpscr();
    int o = irq_disable();
    prev_r = irq_get_handler(EXC_ITLB_MISS);            /* 0x040: ITLB miss and DTLB read miss */
    prev_w = irq_get_handler(EXC_DTLB_MISS_WRITE);
    irq_set_handler(EXC_ITLB_MISS, miss, NULL);
    irq_set_handler(EXC_DTLB_MISS_WRITE, miss, NULL);
    irq_set_handler(EXC_INITIAL_PAGE_WRITE, iwrite, NULL);
    irq_set_handler(IRQ_TRAP_CODE(VM_RESUME_TRAP), resume_trap, NULL);
    {   /* TLB-miss fast path (dc_vm_vbr above): only over the stock KOS vector table */
        extern char irq_vma_table[];
        uint32_t vbr;
        __asm__ volatile("stc vbr,%0" : "=r"(vbr));
        if (vbr == (uint32_t)(uintptr_t)irq_vma_table) __asm__ volatile("ldc %0,vbr" :: "r"(dc_vm_vbr) : "memory");
        else printf("vmem: VBR %08lx is not the KOS table: no TLB-miss fast path\n", (unsigned long)vbr);
    }
    irq_restore(o);
    return 0;
}

int dc_vm_add_direct(uint32_t va, uint32_t phys, uint32_t size, int pgsz, int prot, int cached) {
    uint32_t m = pg_bytes(pgsz) - 1;
    if (nreg >= NREG || (va & m) || (phys & m) || (size & m) || !VA_OK(va, size)) return -1;
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = size; r->pa = phys & 0x1FFFFFFFu; r->kind = K_DIRECT; r->pgsz = (uint8_t)pgsz;
    r->prot = (uint8_t)prot; r->cached = (uint8_t)(cached != 0);
    nreg++;
    return 0;
}

int dc_vm_add_paged(uint32_t va, uint32_t size, dc_vm_fill_fn sync_fill, dc_vm_fill_fn thread_fill, void *arg) {
    if (nreg >= NREG || (va & (DC_VM_FRAME - 1)) || !size || (!sync_fill && !thread_fill) || !VA_OK(va, size)) return -1;
    uint32_t np = (size + DC_VM_FRAME - 1) / DC_VM_FRAME;
    uint16_t *pt = malloc(np * sizeof *pt);
    if (!pt) return -1;
    for (uint32_t i = 0; i < np; i++) pt[i] = NONE;
    region_t *r = &reg[nreg];
    memset(r, 0, sizeof *r);
    r->va = va; r->size = np * DC_VM_FRAME; r->kind = K_PAGED; r->pgsz = DC_VM_64K; r->prot = DC_VM_RO; r->cached = 1;
    r->sync_fill = sync_fill; r->thread_fill = thread_fill; r->part = NULL; r->arg = arg; r->pt = pt;
    nreg++;
    vmf_add_paged(r);                                    /* resident refills in the TLB-miss vector */
    return 0;
}
