/* dc_zvram: PVR VRAM for the compressed ANON page store (src/mem/dc_zram.c). docs/MEMORY_FIT.md section 20 (+ 20.1).
 *
 * The VRAM the PVR vertex buffers gave up (src/pvr/gs_pvr.c DC_GS_PVR_VBUF) becomes zframes of the block store: the
 * store fills them before it takes ANON pool frames, so the compressed copies leave main RAM. They are never reaped
 * (they are not pool frames) and dc_zr_ptr gives no direct pointer into them: whole-page decodes gather into the
 * scratch (dc_zr_data: checked against the sum taken when it was stored), partial reads (dc_zr_read) read VRAM directly.
 * i25: one pvr_mem block per zframe, so they can go back under texture pressure: gs_pvr's allocator calls
 * dc_zvram_release after its own texture LRU and the raw tier, before any L2 code slot that costs a disc read
 * (dc_cold_l2_release_keep). A released zframe's blocks move to free blocks elsewhere, pool frames added as needed
 * (src/mem/dc_vmem.c dc_vm_zv_yield). dc_zvram_grow takes them back once per flip, before the raw tier and L2 grow.
 * Access is CPU only, in 32-byte bursts (dc_vramrd.h; every write read back; interrupts masked per 256 B as src/mem/dc_cold.c), never the
 * store queues (TA submission uses them) and never DMA (the store runs with interrupts off, in the TLB-miss handler,
 * and the ch2 queue of src/dma is shared with TA / texture transfers and completes by interrupt). */
#ifndef DC_ZVRAM_H
#define DC_ZVRAM_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define DC_ZV_FRAME 65536u    /* one zframe (= DC_ZR_PAGE: 32 blocks of 2 KiB) */
#define DC_ZV_MAX     32u                     /* zframes at most (2 MiB) */
#define DC_ZV_KEEP    (256u << 10)            /* free VRAM grow leaves to the texture allocators (as the L2 victims) */
#define DC_ZV_BLK     (DC_ZV_FRAME + 64u)     /* VRAM taken per zframe, with the pvr_mem chunk overhead */
#define DC_ZV_STEP    4u                      /* zframes back per grow call at most */
#define DC_ZV_CALM_MS 2000u                   /* no grow this soon after a release */
/* Once, right after pvr_init, before any other VRAM allocation (the texture backend, the .cold L2 slots): `bytes` of
 * texture VRAM become bytes / DC_ZV_FRAME zframes. Returns their number (0: none, the store stays in main RAM). */
uint32_t dc_zvram_init(uint32_t bytes);
uint32_t dc_zvram_frames(uint32_t *a);      /* zframes held, their VRAM addresses into a[DC_ZV_MAX] (32-byte aligned) */
/* Texture backend thread only (the pvr_mem_* owner). release: whole zframes back to VRAM until `bytes` were freed or
 * none can go (no zframe held, no RAM frame for its blocks); returns the bytes freed. grow (once per flip): released
 * zframes come back from free VRAM above DC_ZV_KEEP, DC_ZV_STEP per call, DC_ZV_CALM_MS after the last release, only
 * inside the address range of the boot zframes; after a failed probe, only once vram_free rose DC_ZV_BLK above its
 * lowest value since, or 64 calls later. */
uint32_t dc_zvram_release(uint32_t bytes);
unsigned dc_zvram_grow(uint32_t vram_free);
uint32_t dc_zvram_give(void);  /* the same, the block itself to the caller (dc_cold_l2_take); its address, 0 = none */
unsigned dc_zvram_trim(void);   /* one empty zframe back to VRAM for the code slots (dc_cold_l2_grow); 1 = done */
/* A request of at least DC_ZV_RUN_MIN that KOS refused for fragmentation: adjacent zframes, together at least `bytes`
 * once freed (one chunk), the run with the fewest blocks in use; returns the bytes freed (0: no such run). Same thread. */
#define DC_ZV_RUN_MIN (256u << 10)
uint32_t dc_zvram_release_run(uint32_t bytes);
/* RAM -> VRAM / VRAM -> RAM copies of n bytes, any alignment. write: whole 32-byte bursts only, every line read back and
 * written again while it differs; 1 = the data is in VRAM, 0 = a line stayed wrong (keep the source). read: as it comes,
 * the caller has a sum. read2: for bytes without a sum of their own, read until two reads agree. */
int dc_zvram_write(void *vdst, const void *src, uint32_t n);
void dc_zvram_read(void *dst, const void *vsrc, uint32_t n);
void dc_zvram_read2(void *dst, const void *vsrc, uint32_t n);
#ifdef __cplusplus
}
#endif
#endif
