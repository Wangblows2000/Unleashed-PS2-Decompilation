/* dc_zram: compressed in-RAM backing store for ANON pages (docs/MEMORY_FIT.md section 17). dc_vmem.c compresses the coldest
 * 64 KiB ANON page into 2 KiB blocks of "zframes" (pool frames cut into 32 blocks) instead of
 * failing when the pool is empty, and decompresses it on the page's next touch. The codec is a word LZ77 (format in
 * dc_zram.c): literal words and control bytes in two streams, matches of >= 2 words, a 512-word probe rejects
 * incompressible pages (textures, audio, compressed data) before any LZ work. Storage: chains of 2 KiB blocks in zframes.
 * "zram: rate" serial line every ~2 s. */
#ifndef DC_ZRAM_H
#define DC_ZRAM_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define DC_ZR_PAGE 65536u
#define DC_ZR_MAXLEN 32768u          /* largest compressed page kept (the gather / compress scratch is 32 KiB) */
#define DC_ZR_ZERO 0xFFFFu           /* handle of an all-zero page: no storage */
#define DC_ZR_NENT 512u              /* handles are below this */
#define DC_ZR_BLOCK 2048u            /* block store unit: a handle takes ceil(len / DC_ZR_BLOCK) blocks */
#define DC_ZR_META 14336u            /* block store metadata bytes (dc_zr_init): 192 zframes x 32 blocks x 2 + handles x 4 */

/* src: 64 KiB, 4-byte aligned (may be read up to 4 bytes past its end: on the DC the next frame / a RAM mirror).
 * dst: 4-byte aligned, capacity cap. Returns the compressed length (a multiple of 4), 0 when it does not fit in cap. */
uint32_t dc_lz_compress(const uint8_t *src, uint8_t *dst, uint32_t cap);
/* src: 4-byte aligned block of n bytes as returned by dc_lz_compress; writes exactly DC_ZR_PAGE bytes to dst (4-byte
 * aligned; on SH-4 its cache lines are allocated with movca.l, so dst must be cacheable or plain memory) */
void dc_lz_decompress(const uint8_t *src, uint32_t n, uint8_t *dst);
/* the same codec over `bytes` of src (a multiple of 32, <= DC_ZR_PAGE; dc_vmem.c page patches: one 4 KiB sub-block),
 * no probe, matches inside the range; the decoder writes exactly `bytes` to dst (same rules as above) */
uint32_t dc_lz_compress_n(const uint8_t *src, uint32_t bytes, uint8_t *dst, uint32_t cap);
/* A compress running with IRQs on (dc_vmem.c anon_evict) sets dc_lz_yield: called about every 4 KiB of input, nonzero
 * stops it -- the call returns 0 and sets dc_lz_aborted (cleared by the caller), so another thread waits ~0.1 ms, not a
 * whole page. */
extern uint8_t dc_lz_why;      /* last refusal of dc_lz_compress: 1 = no word repeats (probe), 2 = over the cap */
extern uint16_t dc_lz_est;     /* why 2: projected compressed size, KiB */
extern int (*dc_lz_yield)(void);
extern int dc_lz_aborted;
void dc_lz_decompress_n(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t bytes);
/* a damaged block: reads only src[0, n), writes exactly `bytes`; right up to the damage, zero from where nothing can be decoded */
void dc_lz_decompress_bad(const uint8_t *src, uint32_t n, uint8_t *dst, uint32_t bytes);

/* block store: a compressed page is a chain of 2 KiB blocks in zframes (pool frames given with dc_zr_addframe).
 * Handles are 16-bit, never 0 or DC_ZR_ZERO. IRQs off / exception context (no locking). */
int dc_zr_init(void *meta, uint32_t bytes);               /* metadata area (P1, 4-byte aligned, >= DC_ZR_META); 0 ok */
int dc_zr_fits(uint32_t len);                             /* the free blocks hold len bytes */
uint16_t dc_zr_put(const uint8_t *src, uint32_t len);     /* copy len bytes into blocks; 0 = no room (dc_zr_fits) */
void dc_zr_addframe(uint32_t p1);                         /* frame p1 becomes a zframe of free blocks */
uint32_t dc_zr_len(uint16_t h);
/* h's bytes: in place when consecutive in RAM, else gathered into tmp (len bytes). What came out of VRAM is checked against
 * the sum dc_zr_put took and read again when it differs (perf line field X: misread / damaged). *bad = 1: damaged, there is
 * no good copy: the bytes as they are, for dc_lz_decompress_bad only (the fast decoders trust their input). */
const uint8_t *dc_zr_data(uint16_t h, uint8_t *tmp, int *bad);
uint32_t dc_zr_get(uint16_t h, uint8_t *dst);             /* the bytes into dst (contiguous), as they are; returns the length */
const uint8_t *dc_zr_ptr(uint16_t h);                     /* h's bytes when its blocks are consecutive in one zframe (no gather), else NULL */
void dc_zr_read(uint16_t h, uint32_t off, uint8_t *dst, uint32_t n);   /* bytes [off, off + n) of h's data (within its length), not
                                                           * checked: the caller has a sum of the part (dc_vmem.c sp_decode) */
void dc_zr_free(uint16_t h);
uint32_t dc_zr_reap(void);                                /* P1 frame of a zframe with no block in use (taken out), 0 = none */
uint32_t dc_zr_frames(void);              /* pool frames in use as zframes (main RAM; VRAM zframes: dc_zr_vblocks) */
uint32_t dc_zr_vblocks(uint32_t *total);  /* blocks in use in the VRAM zframes (src/mem/dc_zvram.c); *total = all of them */
uint32_t dc_zr_free_blocks(void);         /* free blocks, VRAM zframes included */
int dc_zr_compact(void);                  /* empty the emptiest pool zframe into the others (VRAM first); 1 = done (dc_zr_reap);
                                           * 0 while a VRAM yield is emptying a zframe (dc_zr_excl) */
int dc_zr_excl(void);                     /* 1 = a VRAM yield is emptying a zframe (dc_zr_vyield until it leaves / dc_zr_vabort) */
int dc_zr_vlend(uint32_t a);              /* lent VRAM zframe at a joins the store (texture yields never take it); 1 = ok */
uint32_t dc_zr_vtake(uint32_t a, uint32_t *need);   /* lent zframe a out of the store: a, or 0 (*need: blocks missing, as vyield) */
uint32_t dc_zr_vlent(void);               /* lent zframes in the store */
/* VRAM zframes under texture pressure (i25, src/mem/dc_zvram.c via dc_vmem.c dc_vm_zv_yield; IRQs off): vyield empties
 * one and takes it out (its address; 0 + *need = blocks missing elsewhere, add pool zframes and call again; 0 + *need 0 =
 * none left), vabort drops the pending one, vadd puts one (back) in (0 = no slot). */
uint32_t dc_zr_vyield(uint32_t *need);
uint32_t dc_zr_vused(uint32_t a);         /* blocks in use in the zvram zframe at a (~0u: not one) */
uint32_t dc_zr_vyield_at(uint32_t a, uint32_t *need);   /* dc_zr_vyield for the zvram zframe at a (dc_zvram_release_run) */
void dc_zr_vabort(void);
int dc_zr_vadd(uint32_t a);
#ifdef __cplusplus
}
#endif
#endif
