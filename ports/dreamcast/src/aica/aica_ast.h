/* AST1: build-time converted ADX/AIX stream (src/aica/tools/adx2aica.c), played natively by the AICA (4-bit AICA
 * ADPCM, long-stream mode): the SH-4 only moves blocks into sound RAM. Header is shared by the tool and the player. */
#ifndef AICA_AST_H
#define AICA_AST_H
#include <stdint.h>
#define AST_BLOCK   8192u              /* samples per channel per block (4 KiB of ADPCM) */
#define AST_MAXCH   8
#define AST_RING_BLOCKS 6u             /* blocks per channel ring in sound RAM (player; LEA is 16-bit: at most 7) */
#define AST_LOOP    1u
#define AST_MONO    2u                 /* channels identical to channel 0 were dropped */
typedef struct {
    char magic[4];                     /* "AST1" */
    uint16_t channels, flags;          /* stored channels */
    uint32_t orig_channels, rate;      /* source channel count, sample rate (Hz) */
    uint32_t end;                      /* main stream length in samples (= loop_end when looping) */
    uint32_t loop_start, loop_end;
    uint32_t block, main_off, nblocks; /* main stream: nblocks x channels x block/2 bytes, block-interleaved */
    uint32_t trans_off, trans_start, trans_samples, resume, trans_stride;   /* loop transition (see adx2aica.c) */
    uint32_t chmap;                    /* nibble i: stored channel that plays source channel i */
    uint32_t layers;                   /* nibble i: AIX layer of source channel i (plain ADX: all 0) */
    uint32_t pans;                     /* 2 bits per source channel i: 0 centre, 1 left, 2 right */
    uint32_t src_rate;                 /* rate of the original ADX/AIX (time queries in original units); 0 = rate */
} ast_hdr_t;

#ifndef AST_TOOL
/* Player (aica_ast.c). Reads go through rd (disc file or memory); all data is AICA-native. */
typedef int (*ast_read_fn)(void *ctx, uint32_t off, void *dst, uint32_t n);   /* returns bytes read */
typedef struct aica_ast aica_ast_t;
aica_ast_t *aica_ast_open(ast_read_fn rd, void *ctx);          /* NULL: not an AST / no channel or sound RAM */
void aica_ast_start(aica_ast_t *p, uint32_t vol256);         /* prefill ring, key on all channels together */
void aica_ast_prepare(aica_ast_t *p, uint32_t nblocks);      /* prefill nblocks (<= ring) before aica_ast_go */
void aica_ast_go(aica_ast_t *p);                             /* key on (paused streams start parked) */
void aica_ast_pause(aica_ast_t *p, int sw);                  /* park (mute + slowest rate) / resume */
void aica_ast_set_loop(aica_ast_t *p, int on);               /* 0: play to the loop end once (before or while playing) */
void aica_ast_set_db(aica_ast_t *p, int db10);               /* stream level, 0.1 dB (0 .. -960) */
void aica_ast_set_layer_db(aica_ast_t *p, int layer, int db10);   /* added to the stream level for one AIX layer */
void aica_ast_set_mono(aica_ast_t *p, int on);
int  aica_ast_layer_of(aica_ast_t *p, int c);
const ast_hdr_t *aica_ast_hdr(aica_ast_t *p);
int  aica_ast_poll(aica_ast_t *p);                           /* refill + starvation guard; call >= every 100 ms. 0 = finished */
void aica_ast_set_vol(aica_ast_t *p, uint32_t vol256);           /* all layers */
void aica_ast_set_layer_vol(aica_ast_t *p, int layer, uint32_t vol256);   /* AIX layer volume (x stream volume) */
uint64_t aica_ast_played(aica_ast_t *p);                      /* samples played since start (loops included) */
int  aica_ast_src_done(aica_ast_t *p);                        /* non-looping source fully written (CRI DECEND) */
int  aica_ast_playing(aica_ast_t *p);                         /* keyed on and not yet ended */
uint64_t aica_ast_clock(aica_ast_t *p);                       /* samples played now (fresh CA read; same thread as poll),
                                                                 a non-looping stream stops counting at its end */
uint32_t aica_ast_buffered(aica_ast_t *p);                    /* samples in sound RAM ahead of the play cursor */
void aica_ast_set_avail(aica_ast_t *p, int (*avail)(void *ctx, uint32_t end_off));   /* sequential sources: refill
                                                                 only when file bytes [0, end_off) are readable */
void aica_ast_stop(aica_ast_t *p);                           /* key off (close frees) */
void aica_ast_close(aica_ast_t *p);                          /* stop, free channels, sound RAM and p */
uint32_t aica_ast_ring(aica_ast_t *p, int c);                /* test/debug: sound RAM offset of channel c's ring */
uint32_t aica_ast_underruns(aica_ast_t *p);                  /* starvation parks of this stream (guard, aica_ast.c) */
typedef struct { uint32_t refills, bytes, loops, refill_us, dma, pitch_sw; int32_t err_min, err_max;   /* err: played - expected samples */
                 uint32_t underruns, overruns, pos_back, pos_resets; } aica_ast_stats_t;   /* all streams: starvation parks; cursor
                                                                 past the written data; position readings found wrong */
extern aica_ast_stats_t aica_ast_stats;
#endif
#endif
