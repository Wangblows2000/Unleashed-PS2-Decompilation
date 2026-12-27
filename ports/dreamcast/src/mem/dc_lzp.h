/* COLD.BIN page compression (integration17): per-64 KiB-page LZ blocks (LZ4 sequence format), decoded in place in the
 * page's own frame. Packer: src/mem/tools/coldlz.c (build time). Format and reader: dc_lzp.c. */
#ifndef DC_LZP_H
#define DC_LZP_H
#include <stdint.h>

#define DC_LZP_PAGE  0x10000u
#define DC_LZP_SIDE  256u             /* in place: the input's last bytes move to a stack buffer this big first */
#define DC_LZP_MAGIC 0x315A4C43u      /* "CLZ1" */
#define DC_LZP_RAW   0x80000000u      /* index flag: page stored plain (read straight into the frame) */

/* COLD.BIN "CLZ1" layout (all little-endian; sectors of 2048 bytes from the file start):
 *   sectors 0..hdr_sct-1: u32 magic, plain_size, npages, hdr_sct; then npages x { u32 sct, u32 info }
 *     info = csize | DC_LZP_RAW for a plain page (csize = its plain length), else csize = compressed length;
 *     pages are stored in order, back to back (page p + 1 starts where page p ends)
 *   a compressed page: ceil(csize / 2048) sectors at sct, the block at their END (front padding), so a read of those
 *   sectors into frame + PAGE - nsct * 2048 puts the block's last byte at the frame's last byte
 *   a plain page: its bytes at the start of its sectors (read into the frame start) */
typedef struct { uint32_t magic, plain_size, npages, hdr_sct; } dc_lzp_hdr;
typedef struct { uint32_t sct, info; } dc_lzp_ent;

/* Decode one block: in[0..ilen) -> out[0..olen), exactly olen bytes (never a byte past out + olen), or -1 (corrupt).
 * In place (side = a DC_LZP_SIDE-byte buffer): in + ilen == out + DC_LZP_PAGE (the block at the frame's end); when
 * fewer than DC_LZP_SIDE input bytes remain the decoder moves them to side and reads them there. The packer stores a
 * page compressed only if, before that point, no sequence writes output at or past its next unread input byte
 * (coldlz.c inplace_ok, plus a decode of the frame layout). side = NULL: in and out must not overlap. */
int dc_lzp_decode(uint8_t *out, uint32_t olen, const uint8_t *in, uint32_t ilen, uint8_t *side);

#ifndef DC_LZP_HOST
#include "../platform/dc_disc.h"
/* f: COLD.BIN opened with dc_disc_open. Returns 1 for a CLZ1 file of a plain_size-byte image (index loaded and
 * checked), 0 for the plain image itself (f->size == plain_size), -1 otherwise (stale / unreadable). */
int dc_lzp_open(const dc_disc_file *f, uint32_t plain_size);
/* Page `page` into the 64 KiB frame `frame` (32-byte aligned, P1): its sectors in one read (urgent: front of the
 * dc_disc queue, a page-in), then decoded in place; bytes past the image's end zeroed. Returns the sectors read, -1 on a
 * read or decode error. Plain image: one read of the page's sectors into the frame, as before CLZ1. */
int dc_lzp_read_page(const dc_disc_file *f, uint32_t page, void *frame, int urgent);
/* The same in two halves, for a caller that does not wait: queue the page's read (0, or -1 with nothing queued); when r->state is
 * DC_DISC_REQ_OK, decode it in place (sectors read, or -1). */
int dc_lzp_page_submit(const dc_disc_file *f, uint32_t page, void *frame, dc_disc_req *r);
int dc_lzp_page_finish(uint32_t page, void *frame);
/* a page's sectors on the disc, 0 when it is stored plain; who wants them as they are (called by page_finish before it decodes); and the decode
 * alone, for sectors that somebody put back at the frame's end */
uint32_t dc_lzp_packed(uint32_t page);
extern void (*dc_lzp_got)(uint32_t page, const uint8_t *data, uint32_t bytes);
int dc_lzp_page_unpack(uint32_t page, void *frame);
/* Pages [first, first + n) for a bulk fill (L2 head at boot): their sectors in as few reads as fit in `stage`
 * (stage_size bytes, 32-byte aligned), each page decoded into `frame` (a full plain page is passed in the stage) and
 * handed to put(page, data, u). Returns the pages delivered (fewer than n after a read or decode error). */
uint32_t dc_lzp_read_pages(const dc_disc_file *f, uint32_t first, uint32_t n, uint8_t *stage, uint32_t stage_size,
                           uint8_t *frame, void (*put)(uint32_t page, const uint8_t *data, void *u), void *u);
/* since boot: pages decoded (compressed / stored plain), decode time, sectors read and the plain image's sectors for them */
typedef struct { uint32_t pages, raw, dec_us, sct, plain_sct; } dc_lzp_stats_t;
extern dc_lzp_stats_t dc_lzp_stats;
#endif
#endif
