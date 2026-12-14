/* VMU save backend: shared helpers (portable C, host-testable; no KOS dependency).
 * - vmu_lz_*: byte-oriented LZSS used for save containers. Stream: control byte (8 flags, LSB first, 1 = match),
 *   literal = 1 byte, match = 2 bytes {off-1 low 8 | (off-1 high 4) << 12 | (len-3) << 8} with off 1..4096 and
 *   len nibble 15 = "extended": one more byte adds 0..255 (len 18..273). lng != 0 (container version 2): an extension
 *   byte 255 is followed by a u16 (LE) instead, len 273 + u16 (up to 65,808: a save's zero regions cost 5 bytes per
 *   64 KiB instead of 3 per 273 B). The decoder is fully bounds-checked.
 * - vmu_crc32: CRC-32 (IEEE, reflected 0xEDB88320, init/xorout 0xFFFFFFFF) for container integrity.
 * - vmu_crc16: CRC-16/XMODEM as used by the VMS file header (Dreamcast BIOS file manager). */
#ifndef VMU_UTIL_H
#define VMU_UTIL_H
#include <stddef.h>
#include <stdint.h>

/* Worst-case output size of vmu_lz_compress for n input bytes (callers store raw when compression does not pay). */
#define VMU_LZ_BOUND(n) ((n) + (n) / 8 + 16)
/* Returns compressed length, or 0 when the output would not be smaller than cap bytes. */
size_t vmu_lz_compress(const uint8_t *in, size_t n, uint8_t *out, size_t cap, int lng);
/* The same with caller-supplied match tables: work = VMU_LZ_WORK bytes, 4-byte aligned. */
#define VMU_LZ_WORK (4u * (4096u + 4096u))
size_t vmu_lz_compress_ws(const uint8_t *in, size_t n, uint8_t *out, size_t cap, void *work, int lng);
/* Returns 0 on success (exactly outlen bytes produced, all input consumed), -1 on malformed input. */
int vmu_lz_decompress(const uint8_t *in, size_t n, uint8_t *out, size_t outlen, int lng);

uint32_t vmu_crc32(uint32_t crc, const void *p, size_t n);   /* start with crc = 0 */
uint16_t vmu_crc16(uint16_t crc, const void *p, size_t n);   /* start with crc = 0 */

static inline uint32_t vmu_rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static inline uint16_t vmu_rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static inline void vmu_wr32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }
static inline void vmu_wr16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
#endif
