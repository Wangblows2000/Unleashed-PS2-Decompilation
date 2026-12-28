/* Native mesh packets (NM1; docs/VU1.md "Native mesh packets").
 *
 * A rigid Ninja mesh is a prebuilt, immutable packet its vertex list REFs on the VIF1 chain.  On the disc it is no
 * longer VIF codes: assets/tools/sno/afs_plugin.py stores {this header, one 16-byte entry per batch, the batches'
 * vertex streams}, so the stage loop neither walks VIF codes nor builds tables, and nothing about a packet lives outside
 * the model that owns it (no registry, no lifetime to track).  A packet the converter left alone (skinned meshes) is
 * still VIF codes: dc_vu1_vif1_run.
 *
 *   walker (dc_ps2hw.c vif1_packet, vif_stream):  dc_nnmesh_is(w, nwords) ? dc_nnmesh_run(..) : dc_vu1_vif1_run(..)
 *   dc_vu1.c: dc_nnmesh_run.   dc_sd.c, dc_vu1_native2.c: the handlers read the running batch's entry in dc_sd_bound. */
#ifndef DC_NNMESH_H
#define DC_NNMESH_H
#include <stdint.h>
#include "dc_sd.h"

#define DC_NM1_MAGIC 0x004E4D31u            /* VIF code 0 (NOP) with a non-zero immediate: in no PS2 packet */
#define DC_NM1_VMAX  26u                    /* vertices of a batch */
#define DC_NM1_TA    0x80u                  /* fmt, with V4-8 colours and V2-16 uvs only: records, below */
#define DC_NM1_LIT   0x100u                 /* fmt, with SHAPE_L: records of a lit or environment-mapped mesh, below */
#define DC_NM1_UV11  0x200u                 /* their uv / 2048, else / 4096 */
#define DC_NM1_DIR   0x400u                 /* fmt, with records: which way each batch faces, 5 bytes a batch at the packet's end (dc_face.h) */
#define DC_NM1_BOX   0x800u                 /* fmt, with records and two batches or more: each batch's box, 3 bytes a batch in front of the directions: dc_nm1_boxes */
#define DC_NM1_FMT   0x3Fu                  /* the DC_SD_* bits: the exporter's streams */
typedef struct dc_nm1 {
    uint32_t magic, nwords;                 /* words in the packet, header included (= the REF's) */
    uint16_t nb, fmt;                       /* batches; DC_SD_COL_USN | UV16 | SHAPE_L | N16, the same for all */
    uint32_t nv;                            /* vertices */
    float grid[4];                          /* the spheres' grid: origin xyz, step */
} dc_nm1_t;
/* One batch.  ns = vertices << 26 | strip starts: bit i set = vertex i starts a new strip (the first strip's bit 0 is
 * not set).  Sphere holding every position: centre = grid[0..2] + q * grid[3], radius r * grid[3]; rs: the largest
 * radius of one of its strips about the strip's own centre (r for a single strip).  The batches' streams follow the
 * last entry in order: positions (3 words a vertex), V4-8 colours (1) or V3-32 / V3-16 normals (3 / 1.5, rounded up),
 * V2-16 / V2-32 uvs (1 / 2).
 * DC_NM1_TA: instead 5 words a vertex: uv, position (3), colour as PVR ARGB, every byte min(255, 2 x).  z: the smallest GS alpha byte of a colour batch;
 * its upper byte (every format): u | (u - strips) << 4, u = the batch's strips cut into pieces of <= 6 triangles as the TA stores them (dc_strip.c less). */
/* A rigid mesh's first entry is the whole mesh's (not counted in nb): a sphere holding every batch's sphere, centre q, radius 2 r2; the smallest and the largest batch rs / r;
 * am: the smallest of the batches' alphas; umax, vmax: the largest |u| and |v|, uv's units x 256, rounded up (4095: that or more; 0: not said, format v16 and older) */
