#include "dc_adx.h"
#include "cri_adxf_dc.h"
#include <string.h>
#include <math.h>
#ifdef _arch_dreamcast
#include <kos.h>
#include <dc/sound/stream.h>
#include <stdio.h>
#endif

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

int dc_adx_parse(const uint8_t *b, uint32_t len, dc_adx_info *o) {
    uint32_t off, cutoff;
    float a, bb, c, z;
    if (len < 0x20 || b[0] != 0x80 || b[1] != 0 || b[4] != 3 || b[5] != 18 || b[6] != 4) return -1;
    off = (uint32_t)b[2] << 8 | b[3];
    o->data_start = off + 4; o->channels = b[7]; o->rate = be32(b + 8); o->samples = be32(b + 12);
    cutoff = (uint32_t)b[16] << 8 | b[17];
    o->version = b[0x12];
    o->loop_on = 0; o->loop_start = 0; o->loop_end = o->samples;
    if (b[0x12] == 4 && off >= 0x34 && len >= 0x38 && be32(b + 0x24)) { o->loop_on = 1; o->loop_start = be32(b + 0x28); o->loop_end = be32(b + 0x30); }
    else if (b[0x12] == 3 && off >= 0x28 && len >= 0x2c && be32(b + 0x18)) { o->loop_on = 1; o->loop_start = be32(b + 0x1c); o->loop_end = be32(b + 0x24); }
    /* standard ADX predictor from the high-pass cutoff */
    /* single precision + truncation, as the CRI library computes it */
    z = cosf((float)(2.0 * M_PI) * (float)cutoff / (float)o->rate);
    a = (float)M_SQRT2 - z;
    bb = (float)M_SQRT2 - 1.0f;
    c = (a - sqrtf((a + bb) * (a - bb))) / bb;
    o->coef1 = (int16_t)(c * 8192);
    o->coef2 = (int16_t)(c * c * -4096);
    return (o->channels >= 1 && o->channels <= 2) ? 0 : -1;
}

void dc_adx_decode_frame(const dc_adx_info *in, const uint8_t *fr, int16_t *pcm, int32_t hist[][2]) {
    uint32_t ch, i;
    for (ch = 0; ch < in->channels; ch++) {
        const uint8_t *f = fr + ch * 18;
        int32_t scale = (int16_t)((f[0] << 8) | f[1]) + 1;   /* CRI: stored value + 1 */
        int32_t h1 = hist[ch][0], h2 = hist[ch][1];
        for (i = 0; i < 32; i++) {
            int32_t nib = (i & 1) ? (f[2 + i / 2] & 15) : (f[2 + i / 2] >> 4);
            int32_t s;
            if (nib & 8) nib -= 16;
            s = in->version == 3 ? nib * scale + ((in->coef1 * h1) >> 12) + ((in->coef2 * h2) >> 12)
                                 : nib * scale + ((in->coef1 * h1 + in->coef2 * h2) >> 12);
            if (s > 32767) s = 32767; else if (s < -32768) s = -32768;
            h2 = h1; h1 = s;
            pcm[i * in->channels + ch] = (int16_t)s;
        }
        hist[ch][0] = h1; hist[ch][1] = h2;
    }
}

#ifdef _arch_dreamcast
/* ---- streaming player ----
 * Disc reads happen only in dc_adx_poll() (main thread). The snd_stream callback may run with
 * interrupts blocked, so it only decodes frames already queued in a ring. The producer queues
 * frames in play order (loop end -> loop start), tagging each with its frame index so the
 * consumer can save/restore predictor history at the loop start like the CRI decoder. */
#include <stdio.h>
#define RD_SCT   16
#define RING_FR  4096                     /* frames queued (4096 x 32 samples) */
static ADXF g_f;
static dc_adx_info g_in;
static snd_stream_hnd_t g_st = SND_STREAM_INVALID;
static uint8_t  g_rd[RD_SCT * 2048 + 64] __attribute__((aligned(32)));
static uint8_t  g_ring[RING_FR][36];
static uint32_t g_ring_idx[RING_FR];
static volatile uint32_t g_wr, g_rdpos;   /* frame counters, monotonically increasing */
static uint32_t g_fb, g_nframes, g_loop_f0, g_loop_f1, g_pf;   /* frame bytes, total, loop frames, producer frame */
static int32_t  g_hist[2][2], g_loop_hist[2][2];
static int      g_loop_saved, g_done;
static int16_t  g_pcm[16384 * 2] __attribute__((aligned(32)));
static uint32_t g_played;

