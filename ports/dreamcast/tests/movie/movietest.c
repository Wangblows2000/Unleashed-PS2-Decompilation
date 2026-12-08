/* Standalone movie player test (src/movie): plays one converted movie (M1V + AST embedded in the ELF) on the
 * PowerVR2 YUV converter path with AICA ADPCM audio (src/aica/aica_movie.c, the A/V master clock), pauses 1 s at
 * 12 s, then benchmarks pure decode. Serial output "MOVIETEST: ..." lines.
 * Build: tools/memguard.sh 1200 make -C tests/movie MOVIE=MOVIE1/M3_04 ; run: see tests/movie/Makefile. */
#include <kos.h>
#include <malloc.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "dc_movie.h"
#include "../../src/dma/dc_dma.h"

extern const uint8_t mv_m1v[], mv_m1v_end[], mv_ast[], mv_ast_end[];

typedef struct { const uint8_t *p; uint32_t n, off, chunk; } memsrc;
/* hands out at most `chunk` bytes per call, like sector reads */
static int32_t mread(void *c, void *dst, uint32_t max) {
    memsrc *s = (memsrc *)c;
    uint32_t k = s->n - s->off;
    if (!k) return -1;
    if (k > max) k = max;
    if (k > s->chunk) k = s->chunk;
    memcpy(dst, s->p + s->off, k);
    s->off += k;
    return (int32_t)k;
}

static void draw(dcmv *m) {
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t v;
    float x0 = 0, y0 = 64, x1 = 640, y1 = 64 + 352, u1 = (float)m->w / m->texw, v1 = (float)m->h / m->texh;
    pvr_poly_cxt_txr(&cxt, PVR_LIST_OP_POLY, PVR_TXRFMT_YUV422 | PVR_TXRFMT_NONTWIDDLED, m->texw, m->texh, dcmv_front(m), PVR_FILTER_BILINEAR);
    pvr_poly_compile(&hdr, &cxt);
    pvr_prim(&hdr, sizeof hdr);
    v.argb = 0xFFFFFFFF; v.oargb = 0; v.z = 1;
    v.flags = PVR_CMD_VERTEX; v.x = x0; v.y = y1; v.u = 0; v.v = v1; pvr_prim(&v, sizeof v);
    v.y = y0; v.v = 0; pvr_prim(&v, sizeof v);
    v.x = x1; v.y = y1; v.u = u1; v.v = v1; pvr_prim(&v, sizeof v);
    v.flags = PVR_CMD_VERTEX_EOL; v.y = y0; v.v = 0; pvr_prim(&v, sizeof v);
}

static void ms(const char *tag, uint64_t us, uint32_t n) {
    uint32_t a = n ? (uint32_t)(us / n) : 0;
    printf(" %s %u.%03u", tag, (unsigned)(a / 1000), (unsigned)(a % 1000));
}

