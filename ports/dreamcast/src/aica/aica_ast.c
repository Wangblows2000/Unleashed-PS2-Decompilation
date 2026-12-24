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
#include <dc/vblank.h>
#include <stdio.h>
#include "platform/dc_hwwatch.h"
#include <arch/timer.h>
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

#define AST_RING   AST_RING_BLOCKS              /* blocks per ring: 49152 samples (1.0 s at 48 kHz, 1.5 s at 32 kHz), 24 KiB/channel;
                                                   LEA is 16-bit: at most 7 blocks */
#define RING_SMP   (AST_RING * AST_BLOCK)
#define REGBASE    0xA0700000u
#define CH(c, r)   (REGBASE + (uint32_t)(c) * 0x80u + (r))
#define PARK_PITCH 0x4000u                      /* OCT -8, FNS 0 */
#define PARK_RATE  172u                         /* samples/s at PARK_PITCH */
/* Starvation guard (every stream): the cursor must never reach ring data that was not written for it. Past the end of
 * the written data the AICA decodes stale ring blocks, and as the ADPCM decoder state runs on (PCMS 3) every later
 * block decodes against the wrong state too: loud bursts and level pumping until the step re-converges, and a ring
 * that is never refilled again repeats its 1.5 s forever. So a stream whose written data runs below LOW_SMP ahead of
 * the cursor is parked (muted, slowest rate: the decoder stays on valid data) and resumes at HIGH_SMP. The check runs
 * after every refill and at every vblank (guard_irq), so it holds while the refilling thread waits on the disc. */
