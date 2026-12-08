/* PS2 SPU2 ADPCM ("VAG", 16-byte blocks of 28 samples) -> AICA 4-bit ADPCM (Yamaha, low nibble first).
 * Block-linear layout: VAG block k (16 bytes) becomes AICA bytes [14k, 14k+14) (28 samples), so an SPU2 byte
 * address maps to AICA as base + (spu - spu_base) * 7 / 8 for every block-aligned address (wave starts, loop
 * points). The encoder runs a bit-exact model of the AICA decoder (no drift) and is reset at wave starts, where
 * the AICA decoder starts from its key-on state; at loops the AICA restores the state it saved at the loop start,
 * so looping needs no special encoding. */
#ifndef VAG_ADPCM_H
#define VAG_ADPCM_H
#include <stdint.h>
typedef struct { int32_t h1, h2; } vag_dec_t;              /* SPU2 ADPCM decoder history */
typedef struct { int32_t pred, step; } aadpcm_t;            /* AICA ADPCM encoder state (= decoder model) */
static inline void aadpcm_reset(aadpcm_t *e) { e->pred = 0; e->step = 127; }
/* Decode one 16-byte VAG block into 28 samples. */
void vag_decode_block(const uint8_t *blk, int16_t *out, vag_dec_t *d);
/* Encode n (even) samples into n/2 bytes (low nibble = first sample). */
void aadpcm_encode(const int16_t *in, int n, uint8_t *out, aadpcm_t *e);
/* Build-time beam-search encoder (host tools, -DAADPCM_BEAM): K <= 64 paths, ~+1.5 dB SNR over the greedy one. */
void aadpcm_encode_beam(const int16_t *in, int n, uint8_t *out, aadpcm_t *e, int K);
/* Converted SPU2 data ("AICA blocks", src/aica/tools/vag2aica.c): each 16-byte VAG block becomes
 * {0xF0 | 0, original flag byte, 14 bytes AICA ADPCM}. Filter nibble 0xF is invalid in SPU2 ADPCM, so the marker
 * cannot occur in original data; VoiceTrans copies such blocks instead of converting them. */
#define AICA_BLK_MARK 0xF0
/* Reference AICA ADPCM decoder (tests). */
void aadpcm_decode(const uint8_t *in, int n, int16_t *out, aadpcm_t *d);
#endif
