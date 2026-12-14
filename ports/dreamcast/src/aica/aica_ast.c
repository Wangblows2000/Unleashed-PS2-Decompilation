/* AST1 stream player: build-time converted ADX/AIX music and voice (aica_ast.h, src/aica/tools/adx2aica.c) played by
 * the AICA itself in ADPCM long-stream mode (PCMS 3: the decoder state runs on across the ring wrap). Each stored
 * channel loops over a ring of AST_RING blocks in sound RAM; the SH-4 only copies the next block into the ring half
 * the cursor has left (G2 DMA through src/dma when linked, CPU copy otherwise). Loops follow the file's transition
 * segment, so the AICA decodes every sample exactly as the converter encoded it; odd transition lengths continue
 * at a nibble offset. AICA channels come from the stream pool (aica_sd.c, channels 48..63). */
#include "platform/dc_crumb.h"
#include <kos.h>
#include <dc/spu.h>
#include <dc/g2bus.h>
#include <dc/sound/sound.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include "aica_ast.h"
#include "aica_sd.h"
#include "../mem/dc_vmem.h"   /* dc_vm_anon_carve: loop-transition buffers out of the ANON pool */

typedef uint32_t dc_dma_ticket;
extern dc_dma_ticket dc_dma_aica(uint32_t aram_off, const void *src, size_t len, unsigned flags, void (*cb)(void *), void *arg) __attribute__((weak));
extern void dc_dma_wait(int engine, dc_dma_ticket t) __attribute__((weak));
#define DC_DMA_AICA_ENGINE 1

#define AST_RING   6u                           /* blocks per ring: 49152 samples (1.0 s at 48 kHz, 1.5 s at 32 kHz), 24 KiB/channel;
                                                   LEA is 16-bit: at most 7 blocks */
#define RING_SMP   (AST_RING * AST_BLOCK)
#define REGBASE    0xA0700000u
#define CH(c, r)   (REGBASE + (uint32_t)(c) * 0x80u + (r))
#define PARK_PITCH 0x4000u                      /* OCT -8, FNS 0 */

aica_ast_stats_t aica_ast_stats;

typedef struct {                                /* nibble source of one stored channel */
    int in_trans; uint32_t pos;                 /* main stream sample, or transition sample */
    int cblk; uint8_t *cache;                   /* cached main block */
    uint8_t *trans;
} src_t;
struct aica_ast {
    ast_read_fn rd; void *ctx; ast_hdr_t h;
    int ch[AST_MAXCH]; uint32_t ring[AST_MAXCH];
    src_t s[AST_MAXCH];
    uint8_t *out[AST_MAXCH];                    /* one block of output per channel, 32-byte aligned (DMA source) */
    dc_dma_ticket tk[AST_MAXCH];                /* pending transfer from out[c] */
    uint64_t written, played, end_at; uint32_t lastca;   /* end_at: ring sample where a non-looping source ended */
    uint64_t t0;                                /* key-on time (us): rate lock reference */
    uint32_t pr_lo, pr_hi, pr_cur;              /* AICA pitch registers just below / above the file rate */
    int done_src, playing, noloop, paused; uint32_t vol;
    int db, ldb[AST_MAXCH];                     /* output level, 0.1 dB units (CRI convention: 0 .. -960) */
    uint64_t pause_t;
    uint8_t span[AST_MAXCH], slayer[AST_MAXCH];  /* stored channel: pan (0 centre, 1 left, 2 right), AIX layer */
    int mono;                                   /* ADXT_SetOutputMono: every channel centred */
    int (*avail)(void *ctx, uint32_t end_off);  /* optional: file bytes [0, end_off) can be read without blocking */
    uint8_t *tcarve;                            /* the channels' transition buffers as one ANON carve (or NULL) */
};
/* Loop-transition buffers are big (CHN.AIX: 3 x ~37 KiB). From the KOS heap they failed at 16 MiB in the stage
 * ("Out of memory ... diff 36864", "AST: no AICA channel / sound RAM for channel 2": no stage music), so buffers of
 * 32 KiB and more come out of the ANON pool first, as sndf.c's staging windows do; the KOS heap is the fallback.
 * All channels share ONE carve (channel c at c x trans_stride): a carve is whole 64 KiB frames, so per-channel carves
 * paid the rounding per channel (Dragon Road CHN.AIX 3 x 37,324 B = 3 frames; one carve of 111,972 B = 2 frames;
 * the largest file, BOSS/DAY.AIX 3 x 150,020 B: 9 -> 7). Smaller buffers stay per-channel KOS blocks, as before. */
