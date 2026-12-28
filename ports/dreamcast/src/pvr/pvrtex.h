#ifndef PVRTEX_H
#define PVRTEX_H
/* Build-time PVR texture pack (PVRTEX.BIN, written by assets/tools/pvrtex/pvrtex.py), read by src/pvr/gs_pvr.c.
 * Little-endian, 32-byte aligned. Records are sorted by (hhi, hlo, usize); records of one key are adjacent.
 *   key  = pvr_hash(bytes of one GS IMAGE transfer) (pvr_hash.h) + byte count
 *   TEX  : native texture of the TEX0 view (psm, 1 << tw, 1 << th) at offset 0 of that upload: PVR texture data
 *          (twiddled; VQ = codebook (size - w*h/4 bytes, small codebook) + indices), fmt = PVR_TXRFMT_* bits.
 *          flags & BAKED: colour already applied with the CLUT whose transfer hash low word is aux (T8; T4 of the
 *          palette RAM plan, assets/tools/pvrtex/t4_plan.py). Unbaked T8 = PAL8 (button-prompt class: 128 colours,
 *          1 B/texel), its CLUT bound to palette RAM at draw time like PAL4. Unbaked T4 (PAL4): aux = PVTX_PAL4_MASK |
 *          mask of the palette indices its texels use (bit i = index i; aux 0: older leaf, unknown).
 *          flags & AMIN (>> 6): lowest GS alpha of the view's texels, 0 = some texel 0 or unknown, 1 = all >= 1,
 *          2 = all >= 0x80 (PAL4 / PAL8: 0, the bound CLUT decides); gs_pvr.c moves alpha tests that cannot fail to OP.
 *   CLUT : ARGB8888 palette table (fmt = entry count); palette RAM entry i of (CSA, i) = t[CSA*16 + i] for 256-entry
 *          uploads (CSM1 order resolved at build time), t[i] for 16-entry uploads.
 *          aux 128: no texel names an entry above 127 (pvrtex.py pal128): half a palette bank is enough; 0: all count.
 *   KNOWN: transfer covered without data (mip levels > 0; extra bands of banded levels, aux = first band's hlo;
 *          aux 0xFFFFFFFE: a CLUT transfer used only by baked T8 views, whose entries are never read: the baked view
 *          is paired by the CLUT upload's identity, not its entries; 1 KiB less per T8 leaf in RAM).
 * The pack holds no game-parsed data: the original asset bytes are unchanged and still uploaded by the game.
 *
 * Native leaves (PVN1, written by assets/tools/pvrtex/afs_plugin.py into ONEPS2.AFS): the same records travel inside
 * the asset itself, so they are resident exactly while the game keeps the asset loaded (no separate pack, no load or
 * free hook). The SVR header the game parses (GBIX/PVRT chunks, original PVRT length -> same mip count) is unchanged;
 * the pixel payload (only ever read as the DMA REF source of the GS upload packets, func_00534AB0/func_00535080) is
 * replaced at its first byte (= source address of the asset's first IMAGE transfer) by a stub:
 *   pvn_stub_t  { 'PVN1', check, blk = block address - stub address, span = original payload bytes }
 *   pvn_blk_t   { nrec, data_off, svr_id, 0 } + pvtx_rec_t[nrec] (upload order, off from the block) + u32 src[nrec]
 *               (payload offset of each record's transfer) + data (32-byte aligned in the leaf)
 *   check = low word of pvr_hash(block bytes [0, 16 + 36 * nrec)).
 * .svr leaves: block right after the stub, the leaf ends after its data (smaller game buffer). Embedded SVRs (.nep):
 * the stub in place, rest of the original payload zeroed, blocks appended to the leaf.
 * The backend identifies a transfer by its source address: the stub (first transfer) or the next record's src offset
 * from the current stub (the following transfers of the same packet; never read). Record data is copied out at
 * upload time (CLUT entries) or loaded into VRAM (textures), like the GS keeps its copy of uploaded data.
 * Lifetime = the GS copy's: the game never releases a GS texture explicitly (its texture objects only bind / look up,
 * func_0051EDE0 / func_005256E0 / func_00509500); the copy is gone when its GS blocks are overwritten (IMAGE upload or
 * render target), and the VRAM is freed there. A re-upload of the same record within the frame after the overwrite
 * (texture swapping) takes the released VRAM back instead of loading it again (gs_pvr.c, park). */
