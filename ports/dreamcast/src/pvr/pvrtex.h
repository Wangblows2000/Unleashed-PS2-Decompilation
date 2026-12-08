#ifndef PVRTEX_H
#define PVRTEX_H
/* Build-time PVR texture pack (PVRTEX.BIN, written by assets/tools/pvrtex/pvrtex.py), read by src/pvr/gs_pvr.c.
 * Little-endian, 32-byte aligned. Records are sorted by (hhi, hlo, usize); records of one key are adjacent.
 *   key  = pvr_hash(bytes of one GS IMAGE transfer) (pvr_hash.h) + byte count
 *   TEX  : native texture of the TEX0 view (psm, 1 << tw, 1 << th) at offset 0 of that upload: PVR texture data
 *          (twiddled; VQ = codebook (size - w*h/4 bytes, small codebook) + indices), fmt = PVR_TXRFMT_* bits.
 *          flags & BAKED: colour already applied with the CLUT whose transfer hash low word is aux (T8).
 *   CLUT : ARGB8888 palette table (fmt = entry count); palette RAM entry i of (CSA, i) = t[CSA*16 + i] for 256-entry
 *          uploads (CSM1 order resolved at build time), t[i] for 16-entry uploads.
 *   KNOWN: transfer covered without data (mip levels > 0; extra bands of banded levels, aux = first band's hlo).
 * The pack holds no game-parsed data: the original asset bytes are unchanged and still uploaded by the game. */
#include <stdint.h>

#define PVTX_MAGIC 0x58545650u      /* 'PVTX' */
#define PVTX_VERSION 1u
enum { PVTX_TEX = 1, PVTX_CLUT = 2, PVTX_KNOWN = 3 };
enum { PVTX_FL_KIND = 3, PVTX_FL_BAKED = 4, PVTX_FL_VQ = 8, PVTX_FL_BANDS = 0x30 };
/* KIND: alpha 0 opaque / 1 binary / 2 graded. BANDS (>> 4): extra row bands of a level the game sends as separate
 * transfers (>= 0x7FFF1 bytes); the record holds the whole level, each extra band is a KNOWN record with
 * aux = this record's hlo, uploaded to the blocks following the previous band. */

typedef struct { uint32_t magic, version, nrec, rec_off, data_off, data_size, ntex, nclut; } pvtx_hdr_t;
typedef struct {
    uint32_t hhi, hlo, usize;
    uint8_t kind, psm, twth, flags;    /* twth: tw | th << 4 */
    uint32_t fmt, off, size, aux;      /* off: from data_off */
} pvtx_rec_t;

/* Attach a pack resident in RAM (32-byte aligned, kept for the lifetime of the textures bound from it).
 * Returns 0, or -1 if the header is invalid. Call before the game's first IMAGE upload (uploads made earlier are
 * not identified). One pack at a time. */
int gs_pvr_attach_pack(const void *pack, uint32_t bytes);

typedef struct {
    uint32_t xfers, xfer_bytes;        /* IMAGE transfers identified (hashed) / bytes */
    uint32_t tex_hit, clut_hit;        /* views / CLUTs bound from pack records */
    uint32_t miss, miss_view, miss_clut; /* uploads used as texture/CLUT without a record; view/CLUT mismatch */
    uint32_t pal_steal, pal_full;      /* palette units reused before retirement / no unit available */
    uint32_t dma, sq;                  /* native uploads by DMA (>= 4 KiB) / store queues */
    uint32_t verify_ok, verify_bad;    /* GS_PVR_VERIFY: record == runtime converter output */
    uint64_t hash_ns, upload_ns, upload_bytes;
} gs_pvr_tex_stats_t;
extern gs_pvr_tex_stats_t gs_pvr_tex_stats;
#endif