static void trans_alloc(aica_ast_t *p) {            /* a failure leaves s[c].trans NULL (aica_ast_open fails) */
    uint32_t st = p->h.trans_stride;
    if (st >= 0x8000u && (p->tcarve = dc_vm_anon_carve(st * p->h.channels))) {
        for (int c = 0; c < p->h.channels; c++) p->s[c].trans = p->tcarve + c * st;
        return;
    }
    for (int c = 0; c < p->h.channels; c++) {          /* no contiguous room: per-channel carves, then the KOS heap */
        void *q = st >= 0x8000u ? dc_vm_anon_carve(st) : NULL;
        p->s[c].trans = q ? q : malloc(st);
    }
}
static void trans_free(aica_ast_t *p) {
    if (p->tcarve) dc_vm_anon_uncarve(p->tcarve);
    else for (int c = 0; c < p->h.channels; c++) if (p->s[c].trans && !dc_vm_anon_uncarve(p->s[c].trans)) free(p->s[c].trans);
    p->tcarve = NULL;
    for (int c = 0; c < p->h.channels; c++) p->s[c].trans = NULL;
}

/* copy n nibbles (4-bit codes, low nibble first) from src at nibble offset so to dst at nibble offset dofs */
static void nibcpy(uint8_t *dst, uint32_t dofs, const uint8_t *src, uint32_t so, uint32_t n) {
    if (!n) return;
    if ((dofs & 1) == (so & 1)) {
        if (dofs & 1) { dst[dofs >> 1] = (uint8_t)((dst[dofs >> 1] & 0x0F) | (src[so >> 1] & 0xF0)); dofs++; so++; n--; }
        memcpy(dst + (dofs >> 1), src + (so >> 1), n >> 1);
        if (n & 1) { uint32_t i = (dofs + n - 1) >> 1; dst[i] = (uint8_t)((dst[i] & 0xF0) | (src[(so + n - 1) >> 1] & 0x0F)); }
        return;
    }
    if (dofs & 1) {                                     /* odd shift (after an odd loop length): align dst */
        dst[dofs >> 1] = (uint8_t)((dst[dofs >> 1] & 0x0F) | (src[so >> 1] & 0x0F) << 4); dofs++; so++; n--;
    }
    uint8_t *d = dst + (dofs >> 1); const uint8_t *q = src + (so >> 1);   /* so is odd here */
    uint32_t nb = n >> 1;
    for (uint32_t j = 0; j < nb; j++) d[j] = (uint8_t)((q[j] >> 4) | (q[j + 1] << 4));
    if (n & 1) d[nb] = (uint8_t)((d[nb] & 0xF0) | (q[nb] >> 4));
}
static const uint8_t *main_block(aica_ast_t *p, int c, uint32_t b) {
    src_t *S = &p->s[c];
    if ((int)b != S->cblk) {
        uint32_t bb = AST_BLOCK / 2;
        p->rd(p->ctx, p->h.main_off + (b * p->h.channels + (uint32_t)c) * bb, S->cache, bb);
        S->cblk = (int)b;
    }
    return S->cache;
}
/* produce n samples of channel c into o (whole segments copied: main stream, loop transition, silence after the
 * end); returns the number of stream samples before the end of a non-looping stream (n while it runs on) */
