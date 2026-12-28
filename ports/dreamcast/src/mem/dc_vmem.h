/* dc_vmem: software-refilled SH-4 TLB with mixed page sizes and demand-paged regions (docs/MEMORY_FIT.md).
 *
 * Regions are registered once at boot; a UTLB miss (instruction or data) on a registered virtual address loads the
 * entry with LDTLB into a replaceable UTLB slot (MMUCR.URC, below KOS's wired static entries) and re-executes the
 * access. Two kinds:
 *  - DIRECT: fixed physical backing (PS2 data window, heap pages, EE uncached alias views, scratchpad). Replaces
 *    wired static entries, so the 64-entry UTLB becomes a cache instead of being full.
 *  - PAGED: backing store (read-only code/data image) loaded on demand into a pool of 64 KiB frames, clock
 *    replacement. SYNC fill runs inside the miss exception (RAM copy / decompression); THREAD fill runs in the
 *    faulting thread's context (the miss redirects the thread to a pager entry, which may block on GD-ROM I/O, then
 *    a trap restores the complete original register context and the access is retried).
 *  - ANON: RW, demand-backed. A page is zero-filled when it is first touched (CPU miss, read or write, in the
 *    exception; or dc_vm_phys, for DMA) and then stays for good: never evicted, never released (stale data may be
 *    read later, docs/MEMORY_FIT.md 11.1). Frames come from the anon pool in touch order. Grain 64 KiB: one 64 KiB
 *    frame per touched page, 64 KiB UTLB entries. Grain 1 MiB (pool large enough, e.g. RAM32): the first touch of a
 *    1 MiB-aligned group takes a whole 1 MiB frame (zero-filled at once) and maps it with one 1 MiB entry, the UTLB
 *    reach of a DIRECT region. Views of the same memory (EE uncached aliases) share the page table (dc_vm_add_alias).
 *    Out of frames is fatal (address reported). Zero fill: movca.l (P1, no memory read) + ocbwb, the lines stay
 *    clean (no later write-back can overwrite data a DMA engine stores); backed for DMA (dc_vm_phys): + ocbp, no line
 *    stays cached, so a CPU read after the DMA sees the engine's data even without a purge by the driver.
 *
 * Rules:
 *  - Exception context: miss handlers touch only P1/P2 memory; SYNC fill callbacks must not touch P0 addresses, block,
 *    or take locks. THREAD fill callbacks run in normal thread context (may block).
 *  - A THREAD-filled page faulted with interrupts masked (SR.IMASK != 0, e.g. inside ps2_di) or with SR.BL set cannot
 *    block: the region must also give a SYNC fill, otherwise the fault is fatal. The same for a fault on a "no-block"
 *    thread (dc_vm_noblock_thread: the dc_disc reader, which would wait for its own page-in). Fatal faults are
 *    reported (reason, address, 64 KiB page, PC, PR, SR, thread) and the system stops (arch_abort) instead of
 *    hanging. (SR.BL=1 at a TLB miss is a hardware reset on the SH-4 and a fault inside a KOS IRQ handler is a KOS
 *    "double fault" panic: neither reaches dc_vmem; tests/mem/pinned.py keeps such code resident.)
 *  - PAGED regions are read-only (writes raise a protection-violation exception = bug).
 *  - Frames are 64 KiB and 64 KiB aligned: P1 and P0 views of a frame share operand/instruction cache index bits, so
 *    no cache synonyms; the I-cache is invalidated after every page-in.
 *  - Game code never runs in a KOS IRQ, so misses never nest inside other exceptions. Hooks that emulate an access: dc_vm_defer. */
#ifndef DC_VMEM_H
#define DC_VMEM_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

enum { DC_VM_1K = 0, DC_VM_4K = 1, DC_VM_64K = 2, DC_VM_1M = 3 };   /* SH-4 page size codes */
enum { DC_VM_RO = 2, DC_VM_RW = 3 };                                 /* PR field (privileged + user) */
#define DC_VM_FRAME (64u << 10)

/* fill one page: dst = P1 frame address, va = page virtual address, len = DC_VM_FRAME; 0 = ok. A thread fill of a region with a part function
 * may copy only the 4 KiB part that holds dc_vm_fault_va and return DC_VM_FILL_PART */
#define DC_VM_PART 4096u
#define DC_VM_FILL_PART 1
typedef int (*dc_vm_fill_fn)(void *dst, uint32_t va, uint32_t len, void *arg);

int dc_vm_init(void *frame_pool, unsigned nframes);   /* pool: nframes x 64 KiB, 64 KiB aligned, P1 (NULL, 0 = DIRECT only).
                                                       * First call registers the handlers; a later call only sets the pool
                                                       * (no paged page resident yet). Turns the MMU on if it is off. */
