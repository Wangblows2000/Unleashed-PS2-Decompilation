/* Dreamcast movie player: MPEG-1 video (src/movie/m1v_dec.c) + AICA ADPCM audio (src/aica/aica_movie.c), the
 * build-time conversion of the game's SFD movies (assets/tools/convert_movies.py: <NAME>.M1V; src/aica/tools/
 * aica_convert.py --only mov: <NAME>.AST, one-shot AST1 22,050 Hz, sample 0 = video frame 0).
 *
 * Video: every decoded macroblock row is packed into the PVR YUV converter's 4:2:0 macroblock format and sent to
 * the TA YUV FIFO (DMA through src/dma or store queues); the PowerVR2 converts it into a YUV422 texture in VRAM.
 * No CPU colour conversion, no RGB frame buffer. Two textures: the converter fills the back one while the
 * PVR samples the front one; the back texture becomes front when its last row has been converted.
 * Texture: TW x TH (powers of two >= the movie size; 512 x 256 for 320 x 176), non-twiddled YUV422, image at the
 * top-left (u in [0, w/TW], v in [0, h/TH]) -- the same layout as the game's 512 x 256 PSMCT32 GS movie texture.
 *
 * Audio: the AICA plays the AST stream itself (aica_movie: the SH-4 only copies blocks into sound RAM; no KOS ARM
 * driver, no snd_stream). The master clock is aica_mv_clock (samples played, from the AICA channel position);
 * video frames are decoded when their time is due (frame n at n * frame_period), late frames are decoded without
 * conversion (dropped) to catch up. An audio underrun parks the stream and its clock crawls, so video waits.
 * Without audio (or after its end) the clock is the SH-4 timer.
 *
 * Threading: everything runs in the caller's thread (dcmv_update once per displayed frame, >= 6 Hz). */
#ifndef DC_MOVIE_H
#define DC_MOVIE_H
#include <stdint.h>
#include <stddef.h>
#include "m1v_dec.h"
#ifdef _arch_dreamcast
#include <kos.h>
#endif
#include "../aica/aica_movie.h"
#ifdef __cplusplus
extern "C" {
#endif

/* CRI MWSFD status values (mwPlyGetStat) */
enum { DCMV_STOP = 0, DCMV_PREP = 1, DCMV_PLAYING = 2, DCMV_PLAYEND = 3, DCMV_ERROR = 4 };

/* Byte source: read up to max bytes. >0 bytes, 0 = nothing available yet (asynchronous source), <0 = end.
 * Same contract and layout as aica_mv_src. */
typedef struct {
    void *ctx;
    int32_t (*read)(void *ctx, void *dst, uint32_t max);
} dcmv_src;

typedef struct {
    uint32_t decoded, shown, dropped, yuv_rows;
    uint64_t dec_us, dec_us_i, dec_us_p;       /* decode time incl. row packing / FIFO submit */
    uint32_t dec_max_us, n_i, n_p;
    uint64_t pack_us, fifo_wait_us;            /* row packing; waiting for the YUV FIFO / DMA */
    int32_t drift_min_us, drift_max_us, drift_last_us;   /* shown frame time - audio clock at decode */
    int64_t drift_sum_us;
    uint32_t drift_n, late_max_frames, audio_underruns, vbuf_stalls, clock_src;   /* clock_src: 1 AICA, 2 timer, 3 timer after audio end */
    uint32_t pause_skip;                       /* audio samples skipped by pauses (aica_movie park) */
    uint32_t yuv_resend;                       /* frames re-converted: a render start reset the YUV converter mid-frame */
} dcmv_stats;

#define DCMV_VBUF   (64u << 10)        /* bitstream buffer (largest picture must fit) */

typedef struct dcmv {
    m1v_dec dec;
    int state, paused, use_sq, flags;
    int w, h, mbw, mbh, texw, texh;
    /* video bitstream */
    dcmv_src vsrc;
    uint8_t *vbuf;
    uint32_t vrd, vwr;
    int veof, vdone;
    /* timing */
    uint32_t per_num, per_den;          /* frame period = per_num / per_den seconds */
    uint32_t next_frame, shown_frame;
    uint64_t t_start_us, t_pause_us, paused_total_us;
    /* audio (src/aica/aica_movie.c) */
    dcmv_src asrc;
    aica_mv_t *am;                      /* NULL: video only */
    int has_audio, astarted, db;        /* db: output level in CRI 0.1 dB units */
    uint64_t t_aend, aend_us;           /* audio end: host time and media time, the timer continues from there */
#ifdef _arch_dreamcast
    pvr_ptr_t tex[2];
#else
    void *tex[2];
#endif
    int front, back, have_frame, new_frame;
    /* YUV FIFO rows */
    uint8_t *rowbuf[2];
    uint32_t rowt[2];
    int rowi;
    uint32_t row_bytes;
    dcmv_stats st_;
} dcmv;

/* Work memory for a movie of at most w x h (all CPU-side buffers). */
size_t dcmv_work_size(int w, int h);
/* Allocate textures (2 x TW x (h+16) x 2 bytes VRAM) and set up buffers in work. flags: DCMV_F_SQ = store queues
 * instead of DMA for the YUV FIFO. 0 ok. */
#define DCMV_F_SQ 1
int  dcmv_create(dcmv *m, int w, int h, void *work, size_t worksz, int flags);
void dcmv_destroy(dcmv *m);
/* Start playback of a video stream (+ optional AST1 audio stream, asrc NULL = video only). State -> PREP.
 * Needs aica_sd_init (called by aica_movie on first use; the game's sound driver does it at boot). */
int  dcmv_start(dcmv *m, const dcmv_src *vsrc, const dcmv_src *asrc);
void dcmv_stop(dcmv *m);
void dcmv_pause(dcmv *m, int on);
void dcmv_set_db(dcmv *m, int db10);   /* CRI mwPlySetOutVol units: 0 .. -960 (0.1 dB) */
/* Feed sources, poll audio, decode frames that are due, convert the newest. Call once per displayed frame. */
void dcmv_update(dcmv *m);
static inline int dcmv_state(const dcmv *m) { return m->state; }
/* Media time of the shown frame (frame index * period) as count/scale (CRI mwPlyGetTime contract). */
void dcmv_time(const dcmv *m, int32_t *count, int32_t *scale);
uint32_t dcmv_audio_clock_us(dcmv *m);
#ifdef _arch_dreamcast
/* Front texture (newest complete frame). fmt = PVR_TXRFMT_YUV422 | PVR_TXRFMT_NONTWIDDLED. */
static inline pvr_ptr_t dcmv_front(const dcmv *m) { return m->tex[m->front]; }
#endif
typedef struct { uint32_t frames, n_i, n_p, max_us; uint64_t us, us_i, us_p; } dcmv_bench_t;
void dcmv_bench(dcmv *m, const uint8_t *p, size_t n, int emit, dcmv_bench_t *r);
static inline const dcmv_stats *dcmv_stats_get(const dcmv *m) { return &m->st_; }
#ifdef __cplusplus
}
#endif
#endif
