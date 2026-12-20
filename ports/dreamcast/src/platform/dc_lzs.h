#ifndef DC_LZS_H
#define DC_LZS_H
/* 'DCZ3' / 'DCZ4' stream codec (assets/tools/build_dc_afs.py): LZ4 sequences without an entropy stage, the block
 * format of COLD.BIN's CLZ1 pages (src/mem/dc_lzp.c; packer src/mem/tools/coldlz.c compress / compress_opt). A stream
 * decodes to at most 64 KiB, so every 16-bit offset stays inside the stream's own (contiguous) output.
 * Replaces raw DEFLATE for ONEPS2.AFS entries (b190): no Huffman tables, no bit reader, plain copies.
 *
 * Stream: token = literal length (high nibble) | match length - 4 (low nibble), 15 = continued by bytes until one
 * < 255; the literals; then (unless the stream ends after the literals) a 16-bit little-endian offset (1..65535) and
 * the match. No end marker: the caller knows the decoded size. */
#include "dc_inflate.h"   /* dc_inflate_refill: the same input interface */

/* Decodes exactly cap output bytes (cap = the stream's raw size, or less: a head, the decoder stops when out is
 * full). in/in_len is the first input span (may be 0), refill() supplies the rest and is only called when more input
 * is needed. Returns cap, or -1 (corrupt stream, input ended early, refill stopped). Never writes past out + cap,
 * never reads before out. */
long dc_lzs_decode(uint8_t *out, size_t cap, const uint8_t *in, size_t in_len, dc_inflate_refill refill, void *user);
#endif