static uint32_t produce(aica_ast_t *p, int c, uint8_t *o, uint32_t n) {
    src_t *S = &p->s[c];
    const ast_hdr_t *h = &p->h;
    int loop = (h->flags & AST_LOOP) && !p->noloop;
    for (uint32_t k = 0; k < n;) {
        uint32_t len;
        if (S->in_trans) {
            len = h->trans_samples - S->pos; if (len > n - k) len = n - k;
            nibcpy(o, k, S->trans, S->pos, len);
            S->pos += len;
            if (S->pos == h->trans_samples) { S->in_trans = 0; S->pos = h->resume; }
        } else if (loop && S->pos == h->trans_start) {   /* reached the transition point: enter the transition segment */
            if (c == 0) aica_ast_stats.loops++;
            S->in_trans = 1; S->pos = 0;
            continue;
        } else if (S->pos < h->end) {
            uint32_t lim = loop ? h->trans_start : h->end, be = (S->pos / AST_BLOCK + 1) * AST_BLOCK;
            if (be < lim) lim = be;
            len = lim - S->pos; if (len > n - k) len = n - k;
            nibcpy(o, k, main_block(p, c, S->pos / AST_BLOCK), S->pos % AST_BLOCK, len);
            S->pos += len;
        } else {                                        /* end: +0/-0 codes at the minimum step = silence */
            static const uint8_t sil = 0x80;            /* sample k: code 0 if k even, 8 if odd (byte 0x80) */
            uint32_t real = k;
            if (k & 1) { nibcpy(o, k, &sil, 1, 1); k++; }
            memset(o + k / 2, 0x80, (n - k) / 2);
            if ((n - k) & 1) nibcpy(o, n - 1, &sil, 0, 1);
            return real;
        }
        k += len;
    }
    return n;
}
static void put(aica_ast_t *p, int c, uint32_t aram, uint32_t n) {
    DC_CRUMB(CR_AST, aram, n | (uint32_t)c << 28);
    if (dc_dma_aica && dc_dma_wait) {
        dc_dma_ticket t = dc_dma_aica(aram, p->out[c], n, 0, NULL, NULL);
        if (t) { p->tk[c] = t; aica_ast_stats.dma++; return; }
    }
    spu_memload(aram, p->out[c], n);
}
static void out_wait(aica_ast_t *p, int c) {        /* out[c] may be rewritten / its ring segment played */
    if (p->tk[c]) { dc_dma_wait(DC_DMA_AICA_ENGINE, p->tk[c]); p->tk[c] = 0; }
}
static void refill_block(aica_ast_t *p) {
    uint64_t t0 = timer_us_gettime64();
    uint32_t off = (uint32_t)(p->written % RING_SMP) / 2, bb = AST_BLOCK / 2;
    for (int c = 0; c < p->h.channels; c++) {
        out_wait(p, c);                                 /* previous block (>= 2 blocks ahead of the cursor) has landed */
        uint32_t real = produce(p, c, p->out[c], AST_BLOCK);   /* all channels share positions: channel 0 decides */
        if (c == 0 && real < AST_BLOCK && !p->done_src) { p->done_src = 1; p->end_at = p->written + real; }
        put(p, c, p->ring[c] + off, bb);
    }
    p->written += AST_BLOCK;
    aica_ast_stats.refills++; aica_ast_stats.bytes += bb * p->h.channels;
    aica_ast_stats.refill_us += (uint32_t)(timer_us_gettime64() - t0);
}

/* next refill's main-stream data can be read (sequential sources, aica_ast_set_avail): one-shot streams read block
 * written / AST_BLOCK of every channel, i.e. the file up to the end of that block */
static int can_refill(aica_ast_t *p) {
    const src_t *S = &p->s[0];
    if (!p->avail || S->in_trans || S->pos >= p->h.end) return 1;
    return p->avail(p->ctx, p->h.main_off + (S->pos / AST_BLOCK + 1) * p->h.channels * (AST_BLOCK / 2));
}