int main(void) {
    pvr_init_params_t pp = { { PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_0, PVR_BINSIZE_0, PVR_BINSIZE_0 }, 256 * 1024, 0, 0, 0, 0, 0 };
    int w, h, rc, frame = 0, flags = 0;
    size_t ws;
    void *work;
    static dcmv m;
    memsrc vs, as;
    dcmv_src v, a;
    uint64_t t_play0, t_play1, upd_us = 0, upd_max = 0;
    uint32_t vbl0 = 0, a_clk_ms = 0, a_total_ms = 0, pause_skip = 0, paused_vbl = 0;
#ifdef MOVIETEST_SQ
    flags = DCMV_F_SQ;
#endif
    pvr_init(&pp);
    pvr_set_bg_color(0.0f, 0.0f, 0.2f);
    dc_dma_init();
    if (m1v_probe(mv_m1v, (size_t)(mv_m1v_end - mv_m1v), &w, &h, &rc)) { printf("MOVIETEST: FAIL probe\nMOVIETEST: exit\n"); return 1; }
    ws = dcmv_work_size(w, h);
    work = memalign(32, ws);
    if (!work || dcmv_create(&m, w, h, work, ws, flags)) { printf("MOVIETEST: FAIL create\nMOVIETEST: exit\n"); return 1; }
    vs.p = mv_m1v; vs.n = (uint32_t)(mv_m1v_end - mv_m1v); vs.off = 0; vs.chunk = 32768;
    as.p = mv_ast; as.n = (uint32_t)(mv_ast_end - mv_ast); as.off = 0; as.chunk = 32768;
    v.ctx = &vs; v.read = mread; a.ctx = &as; a.read = mread;
    printf("MOVIETEST: start %dx%d rate_code %d tex %dx%d work %u B vram %u B fifo %s m1v %u ast %u\n", w, h, rc, m.texw, m.texh,
           (unsigned)ws, (unsigned)(2 * m.texw * (m.mbh * 16 + 16) * 2), flags ? "sq" : "dma", (unsigned)vs.n, (unsigned)as.n);
    dcmv_start(&m, &v, &a);
    t_play0 = timer_us_gettime64();
    for (;;) {
        uint64_t t0, dt;
        pvr_wait_ready();
        if (!vbl0) vbl0 = 1;
        if (frame == 720) dcmv_pause(&m, 1);      /* 1 s pause at 12 s (game: MovieManager pauses on state >= 5) */
        if (frame == 780) dcmv_pause(&m, 0);
        if (m.paused) paused_vbl++;
        t0 = timer_us_gettime64();
        dcmv_update(&m);
        if (m.am && aica_mv_rate(m.am)) {
            a_clk_ms = (uint32_t)(aica_mv_time_us(m.am) / 1000);
            a_total_ms = (uint32_t)((uint64_t)aica_mv_total(m.am) * 1000 / aica_mv_rate(m.am));
            pause_skip = aica_mv_stats(m.am)->pause_skip;
        }
        dt = timer_us_gettime64() - t0;
        upd_us += dt; if (dt > upd_max) upd_max = dt;
        pvr_scene_begin();
        pvr_list_begin(PVR_LIST_OP_POLY);
        if (m.have_frame) draw(&m);
        pvr_list_finish();
        pvr_scene_finish();
        frame++;
        if (frame % 60 == 0) {
            const dcmv_stats *s = dcmv_stats_get(&m);
            printf("MOVIETEST: t %u ms vframe %u decoded %u shown %u dropped %u clock %u ms src %u drift_last %d us\n",
                   (unsigned)((timer_us_gettime64() - t_play0) / 1000), (unsigned)m.shown_frame, (unsigned)s->decoded,
                   (unsigned)s->shown, (unsigned)s->dropped, (unsigned)(dcmv_audio_clock_us(&m) / 1000), (unsigned)s->clock_src, (int)s->drift_last_us);
        }
        if (m.state == DCMV_PLAYEND || m.state == DCMV_ERROR || m.state == DCMV_STOP) break;
    }
    t_play1 = timer_us_gettime64();
    {
        const dcmv_stats *s = dcmv_stats_get(&m);
        uint32_t expect = (uint32_t)(((t_play1 - t_play0) * m.per_den) / (m.per_num * 1000000ull));
        printf("MOVIETEST: playback state %d wall %u ms (vblanks %d) frames decoded %u shown %u dropped %u (I %u P %u) late_max %u underruns %u vstalls %u dec_err %u\n",
               m.state, (unsigned)((t_play1 - t_play0) / 1000), frame, (unsigned)s->decoded, (unsigned)s->shown, (unsigned)s->dropped,
               (unsigned)s->n_i, (unsigned)s->n_p, (unsigned)s->late_max_frames, (unsigned)s->audio_underruns, (unsigned)s->vbuf_stalls,
               (unsigned)m.dec.st.errors);
        printf("MOVIETEST: decode ms/frame");
        ms("avg", s->dec_us, s->decoded); ms("I", s->dec_us_i, s->n_i); ms("P", s->dec_us_p, s->n_p);
        printf(" max %u.%03u pack_total %u ms fifo_wait_total %u ms update_avg", (unsigned)(s->dec_max_us / 1000), (unsigned)(s->dec_max_us % 1000),
               (unsigned)(s->pack_us / 1000), (unsigned)(s->fifo_wait_us / 1000));
        ms("", upd_us, (uint32_t)frame);
        printf(" update_max %u us\n", (unsigned)upd_max);
        printf("MOVIETEST: sync drift(pts-clock at decode) min %d max %d mean %d last %d us n %u; audio media clock end %u ms, last pts %u ms, audio total %u ms, video-wall expected %u frames\n",
               (int)s->drift_min_us, (int)s->drift_max_us, s->drift_n ? (int)(s->drift_sum_us / s->drift_n) : 0, (int)s->drift_last_us,
               (unsigned)s->drift_n, (unsigned)a_clk_ms,
               (unsigned)((uint64_t)m.shown_frame * m.per_num * 1000 / m.per_den), (unsigned)a_total_ms, (unsigned)expect);
        printf("MOVIETEST: pause paused_vbl %u pause_skip %u samples (%u us)\n", (unsigned)paused_vbl, (unsigned)pause_skip,
               (unsigned)((uint64_t)pause_skip * 1000000u / 22050u));
    }
    {   /* pure decode benchmark: no clock, every frame */
        dcmv_bench_t b0, b1;
        dcmv_bench(&m, mv_m1v, (size_t)(mv_m1v_end - mv_m1v), 0, &b0);
        dcmv_bench(&m, mv_m1v, (size_t)(mv_m1v_end - mv_m1v), 1, &b1);
        printf("MOVIETEST: bench decode-only frames %u", (unsigned)b0.frames);
        ms("avg", b0.us, b0.frames); ms("I", b0.us_i, b0.n_i); ms("P", b0.us_p, b0.n_p);
        printf(" max %u us | decode+yuv frames %u", (unsigned)b0.max_us, (unsigned)b1.frames);
        ms("avg", b1.us, b1.frames); ms("I", b1.us_i, b1.n_i); ms("P", b1.us_p, b1.n_p);
        printf(" max %u us (ms)\n", (unsigned)b1.max_us);
        printf("MOVIETEST: m1v stats slices %u mbs %u skipped %u blocks %u dc_only %u errors %u\n", (unsigned)m.dec.st.slices,
               (unsigned)m.dec.st.mbs, (unsigned)m.dec.st.skipped_mbs, (unsigned)m.dec.st.blocks, (unsigned)m.dec.st.dc_only, (unsigned)m.dec.st.errors);
    }
#ifdef M1V_BENCH
    {
        void m1v_microbench(m1v_dec *d, uint64_t (*clk_ns)(void), uint32_t out[6]);
        uint32_t o[6];
        m1v_microbench(&m.dec, timer_ns_gettime64, o);
        printf("MOVIETEST: micro ns: idct+put %u dc_put %u mc16_full %u mc16_h %u mc16_hv %u idct_only %u\n",
               (unsigned)o[0], (unsigned)o[1], (unsigned)o[2], (unsigned)o[3], (unsigned)o[4], (unsigned)o[5]);
    }
#endif
    printf("MOVIETEST: exit\n");
    return 0;
}
