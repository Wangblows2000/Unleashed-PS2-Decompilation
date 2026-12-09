/* dc_zram: compressed in-RAM backing store for ANON pages (docs/MEMORY_FIT.md section 17). dc_vmem.c compresses the coldest
 * 64 KiB ANON page into a slot of a "zframe" (a pool frame cut into equal slots, one slot class per zframe) instead of
 * failing when the pool is empty, and decompresses it on the page's next touch. The codec is a small LZ77 (LZ4-style
 * token stream) that scans and matches on 4-byte-aligned words only: ~16K hash probes per 64 KiB. */
#ifndef DC_ZRAM_H
#define DC_ZRAM_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define DC_ZR_PAGE 65536u
#define DC_ZR_MAXLEN (32768u - 4u)   /* largest compressed page kept (slot header 4 bytes) */
#define DC_ZR_ZERO 0xFFFFu           /* handle of an all-zero page: no storage */

/* src: 64 KiB, 4-byte aligned. dst capacity cap. Returns the compressed length, 0 when it does not fit in cap. */
uint32_t dc_lz_compress(const uint8_t *src, uint8_t *dst, uint32_t cap);
void dc_lz_decompress(const uint8_t *src, uint32_t n, uint8_t *dst);   /* writes exactly DC_ZR_PAGE bytes */

/* slab. Handles are 16-bit, never 0 or DC_ZR_ZERO. */
int dc_zr_slot(uint32_t len, uint16_t *h, uint8_t **p);                   /* a free slot of the class for len; 0 = none */
void dc_zr_addframe(uint32_t p1, uint32_t len, uint16_t *h, uint8_t **p); /* turn frame p1 into a zframe of len's class, take slot 0 */
uint8_t *dc_zr_ptr(uint16_t h);
uint32_t dc_zr_free(uint16_t h);          /* frees the slot; returns the P1 frame when its zframe became empty (caller reuses it), else 0 */
uint32_t dc_zr_frames(void);              /* zframes in use */
#ifdef __cplusplus
}
#endif
#endif
