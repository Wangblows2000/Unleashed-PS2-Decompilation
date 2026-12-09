/* SE bank wave pack SEBANK.BIN (docs/AICA.md "SE bank pack"). Built with ONEPS2.AFS by src/aica/tools/afs_plugin_aica.py:
 * the SPU part (pre-converted AICA ADPCM blocks) of every distinct ps2_DTPK bank lives here, and the bank leaf in the
 * AFS keeps its size, header and IOP part, with a stub after the IOP part and nothing the reader writes behind it.
 *   pack: 'DCSP', u32 version 1, u32 n, u32 header bytes (16 + 32 n); n x {u8 key[16], u32 off, u32 len, u32 0, u32 0}
 *         sorted by key (memcmp); each part at a 2048-aligned offset.
 *   stub: sebank_stub_t at bank + IOP part size. key = first 16 bytes of the SHA-1 of the SPU part. */
#ifndef SEBANK_H
#define SEBANK_H
#include <stdint.h>

typedef struct {
    char     magic[4];             /* "DCSB" */
    uint32_t spu_off, spu_len;     /* = bank header words +0x1C, +0x18 */
    uint32_t version;              /* 1 */
    uint8_t  key[16];
} sebank_stub_t;

/* Opens the pack on first use (index kept: 24 bytes per part). 0 = key found with that length, *off = its pack offset. */
int sebank_find(const uint8_t key[16], uint32_t len, uint32_t *off);
/* Pack bytes [off, off + len) -> buf (DMA when whole sectors land in 32-byte aligned SH-4 RAM). 0 ok. */
int sebank_read(uint32_t off, uint32_t len, void *buf);
#ifndef _arch_dreamcast
void sebank_set_path(const char *path);   /* host tests: pack file path (default "SEBANK.BIN"), reopens */
#endif
#endif