int dc_vm_add_direct(uint32_t va, uint32_t phys, uint32_t size, int pgsz, int prot, int cached);
int dc_vm_add_paged(uint32_t va, uint32_t size, dc_vm_fill_fn sync_fill, dc_vm_fill_fn thread_fill, void *arg);
/* Partly filled frames (docs/MEMORY_FIT.md 20.12): the part function copies the 4 KiB part at va into its place in `frame`, in the TLB-miss
 * exception or a thread, IRQs masked, without blocking; last: 1 = the frame is whole with it, 2 = the first part of its page in a mixed frame
 * (dc_vm_mix). frame NULL: could it (last 1: into a mixed frame). 0 = ok, else the page comes whole through thread_fill. */
typedef int (*dc_vm_part_fn)(void *frame, uint32_t va, int last);
int dc_vm_set_part(uint32_t va, dc_vm_part_fn part);
void dc_vm_whole(uint32_t va);                         /* fill what is missing of the page's frame, if it has one */
/* ANON: pool = P1 memory, aligned to the grain (DC_VM_64K or DC_VM_1M), bytes a multiple of it; once, before the
 * first ANON region. Region: va and size aligned to the grain's page (64 KiB; with grain 1 MiB a partial group at
 * either end is mapped with 64 KiB entries inside its 1 MiB frame). Returns the region id, -1 on error. */
int dc_vm_anon_pool(void *pool, uint32_t bytes, int grain);
int dc_vm_add_anon(uint32_t va, uint32_t size);
void *dc_vm_anon_carve(uint32_t bytes);   /* platform block (64 KiB aligned, P1) from the ANON pool: its untouched top, else a
                                          * run of free frames, else a run made by evicting pages (compress / drop); overlay
                                          * images, IOP staging, AICA loop buffers. NULL = no pool or no room (KOS heap) */
int dc_vm_anon_release(uint32_t va, uint32_t size);   /* frames of the backed 64 KiB pages wholly inside the range back
                                                         * to the pool (game heap; src/mem/dc_heaprel.c); returns the count */
int dc_vm_anon_uncarve(void *p);          /* 1 = p came from dc_vm_anon_carve and is back in the pool; 0 = not a carve block */
int dc_vm_add_anon4k(uint32_t va, uint32_t size);     /* ANON region of 4 KiB pages and UTLB entries (sparse ranges; pool
                                                       * grain 64 KiB only): 4 KiB slots of the pool's 64 KiB frames, picked
                                                       * with the VA's cache colour (bits 13:12) */
int dc_vm_add_alias(uint32_t va, int region);          /* another view of ANON region `region` (same size and pages) */
/* File-backed ANON pages (docs/MEMORY_FIT.md 17.3, 19.2): a file read into [va, va+len) finished, byte va + k is byte
 * eoff + k of the file's content; wholly covered backed 64 KiB pages become CLEAN (D=0 tracking). With sa != 0 and a refill
 * function set they are file-backed: under frame pressure an unreferenced one is dropped (no compression), and its next
 * touch (CPU miss or dc_vm_phys) re-reads it in the touching thread's context through refill(dst, sa, sb, page offset,
 * tmp1, tmp2) (dst, tmp1, tmp2: 64 KiB P1 frames, 32-byte aligned; 0 = ok). A store makes a page DIRTIED and drops the record. */
typedef int (*dc_vm_refill_fn)(void *dst, uint32_t sa, uint32_t sb, uint32_t eoff, void *tmp1, void *tmp2);
void dc_vm_set_refill(dc_vm_refill_fn fn);
void dc_vm_tcg_self(void);     /* calling thread runs game code without the EE token (the interrupt dispatcher): its fills save it */
void dc_vm_note_file(uint32_t va, uint32_t len, uint32_t sa, uint32_t sb, uint32_t eoff);
void dc_vm_note_write(uint32_t va, uint32_t len);   /* before a transfer that stores into [va, va+len) without TLB exceptions (disc DMA) or a
                                                     * file read: pages lose their file record; DROPPED pages partly inside are re-read
                                                     * first (blocks: caller's thread) */
