/* MPEG-1 video decoder (ISO/IEC 11172-2), I and P pictures, for the Dreamcast movie player.
 * Own implementation (no third-party code), written for the SH-4: 32-bit bit cache, table VLC decode,
 * integer separable IDCT with DC-only / sparse-column shortcuts, planar 4:2:0 frames.
 * B and D pictures are skipped (counted): assets/tools/convert_movies.py encodes with -bf 0.
 *
 * Output: planar frames (Y stride = mbw*16, Cb/Cr stride = mbw*8). With no B pictures the decode order is the
 * display order, so every decoded picture can be shown at once. Optional row callback: called once per
 * completed macroblock row (in order, rows 0..mbh-1) so the caller can stream the row to the PVR YUV converter
 * while the next row decodes. */
#ifndef M1V_DEC_H
#define M1V_DEC_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct { uint8_t *y, *cb, *cr; } m1v_frame;
struct m1v_dec;
typedef void (*m1v_row_fn)(void *ctx, const struct m1v_dec *d, const m1v_frame *f, int mb_row);

typedef struct { uint32_t pics, ipics, ppics, skipped_b, errors, slices, mbs, skipped_mbs, blocks, dc_only; } m1v_stats;

typedef struct m1v_dec {
    int width, height, mbw, mbh, rate_code;     /* rate_code: 4 = 29.97, 5 = 30 (sequence header) */
    uint8_t intra_q[64], nonintra_q[64];        /* natural order */
    m1v_frame fr[2];
    int cur, have_ref, have_seq;
    int video_only;                             /* user data "DCMV:video-only" seen (assets/tools/make_dummy_movies.py:
                                                 * development stand-in without an .AST track) */
    /* bit reader */
    const uint8_t *p, *end;
    uint32_t cache;
    int bits;
    /* picture */
    int ptype, fullpel, fcode, qscale, temporal_ref;
    int dc_pred[3], mvp_x, mvp_y, next_mb, rows_done;
    m1v_row_fn row_cb;
    void *row_ctx;
    int emit;                                   /* row callback enabled for the current picture */
    m1v_stats st;
    int16_t blk[64] __attribute__((aligned(32)));
} m1v_dec;

/* Parse a sequence header (buffer starting anywhere before 00 00 01 B3). 0 ok. */
int    m1v_probe(const uint8_t *p, size_t n, int *w, int *h, int *rate_code);
size_t m1v_mem_size(int w, int h);              /* bytes for the two frames (+ alignment) */
/* mem: m1v_mem_size bytes (any alignment; 32-byte aligned internally). 0 ok. */
int    m1v_init(m1v_dec *d, int w, int h, void *mem);
/* Decode every start-code unit in [p, p+n): sequence/GOP headers update state, a picture (with its slices)
 * is decoded. Pass one picture per call (from its picture start code up to the next picture start code).
 * Returns 1 if a picture was decoded (m1v_last valid), 0 if none (headers only / skipped B), <0 on error. */
int    m1v_decode(m1v_dec *d, const uint8_t *p, size_t n, int emit);
static inline const m1v_frame *m1v_last(const m1v_dec *d) { return &d->fr[d->cur ^ 1]; }
/* Find the next start code 00 00 01 xx at or after p. Returns its offset or -1. */
long   m1v_find_sc(const uint8_t *p, size_t n);
#ifdef __cplusplus
}
#endif
#endif