aica_ast_t *aica_ast_open(ast_read_fn rd, void *ctx) {
    aica_ast_t *p = calloc(1, sizeof *p);
    if (!p) return NULL;
    p->rd = rd; p->ctx = ctx;
    if (rd(ctx, 0, &p->h, sizeof p->h) != (int)sizeof p->h || memcmp(p->h.magic, "AST1", 4) || !p->h.channels ||
        p->h.channels > AST_MAXCH || p->h.block != AST_BLOCK) { printf("AICA MISS stream: not an AST1 file\n"); free(p); return NULL; }
    aica_sd_init();
    if (p->h.flags & AST_LOOP) trans_alloc(p);
    for (int c = 0; c < p->h.channels; c++) {
        p->out[c] = memalign(32, AST_BLOCK / 2);
        p->ch[c] = aica_stream_alloc();
        p->ring[c] = snd_mem_malloc(RING_SMP / 2);
        p->s[c].cache = memalign(32, AST_BLOCK / 2); p->s[c].cblk = -1;
        if ((p->h.flags & AST_LOOP) && p->s[c].trans)
            rd(ctx, p->h.trans_off + (uint32_t)c * p->h.trans_stride, p->s[c].trans, p->h.trans_stride);
        if (p->ch[c] < 0 || !p->ring[c] || !p->s[c].cache || !p->out[c] || ((p->h.flags & AST_LOOP) && !p->s[c].trans)) {
            printf("AST: no AICA channel / sound RAM for channel %d\n", c);
            for (int k = c + 1; k < p->h.channels; k++) p->ch[k] = -1;
            aica_ast_close(p);
            return NULL;
        }
    }
    uint32_t seen = 0;
    for (uint32_t i = 0; i < p->h.orig_channels && i < AST_MAXCH; i++) {
        uint32_t sc = (p->h.chmap >> (4 * i)) & 15;
        if (sc < p->h.channels && !(seen & (1u << sc))) {
            seen |= 1u << sc; p->span[sc] = (uint8_t)((p->h.pans >> (2 * i)) & 3); p->slayer[sc] = (uint8_t)((p->h.layers >> (4 * i)) & 15);
        }
    }
    for (int l = 0; l < AST_MAXCH; l++) p->ldb[l] = 0;
    printf("AICA-AST: open %u ch (orig %lu) %lu Hz loop=%d end=%lu ls=%lu le=%lu trans=%lu rings", p->h.channels, (unsigned long)p->h.orig_channels,
           (unsigned long)p->h.rate, (int)(p->h.flags & AST_LOOP), (unsigned long)p->h.end, (unsigned long)p->h.loop_start,
           (unsigned long)p->h.loop_end, (unsigned long)p->h.trans_samples);
    for (int c = 0; c < p->h.channels; c++) printf(" ch%d@%#lx", p->ch[c], (unsigned long)p->ring[c]);
    printf("\n");
    return p;
}
uint32_t aica_ast_ring(aica_ast_t *p, int c) { return c >= 0 && c < p->h.channels ? p->ring[c] : 0; }

/* AICA pitch registers bracketing a rate in Hz. The AICA cannot play most rates exactly (48000 Hz: FNS 90 -> 47976,
 * FNS 91 -> 48019 Hz); aica_ast_poll() switches between the two so the long-term rate equals the file rate against
 * the SH-4 clock (the original SPU2 played 48 kHz exactly). For negative octaves the step is 1 << -oct FNS units so
 * the two registers differ also where the emulator truncates the phase increment. */
