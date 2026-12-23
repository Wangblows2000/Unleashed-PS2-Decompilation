/* Dreamcast movie player (see dc_movie.h). */
#include "platform/dc_crumb.h"
#include "dc_movie.h"
#include <string.h>
#include <kos.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include <dc/sq.h>
#include "../dma/dc_dma.h"
#include "../mem/dc_cold.h"
#include "../mem/dc_pvrmem.h"   /* DC_PVRMEM_FITS: the largest VRAM hole */

#define MB_BYTES 384u
/* PVR kick guard (src/pvr/pvr_ta.c): the PVR idle around each converted frame. Weak: tests/movie links no backend. */
extern void ta_yuv_begin(void) __attribute__((weak));
extern void ta_yuv_end(int complete) __attribute__((weak));
extern void gs_pvr_vfree(pvr_ptr_t p, uint32_t bytes) __attribute__((weak));   /* gs_pvr.c: freed once no frame reads it */
extern int gs_pvr_vdrain(void) __attribute__((weak));
static int yuv_open;   /* a frame's conversion is running (ta_yuv_begin done, ta_yuv_end due) */
static void yuv_close(int complete) { if (yuv_open) { yuv_open = 0; if (ta_yuv_end) ta_yuv_end(complete); } }
static inline uint64_t now_us(void) { return timer_us_gettime64(); }

/* ---------------- sizes / setup ---------------- */
static int pow2ge(int v) { int p = 8; while (p < v) p <<= 1; return p; }
static size_t row_bytes_for(int w) { return (size_t)(pow2ge((w + 15) & ~15) / 16) * MB_BYTES; }
size_t dcmv_work_size(int w, int h) {
    return m1v_mem_size(w, h) + DCMV_VBUF + 2 * row_bytes_for(w) + 256;
}

static void fill_black_mb(uint8_t *p, int n) {
    int i;
    for (i = 0; i < n; i++, p += MB_BYTES) { memset(p, 128, 128); memset(p + 128, 16, 256); }
}

static uint32_t tex_bytes(const dcmv *m) { return (uint32_t)m->texw * (uint32_t)(m->mbh * 16 + 16) * 2; }
int dcmv_create(dcmv *m, int w, int h, void *work, size_t worksz, int flags) {
    uint8_t *p = (uint8_t *)(((uintptr_t)work + 31) & ~(uintptr_t)31);
    int k;
    memset(m, 0, sizeof *m);
    if (worksz < dcmv_work_size(w, h) || w > 1024 || h > 1024) return -1;
    m->w = w; m->h = h; m->mbw = (w + 15) / 16; m->mbh = (h + 15) / 16;
    m->texw = pow2ge(m->mbw * 16); m->texh = pow2ge(m->mbh * 16);
    m->flags = flags; m->use_sq = flags & DCMV_F_SQ;
    m->row_bytes = (uint32_t)row_bytes_for(w);
    dc_dma_init();                                      /* idempotent; YUV rows fall back to store queues without it */
    m1v_init(&m->dec, w, h, p); p += m1v_mem_size(w, h);
    p = (uint8_t *)(((uintptr_t)p + 31) & ~(uintptr_t)31);
    m->vbuf = p; p += DCMV_VBUF;
    for (k = 0; k < 2; k++) {
        m->rowbuf[k] = p; p += m->row_bytes;
        fill_black_mb(m->rowbuf[k], m->texw / 16);   /* real MBs overwrite slots [0, mbw); padding stays black */
    }
    for (k = 0; k < 2; k++) {
        size_t sz = tex_bytes(m);
        size_t av = pvr_mem_available();
        if (av < sz + 65536) dc_cold_l2_release((uint32_t)(sz + 65536 - av));   /* code-page cache in VRAM first */
        while (!DC_PVRMEM_FITS(sz) && dc_cold_l2_release((uint32_t)sz)) ;   /* no hole of sz yet: more slots (lowest first) */
        m->tex[k] = DC_PVRMEM_FITS(sz) ? pvr_mem_malloc(sz) : NULL;        /* asked only when it is served */
        if (!m->tex[k] && gs_pvr_vdrain && gs_pvr_vdrain())     /* the movie before this one: freed, but not drawn to the end yet */
            m->tex[k] = DC_PVRMEM_FITS(sz) ? pvr_mem_malloc(sz) : NULL;
        if (!m->tex[k]) { dcmv_destroy(m); return -1; }
        sq_set32(m->tex[k], 0x10801080u, sz);           /* black: U 128, Y 16, V 128, Y 16 */
    }
    m->front = 0; m->back = 1;
    m->db = 0;
    m->state = DCMV_STOP;
    return 0;
}