#define LOW_SMP    AST_BLOCK
#define HIGH_SMP   (2u * AST_BLOCK)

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
    uint64_t rbase;                             /* ring offset 0 holds stream sample rbase (moved only by resync) */
    uint64_t adv_t;                             /* time of the last CA read (us): plausibility of the next one */
    uint64_t t0;                                /* key-on time (us): rate lock reference */
    uint32_t pr_lo, pr_hi, pr_cur;              /* AICA pitch registers just below / above the file rate */
    int done_src, playing, noloop, paused; uint32_t vol;
    int starved, parked;                        /* starved: guard park; parked: channels programmed parked (paused || starved) */
    int overrun;                                /* the guard saw the cursor past the written data: resync on the thread side */
    uint32_t underruns, overruns; int64_t over_by; uint64_t starve_t, starve_us;
    int db, ldb[AST_MAXCH];                     /* output level, 0.1 dB units (CRI convention: 0 .. -960) */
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
    uint32_t t0 = (uint32_t)timer_us_gettime64();
    spu_memload(aram, p->out[c], n);
    dc_perf_add(DCP_AICA, (uint32_t)timer_us_gettime64() - t0);   /* perf line (src/prof/dc_hud.c) */
}
static void out_wait(aica_ast_t *p, int c) {        /* out[c] may be rewritten / its ring segment played */
    if (p->tk[c]) { dc_dma_wait(DC_DMA_AICA_ENGINE, p->tk[c]); p->tk[c] = 0; }
}
static void refill_block(aica_ast_t *p) {
    uint64_t t0 = timer_us_gettime64();
    uint32_t off = (uint32_t)((p->written - p->rbase) % RING_SMP) / 2, bb = AST_BLOCK / 2;
    for (int c = 0; c < p->h.channels; c++) {
        out_wait(p, c);                                 /* previous block (>= 2 blocks ahead of the cursor) has landed */
        uint32_t real = produce(p, c, p->out[c], AST_BLOCK);   /* all channels share positions: channel 0 decides */
        if (c == 0 && real < AST_BLOCK && !p->done_src) { p->done_src = 1; p->end_at = p->written + real; }
        put(p, c, p->ring[c] + off, bb);
    }
    irq_mask_t m = irq_disable();                       /* the vblank guard reads written */
    p->written += AST_BLOCK;
    irq_restore(m);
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
static void level(aica_ast_t *p, int c) {                 /* IRQs masked by the caller (parked is guard state) */
    int db = p->db + p->ldb[p->slayer[c]];                   /* 0.1 dB; AICA TL step 0.375 dB */
    uint32_t tl = db <= -960 ? 255u : db >= 0 ? 0u : (uint32_t)((-db * 4 + 7) / 15);
    if (tl > 255) tl = 255;
    if (p->parked) tl = 255;
    static const uint32_t dipan[4] = { 0, 0x1F, 0x0F, 0 };   /* centre, hard left, hard right */
    uint32_t pan = p->mono ? 0 : dipan[p->span[c]];
    g2_write_32(CH(p->ch[c], 0x24), 0xF00u | pan);
    g2_write_32(CH(p->ch[c], 0x28), tl << 8 | 0x24);
}
static void levels(aica_ast_t *p, int layer) {           /* thread side: every channel (layer < 0) or one AIX layer */
    irq_mask_t m = irq_disable();
    for (int c = 0; c < p->h.channels; c++) if (p->ch[c] >= 0 && (layer < 0 || p->slayer[c] == layer)) level(p, c);
    irq_restore(m);
}
/* Park state = user pause || starvation. IRQs masked. Unparking restarts the rate lock from the current position. */
static void park_apply(aica_ast_t *p) {
    int want = p->paused || p->starved;
    if (want == p->parked) return;
    p->parked = want;
    if (!want) p->t0 = timer_us_gettime64() - p->played * 1000000u / p->h.rate;
    if (p->playing)
        for (int c = 0; c < p->h.channels; c++) { g2_write_32(CH(p->ch[c], 0x18), want ? PARK_PITCH : p->pr_cur); level(p, c); }
}
static int db_of(uint32_t vol256) { return vol256 >= 256 ? 0 : vol256 ? (int)(200.0 * __builtin_log10(vol256 / 256.0) - 0.5) : -960; }

/* samples played: CA deltas of channel 0 modulo the ring. IRQs masked (thread side) or the vblank guard, so no two
 * reads are a whole ring period apart. The cursor cannot move faster than the file rate (+10 %, +128 samples of read
 * latency). A delta beyond that is a wrong read: the monitor still showed the previously selected channel (another
 * stream's ring, an SE voice) or a value behind the last one, which as a ring wrap counted almost a whole ring. Before,
 * one such read moved played past written and the unsigned written - played stopped every refill for good: the ring
 * then repeated its 1.5 s for as long as the stream lived. So the position is read again after a full AICA sample
 * period of monitor settle (aica_chan_pos_settled); if even that is impossible, the previous reading was the wrong one
 * and counting restarts from this one. */
static void advance(aica_ast_t *p) {
    uint64_t now = timer_us_gettime64();
    uint32_t ca = aica_chan_pos(p->ch[0]) & 0xFFFF;
    uint64_t lim = (now - p->adv_t) * p->h.rate * 11u / 10000000u + 128u;
    uint32_t d = ca >= p->lastca ? ca - p->lastca : ca + RING_SMP - p->lastca;
    if (ca >= RING_SMP || d > lim) {
        if (ca < RING_SMP && d > RING_SMP / 2) aica_ast_stats.pos_back++;   /* counted as a ~whole ring before */
        ca = aica_chan_pos_settled(p->ch[0]) & 0xFFFF;
        if (ca >= RING_SMP) ca = p->lastca;                  /* still no position: count nothing this time */
        d = ca >= p->lastca ? ca - p->lastca : ca + RING_SMP - p->lastca;
        /* a settled read is the channel's own position, so the earlier value was the wrong one: count the time
         * since it at the stream rate (keeps the cursor estimate on real time; a 0 here let it fall behind and the
         * refills overwrote ring audio not yet played) */
        if (d > lim) { d = (uint32_t)((now - p->adv_t) * p->h.rate / 1000000u); if (d > lim) d = lim; aica_ast_stats.pos_resets++; }
    }
    p->played += d;
    p->lastca = ca; p->adv_t = now;
}
/* Is a position read due? A read selects the stream's channel in the monitor, and with another channel shown before
 * (the driver polls ENVX of its voices all the time) it waits a whole sample period, 25 us, with interrupts masked:
 * for each stream at every vblank and twice a poll that was 0.3 (Dragon Road) to 0.7 ms (0x37) a game update. Between
 * reads the cursor moves at the file rate, so a read is only needed where the answer can matter: the cursor may be
 * within LOW_SMP of the written data (guard), has freed a block of the ring, or has reached the end of the stream -
 * each with the fastest cursor advance() accepts - and every POS_US for the rate lock. A parked stream hardly moves. */
#define POS_US 100000u
static int pos_due(const aica_ast_t *p, int refill) {
    const uint64_t dt = timer_us_gettime64() - p->adv_t;
    if (dt >= POS_US) return 1;
    const int64_t far = (int64_t)(p->played + (p->parked ? 0 : (uint32_t)dt * (p->h.rate / 100u) / 9000u) + 128u), ahead = (int64_t)p->written - far;
    if (p->done_src) return far >= (int64_t)p->end_at;
    return ahead < (int64_t)LOW_SMP || (refill && ahead <= (int64_t)((AST_RING - 1) * AST_BLOCK));
}
/* Starvation check after a position update (IRQs masked): park below LOW_SMP of written data ahead of the cursor,
 * resume at HIGH_SMP or once a one-shot source has been fully written. A cursor already past the written data is an
 * overrun: parked at once here, resynced on the thread side (aica_ast_poll). */
static void guard(aica_ast_t *p) {
    int64_t ahead = (int64_t)(p->written - p->played);
    if (!p->done_src) {
        if (ahead < 0 && !p->overrun) { p->overrun = 1; p->over_by = -ahead; p->overruns++; aica_ast_stats.overruns++; }
        if (!p->starved && ahead < (int64_t)LOW_SMP) {
            p->starved = 1; p->underruns++; aica_ast_stats.underruns++; p->starve_t = timer_us_gettime64();
            park_apply(p);
        }
    }
    if (p->starved && !p->overrun && (p->done_src || ahead >= (int64_t)HIGH_SMP)) {
        p->starved = 0; p->starve_us += timer_us_gettime64() - p->starve_t;
        park_apply(p);
    }
}
/* Playing streams, checked at every vblank (interrupt context: also while the refilling thread waits on the disc) */
#define NLIVE 8
static aica_ast_t *g_live[NLIVE];
static int g_guard_hooked;
static void guard_irq(uint32_t code, void *data) {
    (void)code; (void)data;
    for (int i = 0; i < NLIVE; i++) {
        aica_ast_t *p = g_live[i];
        if (p && p->playing && !p->starved && pos_due(p, 0)) { advance(p); guard(p); }
    }
}
static void live_set(aica_ast_t *p, int on) {
    irq_mask_t m = irq_disable();
    for (int i = 0; i < NLIVE; i++) if (g_live[i] == p) g_live[i] = NULL;
    for (int i = 0; on && i < NLIVE; i++) if (!g_live[i]) { g_live[i] = p; break; }
    irq_restore(m);
    if (on && !g_guard_hooked && vblank_handler_add(guard_irq, NULL) >= 0) g_guard_hooked = 1;
}

void aica_ast_prepare(aica_ast_t *p, uint32_t nblocks) {
    if (nblocks > AST_RING) nblocks = AST_RING;
    while (p->written - p->rbase < (uint64_t)nblocks * AST_BLOCK && can_refill(p)) refill_block(p);
    for (int c = 0; c < p->h.channels; c++) out_wait(p, c);   /* prefilled blocks in sound RAM before key-on */
}
/* program every channel on its ring and key them on together (IRQs masked; parked state as p->parked) */
static void key_on(aica_ast_t *p) {
    uint32_t r0 = 0;
    for (int c = 0; c < p->h.channels; c++) {
        uint32_t a = p->ring[c];
        r0 = (3u << 7) | (1u << 9) | ((a >> 16) & 0x7F);                       /* ADPCM long stream, loop the ring */
        g2_write_32(CH(p->ch[c], 0x00), r0);
        g2_write_32(CH(p->ch[c], 0x04), a & 0xFFFF);
        g2_write_32(CH(p->ch[c], 0x08), 0);
        g2_write_32(CH(p->ch[c], 0x0C), RING_SMP);       /* LEA = sample count: [0, RING_SMP) loops */
        g2_write_32(CH(p->ch[c], 0x10), 0x1F);
        g2_write_32(CH(p->ch[c], 0x14), 0xF << 10 | 0x1F);
        g2_write_32(CH(p->ch[c], 0x18), p->parked ? PARK_PITCH : p->pr_cur);
        g2_write_32(CH(p->ch[c], 0x1C), 0); g2_write_32(CH(p->ch[c], 0x20), 0);
        level(p, c);
        g2_write_32(CH(p->ch[c], 0x00), r0 | 0x4000u);
    }
    /* one KYONEX: all channels start on the same sample. Written with the last channel's own register 0 value (the
     * write sets that channel's PCMS / LPCTL / SA bits too), not read back from the AICA first */
    g2_write_32(CH(p->ch[p->h.channels - 1], 0x00), r0 | 0xC000u);
    p->lastca = 0; p->adv_t = timer_us_gettime64();
}
void aica_ast_go(aica_ast_t *p) {
    pitch_pair(p->h.rate, &p->pr_lo, &p->pr_hi);
    p->pr_cur = p->pr_hi;
    irq_mask_t m = irq_disable();
    p->starved = 0; p->overrun = 0; p->parked = p->paused;
    key_on(p);
    p->playing = 1; p->played = p->rbase; p->t0 = timer_us_gettime64();
    irq_restore(m);
    live_set(p, 1);
}
void aica_ast_start(aica_ast_t *p, uint32_t vol256) {
    p->db = db_of(vol256);
    aica_ast_prepare(p, AST_RING);
    aica_ast_go(p);
}
uint64_t aica_ast_clock(aica_ast_t *p) {
    irq_mask_t m = irq_disable();
    if (p->playing) advance(p);
    uint64_t c = p->played;
    irq_restore(m);
    return p->done_src && c > p->end_at ? p->end_at : c;
}
uint32_t aica_ast_buffered(aica_ast_t *p) {
    irq_mask_t m = irq_disable();
    uint64_t w = p->written, pl = p->played;
    irq_restore(m);
    return w > pl ? (uint32_t)(w - pl) : 0;
}
void aica_ast_set_avail(aica_ast_t *p, int (*avail)(void *ctx, uint32_t end_off)) { p->avail = avail; }
void aica_ast_stop(aica_ast_t *p) {
    live_set(p, 0);
    if (p->playing) for (int c = 0; c < p->h.channels; c++) aica_stream_stop(p->ch[c]);
    p->playing = 0;
}
/* Overrun recovery (thread side): the AICA has decoded ring data that was not written for this pass, so its ADPCM state
 * no longer belongs to the stream. Key off, start the ring again at offset 0 with the next stream data and key on
 * (decoder state reset). The clock (played) runs on; the source continues where it was. Logged as AST-GUARD: the
 * guard exists so that this never happens. */
static void resync(aica_ast_t *p) {
    live_set(p, 0);
    for (int c = 0; c < p->h.channels; c++) aica_stream_stop(p->ch[c]);
    p->playing = 0;
    printf("AST-GUARD: stream overrun ch%d: the cursor ran %ld samples past the written data (%lu Hz, written %llu), "
           "stale ring audio decoded; resync\n", p->ch[0], (long)p->over_by, (unsigned long)p->h.rate,
           (unsigned long long)p->written);
    p->rbase = p->written = p->played;
    aica_ast_prepare(p, 2);
    irq_mask_t m = irq_disable();
    p->starved = 0; p->overrun = 0; p->parked = p->paused;
    key_on(p);
    p->playing = 1; p->t0 = timer_us_gettime64() - p->played * 1000000u / p->h.rate;
    irq_restore(m);
    live_set(p, 1);
}
int aica_ast_poll(aica_ast_t *p) {
    if (!p->playing) return 0;
    irq_mask_t m = irq_disable();
    const int due = p->starved || p->overrun || pos_due(p, 1);
    if (due) { advance(p); guard(p); }
    int over = p->overrun;
    irq_restore(m);
    if (over) resync(p);
    if (p->done_src && p->played >= p->end_at) {               /* non-looping stream fully played (loops before included) */
        live_set(p, 0);
        for (int c = 0; c < p->h.channels; c++) aica_stream_stop(p->ch[c]);
        p->playing = 0;
        return 0;
    }
    if (!due) return 1;                                        /* nothing to refill, no new position for the rate lock */
    m = irq_disable();
    if (!p->parked) {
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
    irq_restore(m);
    const uint64_t w0 = p->written;
    for (;;) {                                                  /* written - played: signed (the cursor may be ahead) */
        m = irq_disable();
        int64_t ahead = (int64_t)(p->written - p->played);
        irq_restore(m);
        if (ahead > (int64_t)((AST_RING - 1) * AST_BLOCK) || (p->done_src && ahead >= (int64_t)RING_SMP) || !can_refill(p)) break;
        refill_block(p);
    }
    if (p->written != w0) {                                     /* the refill took its time (drive) */
        m = irq_disable();
        advance(p);
        guard(p);
        irq_restore(m);
    }
    return 1;
}
/* Pause: the AICA cannot hold a channel, so a paused stream is parked: muted (TL 255) and slowed to the lowest rate
 * (OCT -8, FNS 0: 172 samples/s), keeping the decoder state consistent with the ring; resume restores pitch and level.
 * Difference from the original (PS2RNA stops output exactly): resume continues 172 samples per paused second later.
 * A starved stream (guard) stays parked after a resume until its data is back. */
void aica_ast_pause(aica_ast_t *p, int sw) {
    sw = sw != 0;
    if (sw == p->paused) return;
    irq_mask_t m = irq_disable();
    if (p->playing) advance(p);                                 /* the rate lock restarts from played */
    p->paused = sw;
    park_apply(p);
    irq_restore(m);
}
void aica_ast_set_loop(aica_ast_t *p, int on) { p->noloop = !on; }
void aica_ast_set_db(aica_ast_t *p, int db10) { p->db = db10; levels(p, -1); }
void aica_ast_set_layer_db(aica_ast_t *p, int layer, int db10) {
    if (layer < 0 || layer >= AST_MAXCH) return;
    p->ldb[layer] = db10;
    levels(p, layer);
}
void aica_ast_set_mono(aica_ast_t *p, int on) { p->mono = on != 0; levels(p, -1); }
int aica_ast_layer_of(aica_ast_t *p, int c) { return c >= 0 && c < p->h.channels ? p->slayer[c] : -1; }
const ast_hdr_t *aica_ast_hdr(aica_ast_t *p) { return &p->h; }
void aica_ast_set_vol(aica_ast_t *p, uint32_t vol256) { aica_ast_set_db(p, db_of(vol256)); }
void aica_ast_set_layer_vol(aica_ast_t *p, int layer, uint32_t vol256) { aica_ast_set_layer_db(p, layer, db_of(vol256)); }
uint64_t aica_ast_played(aica_ast_t *p) { return p->played; }
int aica_ast_src_done(aica_ast_t *p) { return p->done_src; }
int aica_ast_playing(aica_ast_t *p) { return p->playing; }
uint32_t aica_ast_underruns(aica_ast_t *p) { return p->underruns; }
void aica_ast_close(aica_ast_t *p) {
    if (!p) return;
    live_set(p, 0);
    if (p->ch[0] >= 0 && p->played)
        printf("AICA-AST: close ch%d played %llu (%lu Hz): underrun parks %lu (%lu ms), overruns %lu | all streams: "
               "position rereads %lu (behind the last %lu) resets %lu, ENVX end confirms %lu\n", p->ch[0],
               (unsigned long long)p->played, (unsigned long)p->h.rate, (unsigned long)p->underruns,
               (unsigned long)((p->starve_us + (p->starved ? timer_us_gettime64() - p->starve_t : 0)) / 1000u),
               (unsigned long)p->overruns, (unsigned long)aica_sd_stats.pos_rereads, (unsigned long)aica_ast_stats.pos_back,
               (unsigned long)aica_ast_stats.pos_resets,
               (unsigned long)aica_sd_stats.envx_confirms);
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
