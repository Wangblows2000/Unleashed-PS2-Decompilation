/* Texture check (stats builds; included by pvr_ta.c): is a texture's VRAM still what was uploaded? Flycast finishes a
 * DMA inside its start write and has no bus rules, so a transfer the console damages looks right there; this reads the
 * VRAM back on the console.
 * rec_vram (gs_pvr.c) hands every upload over: 8 lines of 32 B spread over the data (the offset changes per upload) are
 * summed from the SOURCE. At the end of the frame, with the DMA queue empty, the same lines are read from VRAM:
 *   "texture bad after upload"  the first look, same frame: the transfer itself went wrong;
 *   "texture changed later"     it was right once and nobody freed it: something wrote over it.
 * One older texture is looked at again per frame. pvr_mem_free (dc_pvrmem.c) forgets a block. ~2 us per upload and
 * ~5 us per look. dc_texchk_poke (test pads): 1 damages a new texture before its first look, 2 an old one. */
#ifndef DC_NOSTATS
#include "../mem/dc_vramrd.h"
#define TK_N 64u                            /* direct mapped by block address: the newest upload of a slot wins */
#define TK_L 8u
static struct { uint32_t blk, dst, n, ph, sum; uint8_t fresh; } tk_e[TK_N];
static uint32_t tk_cnt, tk_rr, tk_new, tk_looks, tk_bad_up, tk_bad_late;
volatile uint32_t dc_texchk_poke;
static inline unsigned tk_slot(uint32_t a) { return ((a & 0x7FFFFFu) >> 5) * 2654435761u >> 26; }
static inline uint32_t tk_line(uint32_t n, uint32_t ph, uint32_t i) {   /* byte offset of sampled line i of an n-byte texture */
    const uint32_t step = n / 32 > TK_L ? n / 32 / TK_L : 1;
    return ((i * step + ph % step) % (n / 32)) * 32;
}
static inline uint32_t tk_mix(uint32_t h, const uint32_t *w) { for (int k = 0; k < 8; k++) h = (h << 5 | h >> 27) + w[k]; return h; }
void dc_texchk_upload(const void *blk, const void *dst, const void *src, uint32_t n) {
    if (n < 32 || ((uintptr_t)src & 3)) return;
    const uint32_t b = (uint32_t)(uintptr_t)blk, ph = tk_cnt++ * 7919u;
    const unsigned s = tk_slot(b);
    uint32_t h = 0;
    for (uint32_t i = 0; i < TK_L; i++) h = tk_mix(h, (const uint32_t *)((const uint8_t *)src + tk_line(n, ph, i)));
    const int o = irq_disable();
    tk_new += !tk_e[s].fresh;
    tk_e[s].blk = b; tk_e[s].dst = (uint32_t)(uintptr_t)dst; tk_e[s].n = n; tk_e[s].ph = ph; tk_e[s].sum = h; tk_e[s].fresh = 1;
    irq_restore(o);
}
void dc_texchk_free(uint32_t blk) {         /* interrupts masked (pvr_mem_free) */
    const unsigned s = tk_slot(blk);
    if (tk_e[s].blk != blk) return;
    tk_new -= tk_e[s].fresh; tk_e[s].blk = 0; tk_e[s].fresh = 0;
}
static void tk_look(unsigned s) {
    static uint32_t ln[8] __attribute__((aligned(32)));
    const int fresh = tk_e[s].fresh;
    const uint32_t dst = tk_e[s].dst, n = tk_e[s].n;
    if (dc_texchk_poke == (fresh ? 1u : 2u)) { *(volatile uint32_t *)(uintptr_t)(dst + tk_line(n, tk_e[s].ph, 3)) ^= 0x00FF00FFu; dc_texchk_poke = 0; }
    uint32_t h = 0;
    for (uint32_t i = 0; i < TK_L; i++) {
        const int o = irq_disable();
        dc_vram_rd_lines(ln, (const void *)(uintptr_t)(dst + tk_line(n, tk_e[s].ph, i)), 1);
        irq_restore(o);
        h = tk_mix(h, ln);
    }
    tk_looks++; tk_new -= (uint32_t)fresh; tk_e[s].fresh = 0;
    if (h == tk_e[s].sum) return;
    tk_e[s].blk = 0;                        /* one report per upload */
    dc_perf_vf[fresh ? DCV_UPL : DCV_LATE]++;
    if (fresh) guard_line(++tk_bad_up, "texture bad after upload (vram bytes)", dst, n, 0);
    else guard_line(++tk_bad_late, "texture changed later (vram bytes)", dst, n, 0);
}
static void tk_frame(void) {
    static uint32_t eb;
    if (dc_dma_stats.end_bad != eb) { eb = dc_dma_stats.end_bad; guard_line(eb, "DMA ended wrong (SAR2 - start, TCR2, bytes)", dc_dma_stats.end_sar, dc_dma_stats.end_tcr, dc_dma_stats.end_len); }
    { static uint32_t te; const uint32_t x = dc_dma_stats.ta_err[0] + dc_dma_stats.ta_err[1]; if (x != te) { te = x; guard_line(x, "TA error (FIFO overflows, illegal parameters)", dc_dma_stats.ta_err[0], dc_dma_stats.ta_err[1], 0); } }
    { static uint32_t js; if (ip.bad != js) { js = ip.bad; guard_line(js, "TA stored less than was sent (bytes short, at least)", ip.bad_by, 0, 0); } }
    if (dc_dma_busy(DC_DMA_PVR)) return;
    for (unsigned s = 0; tk_new && s < TK_N; s++) if (tk_e[s].fresh) tk_look(s);
    for (unsigned k = 0; k < TK_N; k++) { const unsigned s = tk_rr++ % TK_N; if (tk_e[s].blk) { tk_look(s); break; } }
}
void dc_texchk_report(void) {
    printf("TEXCHK: uploads %lu looks %lu | bad after upload %lu, changed later %lu | L2 damaged %lu, misread %lu | DMA end wrong %lu (%lu at the start, SAR2 never moved) | "
           "game memory: lines rewritten %lu, not repaired %lu, came back damaged %lu, misread %lu | self-test %s | "
           "SQ to the TA / texture port %lu: waited for a DMA %lu, all DMA waits at 200 MB/s %lu ms, FIFO not empty %lu (stuck %lu); DMA held for a burst %lu | "
           "scenes compared with the TA's position %lu, short %lu, no reading %lu, most bytes left out %lu\n",
           (unsigned long)tk_cnt, (unsigned long)tk_looks, (unsigned long)tk_bad_up, (unsigned long)tk_bad_late,
           (unsigned long)dc_perf_vf[DCV_L2], (unsigned long)dc_perf_vf[DCV_L2RD], (unsigned long)dc_perf_vf[DCV_DMA], (unsigned long)dc_dma_stats.end_start,
           (unsigned long)dc_perf_vf[DCV_ANON], (unsigned long)dc_perf_vf[DCV_ANSTUCK], (unsigned long)dc_perf_vf[DCV_ANBAD], (unsigned long)dc_perf_vf[DCV_ANRD],
           dc_perf_vtest == 1 ? "ok" : dc_perf_vtest ? "FAILED" : "not run",
           (unsigned long)dc_dma_stats.sq4, (unsigned long)dc_dma_stats.sq4_wait, (unsigned long)dc_dma_stats.model_us / 1000u,
           (unsigned long)dc_dma_stats.sq4_fifo, (unsigned long)dc_dma_stats.sq4_fifo_stuck, (unsigned long)dc_dma_stats.sq4_hold,
           (unsigned long)ip.scenes, (unsigned long)ip.bad, (unsigned long)ip.noread, (unsigned long)ip.max_maybe);
}
#else
#define tk_frame() ((void)0)
#endif