typedef struct { uint32_t am : 8, umax : 12, vmax : 12; uint16_t q[3], r2, rsmin, rmax; } dc_nm1_all_t;
/* DC_NM1_LIT: 6 words a vertex: s16 uv[2], position (3), s16 normal[3] (x 4096 with N16: the exporter's bits, else x 32767), 0 */
#define DC_NM1_SKIN  0x40u                  /* fmt: a skinned mesh, below; DC_NM1_BONE1: its vertex list's flags are 0x31, not 0x11 */
#define DC_NM1_BONE1 0x04u
typedef struct dc_nnmesh_pk { uint32_t ns; uint16_t q[3], r, rs, z; } dc_nnmesh_pk_t;
/* DC_NM1_SKIN: a vertex that several strips have is there once.  The header's grid[0] is the set of bones used (bit b), grid[1] the number of parts, grid[2] and [3] the largest |u| and |v| (floats, uv's units; 0 0: not said); then the parts, each
 *   dc_nm1_part_t; a word ns a batch; the runs (vertices of one bone, a = b, before those of two, where a has at least half: its normal is lit; but not with DC_NM1_TA); with DC_NM1_TA a u16 a batch, its smallest GS alpha byte, and up to 4 bytes;
 *   the vertices; the batches' strips, dc_nm1_ev_t, and one of zeros (dc_skin_e reads one ahead); up to 4 bytes. */
#define DC_NM1_UMAX 128u                    /* vertices of a part: its entries, lights and records share the 16 KB cache with the strips' output */
typedef struct dc_nm1_part { uint16_t nb, nu, nr, words; } dc_nm1_part_t;   /* batches, vertices, runs; words of the part, these two too */
typedef struct { uint8_t a, b; uint16_t n; } dc_nm1_run_t;
typedef struct { float p[3]; int16_t n[3]; uint16_t w; } dc_nm1_sk_t;   /* position = (1 - w / 65535) M[a] p + w / 65535 M[b] p; n: a unit normal x 32767, with DC_NM1_TA
                                                                         * (flags 0x12, 0x32: vertex colours, no light) the colour as its records' in n[0..1] */
typedef struct dc_nm1_ev { uint16_t o; int16_t uv[2]; } dc_nm1_ev_t;   /* 24 x the vertex's number, uv / 2048 */
static inline const dc_nm1_run_t *dc_nm1_runs(const dc_nm1_part_t *const p) { return (const dc_nm1_run_t *)((const uint32_t *)(p + 1) + p->nb); }
static inline const dc_nm1_sk_t *dc_nm1_verts(const dc_nm1_part_t *const p, const uint32_t color) {
    return (const dc_nm1_sk_t *)((const uint32_t *)(dc_nm1_runs(p) + p->nr) + (color ? (p->nb + 1u) >> 1 : 0));
}
static inline uint32_t dc_nm1_sk_col(const dc_nm1_sk_t *const r) { return (uint16_t)r->n[0] | (uint32_t)(uint16_t)r->n[1] << 16; }
typedef char dc_nm1_sizes[sizeof(dc_nm1_sk_t) == 20 && sizeof(dc_nm1_ev_t) == 6 && sizeof(dc_nm1_t) == 32 && sizeof(dc_nnmesh_pk_t) == 16 && sizeof(dc_nm1_all_t) == 16 ? 1 : -1];
static inline const dc_nm1_all_t *dc_nm1_all(const dc_nm1_t *const h) { return (const dc_nm1_all_t *)(h + 1); }
/* half a batch's size along the model's x y z about its sphere's centre, in 1/255 of its radius, rounded up */
static inline const uint8_t *dc_nm1_boxes(const dc_nm1_t *const h) { return (const uint8_t *)h + 4 * h->nwords - (h->fmt & DC_NM1_DIR ? 8 : 3) * h->nb; }
static inline const dc_nnmesh_pk_t *dc_nm1_batches(const dc_nm1_t *const h) { return (const dc_nnmesh_pk_t *)(h + 1) + 1; }

static inline __attribute__((always_inline)) int dc_nnmesh_is(   /* asked for every packet: no call */
    const uint32_t *w, const uint32_t nwords) {
    return w[0] == DC_NM1_MAGIC && nwords >= 12 && w[1] == nwords;
}
/* the packet run with dc_vu1_vif1_run's contract; always takes all of it (returns nwords) */
uint32_t dc_nnmesh_run(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes,
                       uint32_t *cl, uint32_t *wl);