void dc_vm_note_consumed(uint32_t va, uint32_t len);   /* VRAM upload read [va, va+len): CLEAN pages inside become TEX (census class) */
void dc_vm_zram_report(void);                       /* one "zram:" stats line (compressed ANON store) */
/* Raw tier (docs/MEMORY_FIT.md 19.20): 64 KiB VRAM slots that hold ANON pages the codec refuses, uncompressed (a restore
 * is a copy back). Called by the texture backend thread only (the owner of pvr_mem_*, which has no lock).
 * dc_vm_vraw_grow: once per flip, before dc_cold_l2_grow, with the free VRAM: takes slots for the refused pages the clock
 * found unused (at most 4 a call, leaving DC_VM_VRAW_KEEP free; in play, while pages come back, from the code cache), gives back spare empty ones; returns the slots added.
 * dc_vm_vraw_release: texture pressure: frees slots (empty ones, then copies of resident pages, then pages moved back into
 * RAM frames the clock can give) until `bytes` were released; returns the bytes released. */
#define DC_VM_VRAW_KEEP (320u << 10)
unsigned dc_vm_vraw_grow(uint32_t vram_free);
/* "Not needed for ms": a time alone says nothing once an update of the game takes as long, what every update takes and gives back then goes
 * and comes back in each of them. dc_vm_updates: flips so far (dc_vm_vraw_grow counts them). dc_vm_quiet: ms have passed since the stamps
 * (t: ms, u: dc_vm_updates), in stage play DC_VM_QUIET_UPD flips too, or four times ms. */
#define DC_VM_QUIET_UPD 8u
uint32_t dc_vm_updates(void);
int dc_vm_quiet(uint32_t t, uint32_t u, uint32_t ms);
uint32_t dc_vm_vraw_release(uint32_t bytes);
void dc_vm_census(const char *tag);                 /* one "census" line: backed pages by class (other / clean / dirtied), per MiB */
void dc_vm_anon_report(void);                          /* "vmem: anon ..." line: pages, frames, zero-fill time, misses */
int dc_vm_anon_peek(uint32_t va, uint32_t *pa);        /* diagnostics that scan memory without backing it: -1 = va is not
                                                        * ANON (read it directly), 0 = ANON page not backed (all zero),
                                                        * 1 = backed, *pa = physical address of va */
void dc_vm_flush(void);                                /* drop all dynamic UTLB entries (not the wired ones) */
const volatile uint32_t *dc_vm_apt(uint32_t va);       /* the word that holds the physical address of va's ANON 64 KiB page, 0 while it
                                                        * is not resident: for a repeated look at a few words already read by
                                                        * dc_vm_peek (read the word, the data through P1, the word again); NULL:
                                                        * dc_vm_peek has not read this region yet. Not a use for the clock */
extern uint32_t dc_vm_snap_ser[];                      /* va's page is out and dc_vm_peek has a snapshot of it: s = dc_vm_snap_set(va), else 0. */
unsigned dc_vm_snap_set(uint32_t va);                  /* While dc_vm_snap_ser[s - 1] stays what it was (never 0), the page was not back
                                                        * and not released: what was read of it after both is still its content */
int dc_vm_peek(uint32_t va, void *dst, uint32_t n);    /* copy [va, va+n) without paging: ANON 64 KiB pages that are resident
                                                        * (read through P1: not a use for the clock) or evicted with a snapshot
                                                        * of the lines (kept for lines read here while resident). 0 = copied,
                                                        * 1 = read it normally (pages in; call again to register), -1 = not ANON */

/* Threads that must never block in a page-in, matched by KOS thread label (max 4; e.g. "gdrom" = dc_disc reader). */
int dc_vm_noblock_thread(const char *label);
uint32_t dc_vm_phys(uint32_t va, uint32_t *run);       /* DMA: physical address (DIRECT; PAGED if resident), 0xFFFFFFFF none */
int dc_vm_owns(uint32_t va);                           /* va lies in a DIRECT or PAGED region (its misses are serviced) */
void dc_vm_hold(uint32_t pa, uint32_t n, int on);      /* the frames of a transfer that can outlast the DMA pin (disc reads) */
const void *dc_vm_code_at(uint32_t va);                /* where the 4 KiB at va of a PAGED page lie (P1), NULL: in no frame */
/* For an exception hook that answers the faulting access itself: when the exception returns, the thread runs fn(its saved context, va) and then
 * goes on from that context. A hook must not load from a paged address, the instruction at the saved pc included: the SH-4 goes on running code
 * from its ITLB after the UTLB entry of the page was replaced, so the load misses inside the exception = KOS "double fault" (console, 28 Dec
 * 2026). Flycast's fast MMU keeps replaced entries and never shows it (tests/mem/hwtraptest.c does). */
