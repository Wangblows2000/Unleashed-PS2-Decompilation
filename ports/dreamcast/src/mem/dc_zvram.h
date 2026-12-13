/* dc_zvram: PVR VRAM for the compressed ANON page store (src/mem/dc_zram.c). docs/MEMORY_FIT.md section 20.
 *
 * The VRAM the PVR vertex buffers gave up (src/pvr/gs_pvr.c DC_GS_PVR_VBUF) becomes fixed zframes of the block store:
 * the store fills them before it takes ANON pool frames, so the compressed copies leave main RAM. They are never
 * reaped (they belong to the store for the whole run, not to the pool) and dc_zr_ptr gives no direct pointer into
 * them: whole-page decodes gather into the scratch, partial reads (dc_zr_read) read VRAM directly.
 * Access is CPU only, 64-bit (fmov.d, 32 B per step, interrupts masked per 256 B as src/mem/dc_cold.c), never the
 * store queues (TA submission uses them) and never DMA (the store runs with interrupts off, in the TLB-miss handler,
 * and the ch2 queue of src/dma is shared with TA / texture transfers and completes by interrupt). */
#ifndef DC_ZVRAM_H
#define DC_ZVRAM_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define DC_ZV_FRAME 65536u    /* one zframe (= DC_ZR_PAGE: 32 blocks of 2 KiB) */
/* Once, right after pvr_init, before any other VRAM allocation (the texture backend, the .cold L2 slots): `bytes` of
 * texture VRAM become bytes / DC_ZV_FRAME zframes. Returns their number (0: none, the store stays in main RAM). */
uint32_t dc_zvram_init(uint32_t bytes);
uint32_t dc_zvram_frames(uint32_t *base);   /* zframes, base = the first one (VRAM, 64-bit area, 32-byte aligned) */
/* RAM -> VRAM / VRAM -> RAM copies of n bytes. Any alignment; 8-aligned pairs take the 64-bit path. */
void dc_zvram_write(void *vdst, const void *src, uint32_t n);
void dc_zvram_read(void *dst, const void *vsrc, uint32_t n);
#ifdef __cplusplus
}
#endif
#endif