void dcmv_destroy(dcmv *m) {
    int k;
    dcmv_stop(m);
    /* the last picture may still be drawn from them, or its quad wait in the TA pool or in a scene that streams */
    for (k = 0; k < 2; k++) if (m->tex[k]) { if (gs_pvr_vfree) gs_pvr_vfree(m->tex[k], tex_bytes(m)); else pvr_mem_free(m->tex[k]); m->tex[k] = NULL; }
}

/* ---------------- YUV converter output ---------------- */
static void pack_row(const dcmv *m, const m1v_frame *f, int row, uint8_t *dst) {
    int ys = m->mbw * 16, cs = m->mbw * 8, x, r, b;
    const uint8_t *Y = f->y + row * 16 * ys, *U = f->cb + row * 8 * cs, *V = f->cr + row * 8 * cs;
    for (x = 0; x < m->mbw; x++) {
        uint32_t *o = (uint32_t *)(dst + x * MB_BYTES);
        for (r = 0; r < 8; r++, o += 2) { const uint32_t *s = (const uint32_t *)(U + r * cs + x * 8); o[0] = s[0]; o[1] = s[1]; }
        for (r = 0; r < 8; r++, o += 2) { const uint32_t *s = (const uint32_t *)(V + r * cs + x * 8); o[0] = s[0]; o[1] = s[1]; }
        for (b = 0; b < 4; b++) {
            const uint8_t *yb = Y + (b >> 1) * 8 * ys + x * 16 + (b & 1) * 8;
            for (r = 0; r < 8; r++, o += 2) { const uint32_t *s = (const uint32_t *)(yb + r * ys); o[0] = s[0]; o[1] = s[1]; }
        }
    }
}
static void row_cb(void *ctx, const m1v_dec *d, const m1v_frame *f, int row) {
    dcmv *m = (dcmv *)ctx;
    uint64_t t0, t1;
    uint8_t *rb;
    (void)d;
    if (row == 0) {
        /* No render may start while the converter works: STARTRENDER resets it (hardware; Flycast 805d014b5), the
         * rest of the frame then lands from the texture base (picture jumps / flicker, PVR-GUARD "YUV frame cut") */
        if (!yuv_open && ta_yuv_begin) { ta_yuv_begin(); yuv_open = 1; }
        DC_CRUMB(CR_MOVIE, 0xF0000000u | m->st_.yuv_rows, (uint32_t)(uintptr_t)m->tex[m->back]);
        PVR_SET(PVR_YUV_CFG, (uint32_t)((m->mbh - 1) << 8) | (uint32_t)(m->texw / 16 - 1));   /* 4:2:0 input, one texture */
        PVR_SET(PVR_YUV_ADDR, (uint32_t)(uintptr_t)m->tex[m->back] & 0x00FFFFFFu);
    }
    t0 = now_us();
    rb = m->rowbuf[m->rowi];
    if (!m->use_sq && m->rowt[m->rowi]) { dc_dma_wait(DC_DMA_PVR, m->rowt[m->rowi]); m->rowt[m->rowi] = 0; }
    t1 = now_us();
    pack_row(m, f, row, rb);
    m->st_.pack_us += now_us() - t1;
    if (!m->use_sq) {
        dc_dma_ticket t = dc_dma_pvr(rb, 0, m->row_bytes, DC_DMA_YUV, 0, NULL, NULL);
        if (t) { m->rowt[m->rowi] = t; m->rowi ^= 1; }
        else { dc_dma_wait_all(); dc_sq_copy((void *)PVR_TA_YUV_CONV, rb, m->row_bytes); }
    } else {
        dc_sq_copy((void *)PVR_TA_YUV_CONV, rb, m->row_bytes);
    }
    m->st_.fifo_wait_us += t1 - t0;
    m->st_.yuv_rows++;
}
/* 1 when the converter has turned all `want` macroblocks of this frame into the texture. A STARTRENDER write resets
 * the converter (real hardware; Flycast since 2026-02 does the same): if a render starts while a frame is being
 * converted, the rest of the frame lands from the texture base again (the picture jumps up for one frame) and the
 * count restarts below `want`. A count that stops moving short of `want` once the DMA is done means that. */
