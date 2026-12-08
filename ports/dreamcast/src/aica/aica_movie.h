/* Movie audio for the Sofdec movie player (src/movie): the movie's audio track converted at build time to a one-shot
 * AST1 stream (<NAME>.AST next to <NAME>.M1V, src/aica/tools/aica_convert.py --only mov: 22,050 Hz, AICA ADPCM,
 * sample 0 = video frame 0) played by the AICA itself; the SH-4 only copies 4 KiB blocks into sound RAM.
 * The clock is the A/V master: samples played, from the AICA channel position (CA) plus ring accounting.
 *
 * Calls (all from one thread, the movie player's):
 *   m = aica_mv_open(&src)                  allocates the staging buffer; reads nothing yet
 *   aica_mv_poll(m) every displayed frame   pulls bytes from src (never blocks), parses the header, fills the ring,
 *                                           detects the end; >= 4 Hz (the ring holds 2.2 s at 22,050 Hz)
 *   aica_mv_ready(m)                        AICA_MV_PREFILL blocks in sound RAM: aica_mv_start keys on at once
 *   aica_mv_start(m)                        key on (deferred to the poll that makes the stream ready); clock 0 there
 *   aica_mv_clock(m) / aica_mv_time_us(m)   any time; frozen before key-on and while paused; total after the end
 *   aica_mv_pause(m, 1/0), aica_mv_set_db   pause / resume, output level
 *   aica_mv_close(m)                        key off, free channels, sound RAM and m (stop = close)
 * Source underrun: if src cannot deliver before the ring runs dry, the stream is parked (muted, slowest rate) until
 * a block is buffered again; the clock then crawls at 172 samples/s, so video waits for audio.
 * Pause: the AICA cannot hold a channel; a paused stream is parked like an underrun. The clock reports the paused
 * position; on resume the audio (and the clock) continue 172 samples per paused second later (7.8 ms per second
 * at 22,050 Hz; stats.pause_skip). Original PS2: mwPlyPause stops the SPU2 output exactly. */
#ifndef AICA_MOVIE_H
#define AICA_MOVIE_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Byte source (same contract as dcmv_src in src/movie/dc_movie.h): copy up to max bytes of the .AST file, in file
 * order, to dst. >0 bytes, 0 = nothing available yet (asynchronous source), <0 = end of file / error. */
typedef struct {
    void *ctx;
    int32_t (*read)(void *ctx, void *dst, uint32_t max);
} aica_mv_src;

enum { AICA_MV_PREP = 1, AICA_MV_PLAYING = 2, AICA_MV_END = 3, AICA_MV_ERROR = 4 };
#define AICA_MV_PREFILL 2u              /* blocks of 8192 samples in sound RAM before key-on (0.74 s at 22,050 Hz) */

typedef struct aica_mv aica_mv_t;
typedef struct {
    uint32_t bytes, polls, underruns, pause_skip;   /* bytes taken from src; underrun parks; samples skipped by pauses */
    uint32_t poll_us_max, poll_max_at;              /* longest poll while playing, its poll number */
    uint64_t poll_us, clock_us;                     /* SH-4 time in aica_mv_poll / aica_mv_clock */
} aica_mv_stats_t;

aica_mv_t *aica_mv_open(const aica_mv_src *src);    /* NULL: out of memory */
int  aica_mv_poll(aica_mv_t *m);                    /* returns the state */
int  aica_mv_state(aica_mv_t *m);
int  aica_mv_ready(aica_mv_t *m);
void aica_mv_start(aica_mv_t *m);
void aica_mv_pause(aica_mv_t *m, int on);
void aica_mv_set_db(aica_mv_t *m, int db10);        /* 0.1 dB, 0 .. -960 (CRI mwPlySetOutVol units) */
uint32_t aica_mv_clock(aica_mv_t *m);               /* samples played at aica_mv_rate() */
uint32_t aica_mv_rate(aica_mv_t *m);                /* 0 until the header is in */
uint32_t aica_mv_total(aica_mv_t *m);               /* stream length in samples (0 until the header is in) */
uint64_t aica_mv_time_us(aica_mv_t *m);             /* clock * 1e6 / rate */
const aica_mv_stats_t *aica_mv_stats(aica_mv_t *m);
void aica_mv_close(aica_mv_t *m);

#ifdef __cplusplus
}
#endif
#endif