struct irq_context;
void dc_vm_defer(struct irq_context *ctx, uint32_t va, void (*fn)(struct irq_context *, uint32_t));
int dc_vm_resident(uint32_t va);                       /* the 4 KiB at va of a PAGED page are in a frame (diagnostics/tests) */
/* Pin (on) / unpin (off) the frames of the resident PAGED pages in [va, va+size): the clock never takes a pinned frame.
 * Returns the pages pinned / released; a page that is not resident is skipped (touch it, then pin again), a partly filled one is
 * filled first. At most
 * nframes - DC_VM_PIN_SPARE frames are pinned at a time (the rest serve the other .cold and overlay pages). 6 (i18):
 * with 29 frames (dc_cold.h DC_COLD_FRAMES) 23 pin = the gameplay cluster (~18-21 pages), its VU1 microcode (2), the
 * overlay hot pages (1-2) and dc_cold.c play_hot's pages (pages that keep paging in play); 6 frames rotate for the
 * unpinned .cold and overlay pages (refills from the VRAM L2, ~0.3 ms each). The frames come from the fixed PAGED pool
 * (dc_cold_prealloc), not from ANON: a pin costs no RAM, only one of the frames the clock rotates. */
#define DC_VM_PIN_SPARE 6u
int dc_vm_pin(uint32_t va, uint32_t size, int on);
void *dc_vm_frame_take(void (*out)(void *frame));      /* a frame of the pool for the caller's own work, its page shown to out() first; NULL: none */
void dc_vm_frame_give(void *frame);
void dc_vm_mix(void (*out)(void *frame), uint32_t want);   /* out as above: up to want frames (8 at most, two stay beside the pins) hold 4 KiB parts of many pages from now on; NULL: no longer */
/* Adaptive pins (src/mem/dc_cold.c play_hot, b190). dc_vm_pin_sample: counts, for every pinned PAGED page, the samples in
 * which its code ran in the last few frames (UTLB load since the last two flushes); dc_vm_pin_window: counts to 0.
 * dc_vm_pin_cool: VA of the pinned page with the fewest such samples, at most `max`, skipping the first `skip`; 0 = none. */
uint32_t dc_vm_tlb_gen(void);            /* count of dynamic-translation flushes (one per eviction of a loaded page) */
void dc_vm_pin_sample(void);
void dc_vm_pin_window(void);
uint32_t dc_vm_pin_cool(unsigned max, unsigned skip);
/* VA of the pinned page whose last UTLB load lies furthest back (dc_vm_tlb_gen count), before `gen`, skipping the first `skip`; 0 = none */
uint32_t dc_vm_pin_old(uint32_t gen, unsigned skip);
/* Lent VRAM (plan item A, src/mem/dc_cold.c): an L2-head slot (64 KiB, 32-byte aligned) of a code page pinned for stage
 * play joins the compressed store (lend, 1 = ok); migrate: up to max RAM zframes move into free VRAM, their frames back
 * to ANON (returns how many); reclaim: the slot leaves the store again, 1 = done, 0 = no room now (no compress). Threads. */
int dc_vm_zr_lend(uint32_t a);
unsigned dc_vm_zr_migrate(unsigned max);
int dc_vm_zr_reclaim(uint32_t a);

/* fatal (unserviceable) fault report. Without a hook: printed, then arch_abort(). A hook (tests) that returns
 * nonzero has repaired the faulting context (e.g. skipped the access) and execution resumes from it. */
enum { DC_VM_F_MASKED = 1, DC_VM_F_BL, DC_VM_F_NOBLOCK, DC_VM_F_NOFRAME, DC_VM_F_FILL, DC_VM_F_WRITE, DC_VM_F_OUTSIDE, DC_VM_F_NFAULT };
typedef struct { int reason; const char *why, *thread; uint32_t va, page, pc, pr, sr; } dc_vm_fatal_t;
extern int (*dc_vm_fatal_hook)(const dc_vm_fatal_t *f, void *irq_ctx);   /* irq_ctx: irq_context_t * */
extern dc_vm_fatal_t dc_vm_last_fatal;

typedef struct {
    uint32_t miss_direct, miss_paged_resident, pageins_sync, pageins_thread, evictions, fatal;
    uint64_t sync_fill_ns, thread_fill_ns;
    uint32_t miss_anon, anon_pages, anon_frames_used, anon_frames, anon_dma_backed;   /* ANON: 64 KiB pages backed */
    uint32_t anon_released, anon_frames_hw;   /* ANON: frames given back by dc_vm_anon_release; high water of frames in use */
    uint32_t anon_4k_pages;                                                           /* ANON: 4 KiB pages backed */
    uint64_t anon_zero_ns;
} dc_vm_stats_t;
extern dc_vm_stats_t dc_vm_stats;

#ifdef __cplusplus
}
#endif
#endif