static int yuv_converted(dcmv *m, uint32_t want) {
    uint32_t n, last = 0xFFFFFFFFu;
    uint64_t t = now_us();
    for (;;) {
        n = PVR_GET(PVR_YUV_STAT) & 0x1FFFu;
        if (n == want) return 1;
        if (n != last) { last = n; t = now_us(); }
        else if (now_us() - t > 100) return 0;   /* FIFO drained (no progress for 100 us), frame incomplete */
    }
}
static void yuv_finish(dcmv *m) {
    DC_CRUMB(CR_MOVIE, 0xE0000000u | (PVR_GET(PVR_YUV_STAT) & 0x1FFFu), m->st_.yuv_rows);
    int k, r, tries;
    uint32_t want = (uint32_t)(m->texw / 16) * (uint32_t)m->mbh;
    uint64_t t0 = now_us();
    for (k = 0; k < 2; k++) if (m->rowt[k]) { dc_dma_wait(DC_DMA_PVR, m->rowt[k]); m->rowt[k] = 0; }
    /* reset mid-frame by a render start: convert the whole frame again from the decoded picture (fr[cur ^ 1] after
     * m1v_decode; it stays intact as the next reference); row 0 re-arms the converter at the texture base */
    for (tries = 0; !yuv_converted(m, want) && tries < 4; tries++) {
        m->st_.yuv_resend++;
        for (r = 0; r < m->mbh; r++) row_cb(m, &m->dec, &m->dec.fr[m->dec.cur ^ 1], r);
        for (k = 0; k < 2; k++) if (m->rowt[k]) { dc_dma_wait(DC_DMA_PVR, m->rowt[k]); m->rowt[k] = 0; }
    }
    m->st_.fifo_wait_us += now_us() - t0;
    yuv_close(tries == 0);   /* tries > 0: the first pass came out short (a render start reset the converter) */
    m->front = m->back; m->back ^= 1;
    m->have_frame = 1; m->new_frame = 1;
}

/* ---------------- bitstream ---------------- */
static void feed_video(dcmv *m) {
    if (m->veof) return;
    if (m->vrd && DCMV_VBUF - m->vwr < DCMV_VBUF / 2) {
        memmove(m->vbuf, m->vbuf + m->vrd, m->vwr - m->vrd);
        m->vwr -= m->vrd; m->vrd = 0;
    }
    while (m->vwr < DCMV_VBUF) {
        int32_t n = m->vsrc.read(m->vsrc.ctx, m->vbuf + m->vwr, DCMV_VBUF - m->vwr);
        if (n < 0) { m->veof = 1; break; }
        if (!n) break;
        m->vwr += (uint32_t)n;
    }
}
/* length of [vrd, ...) holding exactly one picture; 0 = need more data (or end when vdone) */
static uint32_t next_picture(dcmv *m) {
    const uint8_t *b = m->vbuf + m->vrd;
    uint32_t n = m->vwr - m->vrd, q = 0;
    int pic = 0;
    for (;;) {
        long o = m1v_find_sc(b + q, n - q);
        if (o < 0) break;
        q += (uint32_t)o;
        if (b[q + 3] == 0) { if (pic) return q; pic = 1; }
        q += 4;
    }
    if (m->veof) {
        if (pic) return n;
        m->vdone = 1;
        return 0;
    }
    if (m->vrd == 0 && m->vwr == DCMV_VBUF) { m->vrd = m->vwr; m->dec.st.errors++; }   /* picture larger than the buffer */
    m->st_.vbuf_stalls++;
    return 0;
}

/* ---------------- audio clock ---------------- */
/* media clock in microseconds: the AICA stream position while it plays, the SH-4 timer otherwise */
static uint64_t clock_us(dcmv *m) {
    uint64_t now = m->paused ? m->t_pause_us : now_us();
    if (m->am && m->astarted) {
        int s = aica_mv_state(m->am);
        if (s == AICA_MV_PLAYING) { m->st_.clock_src = 1; return aica_mv_time_us(m->am); }
        if (s == AICA_MV_END) {                       /* audio finished (clock = total): continue on the timer */
            if (!m->t_aend) { m->t_aend = now; m->aend_us = aica_mv_time_us(m->am); }
            m->st_.clock_src = 3;
            return m->aend_us + (now - m->t_aend);
        }
    }
    m->st_.clock_src = 2;
    return now - m->t_start_us - m->paused_total_us;
}
uint32_t dcmv_audio_clock_us(dcmv *m) { return (uint32_t)clock_us(m); }
static void audio_stats(dcmv *m) {
    if (!m->am) return;
    m->st_.audio_underruns = aica_mv_stats(m->am)->underruns;
    m->st_.pause_skip = aica_mv_stats(m->am)->pause_skip;
}

