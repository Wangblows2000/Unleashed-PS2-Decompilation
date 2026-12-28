/* dc_hwwatch: the one on-screen hang report (dc_hwwatch.c) and the always-on perf line (src/prof/dc_hud.c).
 * Diagnostics only: nothing here changes what the game, DMA, disc, audio or PVR code does. Weak: test ELFs without
 * dc_hwwatch.c / dc_hud.c link without them. */
#pragma once
#include <stdint.h>
/* Paint report lines (and the thread snapshot below them) over the displayed picture; serial too. */
void dc_hw_report(const char *const *l, int n) __attribute__((weak));
/* Paint the FATAL screen (reason, address or 0). Any context, IRQs masked or not; returns with IRQs masked, and the caller
 * must stop. dc_dbgio_tail: console byte `back` from the end of what was written (1 = last), -1 = none. */
void dc_hw_fatal(const char *why, uint32_t addr) __attribute__((weak));
int dc_dbgio_tail(uint32_t back) __attribute__((weak));
/* Name for a wait object in the report (static objects of platform modules; up to 24). */
void dc_hw_name(const void *obj, const char *name) __attribute__((weak));
#define DC_HW_NAME(o, n) do { if (dc_hw_name) dc_hw_name((o), (n)); } while (0)
/* Set once a report is painted: the perf line stops drawing over it. */
__attribute__((weak)) volatile int dc_hw_reported;

/* ---- perf line counters (dc_hud.c reads them once a second) ----
 * Microseconds spent at existing wait points, accumulated by the code that already brackets the wait with timer reads
 * (or one pair of reads added around the wait itself: never per primitive). Weak common definitions: every TU that
 * includes this header shares one copy, so a module links with or without dc_hud.c. Plain += from several threads: a
 * preemption between load and store can drop one sample (diagnostic counters, no lock). */
enum { DCP_PVR,     /* pvr_wait_ready / render done (pvr_ta.c) + dc_dma_wait on the PVR engine (TA / texture DMA) */
       DCP_AICA,    /* dc_dma_wait on the AICA engine (G2 DMA) + CPU G2 copies (spu_memload: G2 FIFO waits) */
       DCP_COLD,    /* .cold code page-ins (dc_cold.c cold_fill: L2 VRAM copy or disc read + decode) */
       DCP_N };   /* disc: dc_disc_stats.busy_us (dc_disc.c raw_read, already timed: drive busy incl. page-in reads) */
__attribute__((weak)) volatile uint32_t dc_perf_us[DCP_N];
__attribute__((weak)) volatile uint32_t dc_perf_upd_n, dc_perf_upd_us, dc_perf_upd_max;   /* game updates, sum / worst us */
__attribute__((weak)) volatile uint32_t dc_perf_skip;   /* frame skip: one picture in so many updates now (dc_gfx_policy.c), 0: no update yet */
__attribute__((weak)) volatile uint32_t dc_perf_rtmo;                                      /* PVR render timeouts since boot */
__attribute__((weak)) volatile uint32_t dc_perf_held, dc_perf_held_why;                 /* scenes not rendered because the TA ran out of room (pvr_ta.c scene_over), and its bits of all of them */
__attribute__((weak)) volatile uint32_t dc_perf_passes, dc_perf_pass_waits, dc_perf_pass_us;   /* scenes gone on with new TA lists (pvr_ta.c ta_pass_begin), those that had to wait for the TA, the longest wait */
/* VRAM faults since boot (perf line field X): texture wrong right after its upload / changed later (src/pvr/ta_texchk.h),
 * L2 page (code, overlay or dropped file page) damaged in VRAM / only misread (dc_cold.c l2_get), PVR DMA that ended at
 * the wrong place (dc_dma.c). Game memory kept in VRAM: line wrong right after its write, written again (dc_zvram.c
 * wr_check); page or part that came back damaged, no good copy left / only misread (dc_zram.c dc_zr_data, dc_vmem.c);
 * line still wrong after 3 rewrites, the page went elsewhere. Scene of which the TA stored less than was sent (src/pvr/ta_itp.h) */
