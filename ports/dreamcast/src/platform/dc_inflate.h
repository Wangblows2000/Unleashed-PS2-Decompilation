#ifndef DC_INFLATE_H
#define DC_INFLATE_H
/* Raw DEFLATE (RFC 1951) decoder for compressed disc entries. Table-driven
 * Huffman decode; whole-buffer API. Returns bytes written or -1 on error. */
#include <stddef.h>
#include <stdint.h>
long dc_inflate(uint8_t *out, size_t out_cap, const uint8_t *in, size_t in_len);
#endif