static void pitch_pair(uint32_t hz, uint32_t *lo, uint32_t *hi) {
    int oct = 0; double r = hz / 44100.0;
    while (r >= 2.0 && oct < 7) { r /= 2; oct++; }
    while (r < 1.0 && oct > -8) { r *= 2; oct--; }
    int step = oct < 0 ? 1 << -oct : 1;
    int f = (int)((r - 1.0) * 1024.0) / step * step;   /* exact model: rate(f) <= hz < rate(f + step) */
    if (f < 0) f = 0;
    int g = f + step > 1023 ? f : f + step;
    if ((1024 + f) / 1024.0 == r) g = f;               /* exact */
    *lo = ((uint32_t)(oct & 15) << 11) | (uint32_t)f;
    *hi = ((uint32_t)(oct & 15) << 11) | (uint32_t)g;
}
static void level(aica_ast_t *p, int c) {
    int db = p->db + p->ldb[p->slayer[c]];                   /* 0.1 dB; AICA TL step 0.375 dB */
    uint32_t tl = db <= -960 ? 255u : db >= 0 ? 0u : (uint32_t)((-db * 4 + 7) / 15);
    if (tl > 255) tl = 255;
    if (p->paused) tl = 255;
    static const uint32_t dipan[4] = { 0, 0x1F, 0x0F, 0 };   /* centre, hard left, hard right */
    uint32_t pan = p->mono ? 0 : dipan[p->span[c]];
    g2_write_32(CH(p->ch[c], 0x24), 0xF00u | pan);
    g2_write_32(CH(p->ch[c], 0x28), tl << 8 | 0x24);
}
static int db_of(uint32_t vol256) { return vol256 >= 256 ? 0 : vol256 ? (int)(200.0 * __builtin_log10(vol256 / 256.0) - 0.5) : -960; }
void aica_ast_prepare(aica_ast_t *p, uint32_t nblocks) {
    if (nblocks > AST_RING) nblocks = AST_RING;
    while (p->written < (uint64_t)nblocks * AST_BLOCK && can_refill(p)) refill_block(p);
    for (int c = 0; c < p->h.channels; c++) out_wait(p, c);   /* prefilled blocks in sound RAM before key-on */
}
void aica_ast_go(aica_ast_t *p) {
    pitch_pair(p->h.rate, &p->pr_lo, &p->pr_hi);
    uint32_t pr = p->pr_cur = p->pr_hi;
    uint64_t go = 0;
    for (int c = 0; c < p->h.channels; c++) {
        uint32_t a = p->ring[c], r0 = (3u << 7) | (1u << 9) | ((a >> 16) & 0x7F);   /* ADPCM long stream, loop the ring */
        g2_write_32(CH(p->ch[c], 0x00), r0);
        g2_write_32(CH(p->ch[c], 0x04), a & 0xFFFF);
        g2_write_32(CH(p->ch[c], 0x08), 0);
        g2_write_32(CH(p->ch[c], 0x0C), RING_SMP);       /* LEA = sample count: [0, RING_SMP) loops */
        g2_write_32(CH(p->ch[c], 0x10), 0x1F);
        g2_write_32(CH(p->ch[c], 0x14), 0xF << 10 | 0x1F);
        g2_write_32(CH(p->ch[c], 0x18), p->paused ? PARK_PITCH : pr);
        g2_write_32(CH(p->ch[c], 0x1C), 0); g2_write_32(CH(p->ch[c], 0x20), 0);
        level(p, c);
        g2_write_32(CH(p->ch[c], 0x00), r0 | 0x4000u);
        go |= 1ull << p->ch[c];
    }
    aica_stream_go(go);                                     /* one KYONEX: all channels start on the same sample */
    p->playing = 1; p->lastca = 0; p->played = 0; p->t0 = timer_us_gettime64(); p->pause_t = p->t0;
}
void aica_ast_start(aica_ast_t *p, uint32_t vol256) {
    p->db = db_of(vol256);
    aica_ast_prepare(p, AST_RING);
    aica_ast_go(p);
}
/* samples played: CA deltas of channel 0 modulo the ring (read at least once per ring period: 1.0 s at 48 kHz) */
static void advance(aica_ast_t *p) {
    uint32_t ca = aica_chan_pos(p->ch[0]) & 0xFFFF;
    p->played += ca >= p->lastca ? ca - p->lastca : ca + RING_SMP - p->lastca;
    p->lastca = ca;
}
uint64_t aica_ast_clock(aica_ast_t *p) {
    if (p->playing) advance(p);
    return p->done_src && p->played > p->end_at ? p->end_at : p->played;
}
uint32_t aica_ast_buffered(aica_ast_t *p) { return p->written > p->played ? (uint32_t)(p->written - p->played) : 0; }
void aica_ast_set_avail(aica_ast_t *p, int (*avail)(void *ctx, uint32_t end_off)) { p->avail = avail; }
void aica_ast_stop(aica_ast_t *p) {
    if (p->playing) for (int c = 0; c < p->h.channels; c++) aica_stream_stop(p->ch[c]);
    p->playing = 0;
}
int aica_ast_poll(aica_ast_t *p) {
    if (!p->playing) return 0;
    advance(p);
    if (p->done_src && p->played >= p->end_at) {               /* non-looping stream fully played (loops before included) */
        for (int c = 0; c < p->h.channels; c++) aica_stream_stop(p->ch[c]);
        p->playing = 0;
        return 0;
    }
    if (!p->paused) {
        /* rate lock: played samples vs SH-4 time x file rate, +-2 ms hysteresis */
        int64_t err = (int64_t)p->played - (int64_t)((timer_us_gettime64() - p->t0) * p->h.rate / 1000000u);
        int64_t thr = p->h.rate / 500;
        uint32_t want = err > thr ? p->pr_lo : err < -thr ? p->pr_hi : p->pr_cur;
        if (want != p->pr_cur) {
            p->pr_cur = want;
            for (int c = 0; c < p->h.channels; c++) g2_write_32(CH(p->ch[c], 0x18), want);
            aica_ast_stats.pitch_sw++;
        }
        if (err > aica_ast_stats.err_max) aica_ast_stats.err_max = (int32_t)err;
        if (err < aica_ast_stats.err_min) aica_ast_stats.err_min = (int32_t)err;
    }
    while (p->written - p->played <= (AST_RING - 1) * AST_BLOCK && !(p->done_src && p->written >= p->played + RING_SMP) && can_refill(p))
        refill_block(p);
    return 1;
}
/* Pause: the AICA cannot hold a channel, so a paused stream is parked: muted (TL 255) and slowed to the lowest rate
 * (OCT -8, FNS 0: 172 samples/s), keeping the decoder state consistent with the ring; resume restores pitch and level.
 * Difference from the original (PS2RNA stops output exactly): resume continues 172 samples per paused second later. */