/* ---------------- control ---------------- */
int dcmv_start(dcmv *m, const dcmv_src *vsrc, const dcmv_src *asrc) {
    void *decmem = m->dec.fr[0].y;
    dcmv_stop(m);
    m1v_init(&m->dec, m->w, m->h, decmem);
    m->dec.row_cb = row_cb; m->dec.row_ctx = m;
    m->vsrc = *vsrc; m->vrd = m->vwr = 0; m->veof = m->vdone = 0;
    m->has_audio = 0; m->astarted = 0; m->t_aend = m->aend_us = 0;
    if (asrc) {
        aica_mv_src a;
        m->asrc = *asrc;
        a.ctx = asrc->ctx; a.read = asrc->read;
        m->am = aica_mv_open(&a);                   /* reads nothing yet */
        if (m->am) { m->has_audio = 1; aica_mv_set_db(m->am, m->db); }
        else printf("MOVIE: audio open failed (out of memory): video only\n");
    }
    m->per_num = 1; m->per_den = 30;
    m->next_frame = 0; m->shown_frame = 0; m->paused = 0; m->paused_total_us = 0;
    m->have_frame = m->new_frame = 0;
    memset(&m->st_, 0, sizeof m->st_);
    m->st_.drift_min_us = 0x7FFFFFFF; m->st_.drift_max_us = -0x7FFFFFFF;
    m->state = DCMV_PREP;
    feed_video(m);
    if (m->am) aica_mv_poll(m->am);
    return 0;
}
void dcmv_stop(dcmv *m) {
    int k;
    if (m->am) { audio_stats(m); aica_mv_close(m->am); m->am = NULL; }   /* key off, frees its sound RAM */
    m->astarted = 0;
    for (k = 0; k < 2; k++) if (m->rowt[k]) { dc_dma_wait(DC_DMA_PVR, m->rowt[k]); m->rowt[k] = 0; }
    if (m->state != DCMV_ERROR) m->state = DCMV_STOP;
}
void dcmv_pause(dcmv *m, int on) {
    if (on && !m->paused) {
        m->t_pause_us = now_us(); m->paused = 1;
        if (m->am) aica_mv_pause(m->am, 1);          /* clock frozen at the paused position */
    } else if (!on && m->paused) {
        uint64_t t = now_us();
        m->paused_total_us += t - m->t_pause_us;
        m->paused = 0;
        if (m->am) aica_mv_pause(m->am, 0);
        if (m->t_aend) m->t_aend += t - m->t_pause_us;
    }
}
void dcmv_set_db(dcmv *m, int db10) {
    m->db = db10 > 0 ? 0 : db10 < -960 ? -960 : db10;
    if (m->am) aica_mv_set_db(m->am, m->db);
}
void dcmv_time(const dcmv *m, int32_t *count, int32_t *scale) {
    if (m->per_num == 1001) { *count = (int32_t)(m->shown_frame * 100u); *scale = 2997; }
    else { *count = (int32_t)(m->shown_frame * m->per_num); *scale = (int32_t)m->per_den; }
}

/* decode the next picture; emit = convert it for display. 1 frame, 0 need data, -1 end of video */
static int decode_one(dcmv *m, int emit, uint64_t clk) {
    uint32_t len = next_picture(m), skb = m->dec.st.skipped_b;
    uint64_t t0, dt;
    int r;
    if (!len) return m->vdone ? -1 : 0;
    t0 = now_us();
    r = m1v_decode(&m->dec, m->vbuf + m->vrd, len, emit);
    m->vrd += len;
    if (r == 1 && emit) yuv_finish(m);
    else if (yuv_open) {   /* rows sent but no complete picture (stream error): rows drained, the PVR released */
        for (int k = 0; k < 2; k++) if (m->rowt[k]) { dc_dma_wait(DC_DMA_PVR, m->rowt[k]); m->rowt[k] = 0; }
        yuv_close(1);
    }
    dt = now_us() - t0;
    if (r < 0) { m->state = DCMV_ERROR; return -1; }
    if (r == 0) {
        if (m->dec.st.skipped_b != skb) { m->next_frame++; m->st_.dropped++; }
        return 1;
    }
    if (m->dec.rate_code == 4) { m->per_num = 1001; m->per_den = 30000; }
    else if (m->dec.rate_code == 3) { m->per_num = 1; m->per_den = 25; }
    else { m->per_num = 1; m->per_den = 30; }
    m->st_.decoded++;
    m->st_.dec_us += dt;
    if (dt > m->st_.dec_max_us) m->st_.dec_max_us = (uint32_t)dt;
    if (m->dec.ptype == 1) { m->st_.dec_us_i += dt; m->st_.n_i++; } else { m->st_.dec_us_p += dt; m->st_.n_p++; }
    if (emit) {
        int32_t pts = (int32_t)((uint64_t)m->next_frame * m->per_num * 1000000u / m->per_den), dr = pts - (int32_t)clk;
        m->shown_frame = m->next_frame;
        m->st_.shown++; { extern volatile uint32_t dc_hw_beat __attribute__((weak)); if (&dc_hw_beat) dc_hw_beat++; }
        if (m->state == DCMV_PLAYING) {
            if (dr < m->st_.drift_min_us) m->st_.drift_min_us = dr;
            if (dr > m->st_.drift_max_us) m->st_.drift_max_us = dr;
            m->st_.drift_sum_us += dr; m->st_.drift_n++; m->st_.drift_last_us = dr;
        }
    } else {
        m->st_.dropped++;
    }
    m->next_frame++;
    return 1;
}

