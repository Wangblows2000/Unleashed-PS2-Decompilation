#ifndef DC_INFLATE_H
#define DC_INFLATE_H
/* Raw DEFLATE (RFC 1951) decoder for compressed disc entries ('DCZ1', see assets/tools/build_dc_afs.py).
 * Reentrant (all state in the caller's context), table-driven Huffman decode, whole-output buffer (back
 * references are read from the output, so the output must hold the whole entry).
 * Input can be supplied incrementally: when the current input span is used up the decoder calls refill(),
 * which may block (the async loader waits there for the next GD-ROM DMA chunk). */
#include <stddef.h>
#include <stdint.h>

/* Next input span. Return 0 and set the span pointer and length (n > 0) to continue, nonzero to stop (end of data, error, cancel). */
typedef int (*dc_inflate_refill)(void *user, const uint8_t **p, size_t *n);

typedef struct {
    _Alignas(8) int16_t fast[1 << 10];       /* (sym << 4) | len, -1 = code longer than 10 bits. 8-aligned: build()'s */
    uint16_t count[16], sym[320];            /* memset(fast, 0xFF, 0x800) then takes shz_memset8 (dc_memfast.c) */
    uint16_t fbits, fmask, pad_[2];          /* fast[] index bits = the longest code, at most 10 (first 1 << fbits used) */
} dc_inflate_huf;
_Static_assert(sizeof(dc_inflate_huf) % 8 == 0, "dc_inflate_huf: array elements must stay 8-aligned");

typedef struct {
    dc_inflate_huf lit, dist, cl;            /* ~8 KiB: keep off small stacks */
    void (*yield)(void);                     /* optional: called about every yield_bytes of output (background */
    uint32_t yield_bytes;                    /*  decoders let woken higher-priority threads run at once) */
} dc_inflate_ctx;

/* Whole-buffer API (unchanged contract): bytes written or -1 on error. Uses a stack context (~8 KiB). */
long dc_inflate(uint8_t *out, size_t out_cap, const uint8_t *in, size_t in_len);

/* Incremental-input API: decodes until the final block; in/in_len is the first span (may be 0), refill() supplies
 * the rest. Returns bytes written or -1 (corrupt stream, output overflow, refill stopped early). */
long dc_inflate_ex(dc_inflate_ctx *c, uint8_t *out, size_t out_cap, const uint8_t *in, size_t in_len,
                   dc_inflate_refill refill, void *user);
/* First cap output bytes of a stream (stops when out is full, no error): page re-reads of 64 KiB-chunked entries
 * (cri_adxf_dc.c adxf_refill). Bytes produced or -1. */
long dc_inflate_head(dc_inflate_ctx *c, uint8_t *out, size_t cap, dc_inflate_refill refill, void *user);
#endif