void aica_ast_pause(aica_ast_t *p, int sw) {
    sw = sw != 0;
    if (sw == p->paused) return;
    p->paused = sw;
    uint64_t now = timer_us_gettime64();
    if (p->playing)
        for (int c = 0; c < p->h.channels; c++) { g2_write_32(CH(p->ch[c], 0x18), sw ? PARK_PITCH : p->pr_cur); level(p, c); }
    if (sw) p->pause_t = now;
    else p->t0 = now - p->played * 1000000u / p->h.rate;   /* rate lock restarts from the current position */
}
void aica_ast_set_loop(aica_ast_t *p, int on) { p->noloop = !on; }
void aica_ast_set_db(aica_ast_t *p, int db10) { p->db = db10; for (int c = 0; c < p->h.channels; c++) if (p->ch[c] >= 0) level(p, c); }
void aica_ast_set_layer_db(aica_ast_t *p, int layer, int db10) {
    if (layer < 0 || layer >= AST_MAXCH) return;
    p->ldb[layer] = db10;
    for (int c = 0; c < p->h.channels; c++) if (p->ch[c] >= 0 && p->slayer[c] == layer) level(p, c);
}
void aica_ast_set_mono(aica_ast_t *p, int on) { p->mono = on != 0; for (int c = 0; c < p->h.channels; c++) if (p->ch[c] >= 0) level(p, c); }
int aica_ast_layer_of(aica_ast_t *p, int c) { return c >= 0 && c < p->h.channels ? p->slayer[c] : -1; }
const ast_hdr_t *aica_ast_hdr(aica_ast_t *p) { return &p->h; }
void aica_ast_set_vol(aica_ast_t *p, uint32_t vol256) { aica_ast_set_db(p, db_of(vol256)); }
void aica_ast_set_layer_vol(aica_ast_t *p, int layer, uint32_t vol256) { aica_ast_set_layer_db(p, layer, db_of(vol256)); }
uint64_t aica_ast_played(aica_ast_t *p) { return p->played; }
int aica_ast_src_done(aica_ast_t *p) { return p->done_src; }
int aica_ast_playing(aica_ast_t *p) { return p->playing; }
void aica_ast_close(aica_ast_t *p) {
    if (!p) return;
    for (int c = 0; c < p->h.channels; c++) {
        if (p->ch[c] >= 0) aica_stream_free(p->ch[c]);
        p->ch[c] = -1;
        if (p->ring[c]) snd_mem_free(p->ring[c]);
        p->ring[c] = 0;
        out_wait(p, c);
        free(p->s[c].cache); free(p->out[c]); p->s[c].cache = p->out[c] = NULL;
    }
    trans_free(p);
    free(p);
}