void dcmv_update(dcmv *m) {
    if (m->state != DCMV_PREP && m->state != DCMV_PLAYING) return;
    feed_video(m);
    if (m->am) { aica_mv_poll(m->am); audio_stats(m); }   /* refills the sound-RAM ring; also while paused */
    if (m->paused) return;
    if (m->state == DCMV_PREP) {
        int vready = next_picture(m) > 0 || m->vdone, as = m->am ? aica_mv_state(m->am) : 0;
        int aready = !m->has_audio || aica_mv_ready(m->am) || as == AICA_MV_ERROR;
        if (!vready || !aready) return;
        if (m->has_audio && as == AICA_MV_ERROR) m->has_audio = 0;   /* "AICA MISS movie" logged: video on the timer */
        if (decode_one(m, 1, 0) < 0) { m->state = m->vdone ? DCMV_PLAYEND : DCMV_ERROR; return; }
        if (m->has_audio) { aica_mv_start(m->am); m->astarted = 1; }  /* key on now: clock 0 = frame 0 */
        m->t_start_us = now_us();
        m->state = DCMV_PLAYING;
        return;
    }
    {
        uint64_t clk = clock_us(m), lead = (uint64_t)m->per_num * 500000u / m->per_den;
        uint32_t due = (uint32_t)(((clk + lead) * m->per_den) / ((uint64_t)m->per_num * 1000000u)), n = 0;
        if (due > m->next_frame + 1 && due - m->next_frame > m->st_.late_max_frames) m->st_.late_max_frames = due - m->next_frame;
        while (m->next_frame <= due && n < 8) {
            int r = decode_one(m, m->next_frame == due || n == 7, clk);
            if (r <= 0) break;
            n++;
        }
        if (m->vdone && (!m->has_audio || !m->astarted || aica_mv_state(m->am) != AICA_MV_PLAYING)) {
            dcmv_stop(m);
            m->state = DCMV_PLAYEND;
        }
    }
}

/* Decode a whole in-memory stream as fast as possible (no A/V timing), with or without YUV conversion.
 * Measurement helper for tests/movie (decode ms/frame independent of the playback clock). */
void dcmv_bench(dcmv *m, const uint8_t *p, size_t n, int emit, dcmv_bench_t *r) {
    size_t pos = 0;
    memset(r, 0, sizeof *r);
    m1v_init(&m->dec, m->w, m->h, m->dec.fr[0].y);
    m->dec.row_cb = row_cb; m->dec.row_ctx = m;
    while (pos < n) {
        size_t q = pos, nx = n;
        int pic = 0, k;
        uint64_t t0, dt;
        for (;;) {
            long o = m1v_find_sc(p + q, n - q);
            if (o < 0) break;
            q += (size_t)o;
            if (p[q + 3] == 0) { if (pic) { nx = q; break; } pic = 1; }
            q += 4;
        }
        t0 = now_us();
        k = m1v_decode(&m->dec, p + pos, nx - pos, emit);
        if (k == 1 && emit) yuv_finish(m);
        else yuv_close(1);
        dt = now_us() - t0;
        if (k == 1) {
            r->frames++; r->us += dt;
            if (dt > r->max_us) r->max_us = (uint32_t)dt;
            if (m->dec.ptype == 1) { r->n_i++; r->us_i += dt; } else { r->n_p++; r->us_p += dt; }
        }
        pos = nx;
    }
}
