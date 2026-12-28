/* dc_pvrmem: the port's PVR texture-VRAM allocator (src/mem/dc_pvrmem.c). It replaces KOS's pvr_mem_* (weak symbols in
 * libkallisti: pvr_mem.c over dlmalloc, pvr_mem_core.c) for the whole game link.
 *
 * Why: the VRAM tenants (textures and screen-capture targets of src/pvr/gs_pvr.c, the .cold L2 code slots of
 * src/mem/dc_cold.c, the zvram zframes of src/mem/dc_zvram.c, the raw ANON tier of src/mem/dc_vmem.c, the movie
 * textures) took their blocks from one dlmalloc heap in arrival order, so 64 KiB tenant slots sat between textures and
 * large requests failed with enough VRAM free (b199p: 131 KiB textures refused with 200-320 KiB free; every refusal a
 * KOS "out of PVR memory" line). dlmalloc has no largest-free query, so callers could only find out by failing.
 * What: two-ended placement plus an exact contiguity query.
 *  - pvr_mem_malloc (textures, render targets, movie textures): lowest address that fits (first fit by address).
 *  - dc_pvrmem_alloc_top (64 KiB tenant frames and the L2 head): highest address that fits. The tenants stack down
 *    from the top, the textures up from the bottom; the tenants give back their lowest slots first (dc_cold.c
 *    l2_release, dc_vmem.c rt_victim), which widens the free gap between the two stacks.
 *  - dc_pvrmem_largest: the largest contiguous free block. Every caller checks it before allocating, so no request
 *    fails; a pvr_mem_malloc that still finds no hole is counted and logged ("pvrmem: ... refused").
 *  - dc_pvrmem_alloc_code: alloc_top for the victim slots of the code cache, counted apart, so that dc_pvrmem_other_peak
 *    says how much VRAM everything else needed at once since the last call: the cache takes the rest (dc_cold_l2_grow).
 * Blocks carry no header in VRAM (sizes live in a RAM table): adjacent blocks are exactly their size apart. Addresses
 * are 32-byte aligned P2 VRAM addresses in [PVR_RAM_INT_BASE + texture base, PVR_RAM_INT_TOP), as KOS returned.
 * Any thread; each call masks interrupts for its table walk (at most a few hundred entries). */
#ifndef DC_PVRMEM_H
#define DC_PVRMEM_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* weak for the users: harnesses that link a backend without this file keep KOS's allocator (DC_PVRMEM_TOP / _FITS
 * fall back); dc_pvrmem.c itself defines them strong */
#ifdef DC_PVRMEM_IMPL
#define DC_PVRMEM_WEAK
#else
#define DC_PVRMEM_WEAK __attribute__((weak))
#endif
DC_PVRMEM_WEAK void *dc_pvrmem_alloc_top(uint32_t bytes);   /* NULL when no hole fits (a probe: not counted as refused) */
DC_PVRMEM_WEAK void *dc_pvrmem_alloc_code(uint32_t bytes);  /* the same, a code cache slot */
DC_PVRMEM_WEAK int dc_pvrmem_trim(void *p, uint32_t bytes);   /* block p keeps its first bytes, the rest goes back; 0: not done */
DC_PVRMEM_WEAK void dc_pvrmem_not_code(void *p);            /* a code cache slot given to another tenant */
DC_PVRMEM_WEAK void dc_pvrmem_is_code(void *p);             /* a block of another tenant given to the code cache */
DC_PVRMEM_WEAK uint32_t dc_pvrmem_other_peak(uint32_t *now);   /* most bytes held by all but the code slots since the last call; now: held now */
DC_PVRMEM_WEAK uint32_t dc_pvrmem_largest(void);
DC_PVRMEM_WEAK unsigned dc_pvrmem_span(uint32_t bytes, uint32_t size, const uint32_t *blk, const uint32_t *use, unsigned n, unsigned *first);   /* cheapest run of these blocks that makes a hole of bytes */
DC_PVRMEM_WEAK void dc_pvrmem_report(void);                 /* one "pvrmem:" serial line; the window peaks restart */
#define DC_PVRMEM_TOP(n) (dc_pvrmem_alloc_top ? dc_pvrmem_alloc_top(n) : pvr_mem_malloc(n))
#define DC_PVRMEM_CODE(n) (dc_pvrmem_alloc_code ? dc_pvrmem_alloc_code(n) : DC_PVRMEM_TOP(n))
#define DC_PVRMEM_FITS(n) (dc_pvrmem_largest ? dc_pvrmem_largest() >= (uint32_t)(n) : 1)
#ifdef __cplusplus
}
#endif
#endif