/* queue frames [g_pf ...] from disc until the ring has < RD_SCT sectors of room */
static void produce(void) {
    while (!g_done && RING_FR - (g_wr - g_rdpos) > (RD_SCT * 2048) / g_fb + 2) {
        uint32_t byte = g_in.data_start + g_pf * g_fb, sct = byte / 2048, skip = byte % 2048, have, f;
        int n;
        ADXF_Seek(g_f, (int32_t)sct, ADXF_SEEK_SET);
        n = ADXF_ReadNw(g_f, RD_SCT, g_rd);
        if (n <= 0) { g_done = 1; break; }
        have = (uint32_t)n * 2048 - skip;
        for (f = 0; f + g_fb <= have; f += g_fb) {
            uint32_t end = g_in.loop_on ? g_loop_f1 : g_nframes;
            if (g_pf >= end) {
                if (!g_in.loop_on) { g_done = 1; break; }
                g_pf = g_loop_f0; break;      /* re-seek at loop start next iteration */
            }
            memcpy(g_ring[g_wr % RING_FR], g_rd + skip + f, g_fb);
            g_ring_idx[g_wr % RING_FR] = g_pf;
            g_wr++; g_pf++;
        }
    }
}

static void *cb(snd_stream_hnd_t h, int req, int *got) {
    int out = 0, max = req / (2 * (int)g_in.channels) / 32 * 32;
    (void)h;
    if (max > 16384) max = 16384;
    while (out < max && g_rdpos != g_wr) {
        uint32_t k = g_rdpos % RING_FR, fi = g_ring_idx[k];
        if (g_in.loop_on && fi == g_loop_f0) {
            if (!g_loop_saved) { memcpy(g_loop_hist, g_hist, sizeof g_hist); g_loop_saved = 1; }
            else memcpy(g_hist, g_loop_hist, sizeof g_hist);
        }
        dc_adx_decode_frame(&g_in, g_ring[k], g_pcm + out * g_in.channels, g_hist);
        g_rdpos++; out += 32;
    }
    g_played += out;
    if (!out) { memset(g_pcm, 0, 128); out = 32; }        /* underrun / end: silence */
    *got = out * 2 * (int)g_in.channels;
    return g_pcm;
}

int dc_adx_play(const char *path) {
    static uint8_t hdr[2048] __attribute__((aligned(32)));
    dc_adx_stop();
    if (!(g_f = ADXF_Open(path, 0))) return -1;
    if (ADXF_ReadNw(g_f, 1, hdr) != 1 || dc_adx_parse(hdr, 2048, &g_in) || g_in.data_start >= 2048) { ADXF_Close(g_f); g_f = 0; return -1; }
    g_fb = 18 * g_in.channels; g_nframes = (g_in.samples + 31) / 32;
    g_loop_f0 = g_in.loop_start / 32; g_loop_f1 = (g_in.loop_end + 31) / 32;
    if (g_loop_f1 > g_nframes) g_loop_f1 = g_nframes;
    g_wr = g_rdpos = 0; g_pf = 0; g_done = 0; g_loop_saved = 0; g_played = 0;
    memset(g_hist, 0, sizeof g_hist);
    produce();
    snd_stream_init();
    g_st = snd_stream_alloc(cb, SND_STREAM_BUFFER_MAX);
    if (g_st == SND_STREAM_INVALID) return -1;
    snd_stream_start(g_st, g_in.rate, g_in.channels == 2);
    return 0;
}

void dc_adx_poll(void) {
    if (g_st == SND_STREAM_INVALID) return;
    produce();
    snd_stream_poll(g_st);
}
void dc_adx_stop(void) {
    if (g_st != SND_STREAM_INVALID) { snd_stream_stop(g_st); snd_stream_destroy(g_st); g_st = SND_STREAM_INVALID; }
    if (g_f) { ADXF_Close(g_f); g_f = 0; }
}
uint32_t dc_adx_position(void) { return g_played; }
#endif