enum { DCV_UPL, DCV_LATE, DCV_L2, DCV_L2RD, DCV_DMA, DCV_ANON, DCV_ANBAD, DCV_ANRD, DCV_ANSTUCK, DCV_TASHORT, DCV_N };
__attribute__((weak)) volatile uint32_t dc_perf_vf[DCV_N];
/* When a SB_ISTERR bit came for the first time since boot (src/pvr/pvr_ta.c dc_holly_new): the new bits, stage and section of the game, the number of the scene that
 * was in the TA (ta_open), its buffer set, passes ended, target (VRAM offset, 0: the display), words of its overflow area and bytes of vertices the TA had stored
 * (its registers; ~0: not usable), and the scene that was being drawn (0: none; bits 1 and 2 are of that one). One entry an interrupt, the first DC_HOLLY_RECS. */
#define DC_HOLLY_RECS 4
typedef struct { uint32_t bits, stage, section, scene, set, pass, tgt, o, v, draws; } dc_holly_rec_t;
extern dc_holly_rec_t dc_holly_rec[DC_HOLLY_RECS] __attribute__((weak));
extern volatile uint32_t dc_holly_recs __attribute__((weak));
__attribute__((weak)) volatile uint32_t dc_perf_vtest;   /* stats builds: read-back self-test at boot (dc_zvram.c): 0 not run, 1 ok, 2 failed */
__attribute__((weak)) volatile uint32_t dc_perf_fifo;    /* CPU bursts to the TA / texture port that found its FIFO not empty (dc_dma.c) */
__attribute__((weak)) volatile uint32_t dc_perf_gd[3];   /* GD-ROM since boot: repeated reads, drive starts, pages wrong after a good read (read again) */
__attribute__((weak)) volatile uint32_t dc_perf_lost;    /* draws that lost their texture for want of VRAM or palette units, blocks freed early (gs_pvr.c) */
/* Microseconds spent in checks that look at a few scenes only (src/pvr/ta_itp.h: about 5 ms each, never in a release): not part of an update's
 * time. The clock updates are timed with stands still meanwhile. */
__attribute__((weak)) volatile uint32_t dc_perf_chk_us;
#define dc_perf_clock() (timer_us_gettime64() - dc_perf_chk_us)
static inline void dc_perf_add(int k, uint32_t us) { dc_perf_us[k] += us; }
/* DCP_PVR by cause (bench table): the TA (its DMA, lists it has not worked off), the render before, the flip before, uploads */
enum { DCW_TA, DCW_REND, DCW_FLIP, DCW_UPL, DCW_N };
__attribute__((weak)) volatile uint32_t dc_perf_pw[DCW_N];
/* bench: DCW_TA by place (pvr_ta.c): a pool chunk still being read, the TA's position registers, the next scene's opening; and list ends sent again */
enum { DCT_POOL, DCT_REG, DCT_OPEN, DCT_N };
__attribute__((weak)) volatile uint32_t dc_perf_ta_at[DCT_N], dc_perf_ta_again;
static inline void dc_perf_pvr(int w, uint32_t us) { dc_perf_us[DCP_PVR] += us; dc_perf_pw[w] += us; }
#ifdef DC_BENCH
void dc_bench_upd(uint32_t us);   /* BENCH=1: dc_bench.c */
#endif
static inline void dc_perf_update(uint32_t us) {   /* one game update took us (dc_gfx_policy.c dc_fskip_flip) */
    dc_perf_upd_n++; dc_perf_upd_us += us;
    if (us > dc_perf_upd_max) dc_perf_upd_max = us;
#ifdef DC_BENCH
    dc_bench_upd(us);
#endif
}
/* The perf line's current text (dc_hud.c; "" before the first second), shown in the hang report too. */
extern const char *dc_hud_text(void) __attribute__((weak));