/* dc_vu1_call(0), then that; 0: nothing done, both are to be called */
uint32_t dc_nnmesh_call(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl, uint32_t rec);
/* A mesh behind one of the same program and target: since then only texture registers were written (no init call: this stands for it too), or constants and then the init call.
 * 1: done, the state is dc_nnmesh_run's behind that call; 0: nothing drawn: that call (again) and dc_nnmesh_run */
uint32_t dc_nnmesh_next(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl);
/* n such meshes behind one another, with their texture registers: a GP_MESHES_CODE tag's entries (dc_gspacket.h) */
void dc_nnmesh_many(const uint32_t *e, uint32_t n, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl);
typedef struct { uint32_t packets, batches, strips, split, codes; } dc_nnmesh_stats_t;   /* split: batches run strip by strip;
                                                                                            * codes: strips run as VIF codes */
extern dc_nnmesh_stats_t dc_nnmesh_stats;
void dc_nnmesh_report(void) __attribute__((weak));

/* The batch dc_nnmesh_run has in a handler (t: its entry, else 0; grid: the packet's; starts: the strip starts of what
 * the handler got, 0 = one strip).  The prelit handlers take the sphere from it (dc_nnmesh_sphere: only those that test
 * it decode it): sd_behind without the w pass when the sphere proves every vertex behind with lib_behind's margin, and
 * the screen-size cull. */
typedef struct { const dc_nnmesh_pk_t *t; const float *grid; uint32_t starts; } dc_sd_bound_t;
extern dc_sd_bound_t dc_sd_bound __attribute__((weak));
static inline void dc_nnmesh_sphere(float S[4], const dc_nnmesh_pk_t *const t, const float *const grid) {
    const float s = grid[3];
    S[0] = grid[0] + (float)t->q[0] * s; S[1] = grid[1] + (float)t->q[1] * s; S[2] = grid[2] + (float)t->q[2] * s;
    S[3] = (float)t->r * s;
}
/* n DC_NM1_LIT records as the streams of the format f: positions, normals, uvs */
static inline void dc_nnmesh_raw_lit(uint32_t *pos, const uint32_t *s, const uint32_t n, const uint32_t f) {
    uint32_t *const col = pos + 3 * n;
    if (f & DC_SD_N16) {
        uint16_t *c = (uint16_t *)col;
        uint32_t *uv = col + ((3 * n + 1) >> 1);
        for (uint32_t i = 0; i < n; i++, s += 6, pos += 3) {
            const uint16_t *const h = (const uint16_t *)(s + 4);
            pos[0] = s[1]; pos[1] = s[2]; pos[2] = s[3]; *uv++ = s[0];
            *c++ = h[0]; *c++ = h[1]; *c++ = h[2];
        }
        if (n & 1) *c = 0;
    } else {
        const float u = f & DC_NM1_UV11 ? 1.0f / 2048.0f : 1.0f / 4096.0f;
        float *c = (float *)col, *uv = c + 3 * n;
        for (uint32_t i = 0; i < n; i++, s += 6, pos += 3) {
            const int16_t *const h = (const int16_t *)(s + 4), *const t = (const int16_t *)s;
            pos[0] = s[1]; pos[1] = s[2]; pos[2] = s[3];
            *uv++ = (float)t[0] * u; *uv++ = (float)t[1] * u;
            *c++ = (float)h[0] * (1.0f / 32767.0f); *c++ = (float)h[1] * (1.0f / 32767.0f); *c++ = (float)h[2] * (1.0f / 32767.0f);
        }
    }
}
/* n DC_NM1_TA records as the streams of the other form, for the VU1 handlers: positions, GS colours (2 x undone: x <= 0x80), uvs */
static inline void dc_nnmesh_raw(uint32_t *pos, const uint32_t *s, const uint32_t n) {
    uint32_t *col = pos + 3 * n, *uv = col + n;
    for (uint32_t i = 0; i < n; i++, s += 5, pos += 3) {
        const uint32_t c = s[4], x = (c >> 1 & 0x7F7F7F7Fu) + (c & 0x01010101u);
        *uv++ = s[0]; pos[0] = s[1]; pos[1] = s[2]; pos[2] = s[3];
        *col++ = (x & 0xFF00FF00u) | (x >> 16 & 0xFFu) | (x & 0xFFu) << 16;
    }
}
#endif