#include <stdint.h>

#define PVTX_MAGIC 0x58545650u      /* 'PVTX' */
#define PVTX_VERSION 1u
enum { PVTX_TEX = 1, PVTX_CLUT = 2, PVTX_KNOWN = 3 };
enum { PVTX_FL_KIND = 3, PVTX_FL_BAKED = 4, PVTX_FL_VQ = 8, PVTX_FL_BANDS = 0x30, PVTX_FL_AMIN = 0xC0, PVTX_FL_AMIN_SHIFT = 6 };
#define PVTX_PAL4_MASK 0x10000u
/* TEX fmt bits 0-1 / 2-3 (the PVR address field, never part of the format): build-time size reduction (texture diet,
 * assets/tools/pvrtex/pvrtex.py DIET) along U / V. The data is ((1 << tw) >> u) x ((1 << th) >> v) texels; the game's
 * TEX0 TW/TH, its UVs and its upload sizes are unchanged, so the view keeps TW/TH for UV normalization and only the
 * PVR texture (size bits, VQ codebook offset) uses the reduced size. 0 = full size. */
#define PVTX_FMT_NS 15u
/* KIND: alpha 0 opaque / 1 binary / 2 graded. BANDS (>> 4): extra row bands of a level the game sends as separate
 * transfers (>= 0x7FFF1 bytes); the record holds the whole level, each extra band is a KNOWN record with
 * aux = this record's hlo, uploaded to the blocks following the previous band. */

typedef struct { uint32_t magic, version, nrec, rec_off, data_off, data_size, ntex, nclut; } pvtx_hdr_t;
#define PVN_MAGIC 0x314E5650u       /* 'PVN1' */
#define PVN_MAX_REC 64u
typedef struct { uint32_t magic, check; int32_t blk; uint32_t span; } pvn_stub_t;
_Static_assert(sizeof(pvn_stub_t) == 16, "run_stub (gs_pvr_run.h) compares its four words");
typedef struct { uint32_t nrec, data_off, svr_id, rsv; } pvn_blk_t;
typedef struct {
    uint32_t hhi, hlo, usize;
    uint8_t kind, psm, twth, flags;    /* twth: tw | th << 4 */
    uint32_t fmt, off, size, aux;      /* off: from data_off */
} pvtx_rec_t;

/* Attach a pack resident in RAM (32-byte aligned). Up to GS_PVR_MAX_PACKS at once; uploads made before the attach
 * are not identified. Returns 0, or -1 if the header is invalid / the table is full. Detach before freeing the
 * pack: uploads identified from it are released (their textures are gone, as after a GS overwrite). Native leaves
 * need neither call. */
#define GS_PVR_MAX_PACKS 8
int gs_pvr_attach_pack(const void *pack, uint32_t bytes);
int gs_pvr_detach_pack(const void *pack);

typedef struct {
    uint32_t xfers, xfer_bytes;        /* IMAGE transfers identified (hashed) / bytes */
    uint32_t tex_hit, clut_hit;        /* views / CLUTs bound from pack records */
    uint32_t miss, miss_view, miss_clut; /* uploads used as texture/CLUT without a record; view/CLUT mismatch */
    uint32_t pal_steal, pal_full;      /* palette units reused before retirement / no unit available */
    uint32_t dma, sq;                  /* native uploads by DMA (>= 4 KiB) / store queues */
    uint64_t hash_ns, upload_ns, upload_bytes;
    uint32_t inl, inl_bytes;           /* transfers identified from native leaves (PVN1) / their bytes (never read) */
    uint32_t inl_stub, inl_bad;        /* stubs validated (hash) / stub or sequence rejected (falls back to hashing) */
    uint32_t inl_vram, inl_fail;       /* VRAM held by native-leaf uploads (like GS memory) / preload failures */
    uint64_t inl_ns;                   /* time in identification + preload of native-leaf transfers */
    uint32_t inl_reuse, inl_reuse_bytes; /* re-uploads of a record whose released VRAM was still parked (no load) */
    uint32_t inl_park, inl_drop;       /* VRAM parked now (released by a GS overwrite) / parked VRAM freed unused */
} gs_pvr_tex_stats_t;
extern gs_pvr_tex_stats_t gs_pvr_tex_stats;
#endif
