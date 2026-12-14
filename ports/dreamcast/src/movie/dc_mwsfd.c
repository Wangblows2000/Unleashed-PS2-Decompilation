/* CRI Sofdec (MWSFD) entry points used by the game's movie wrapper (0x00240650..0x00240E10, class used by
 * MovieManager), re-implemented on the Dreamcast movie player (dc_movie.c). Mapped by src/game/sdk_map.txt
 * (src/movie/integration.patch); the CRI library itself is not linked. Contract kept (docs/MOVIE.md):
 *   handle      = int32 returned by mwPlyCreateSofdec, stored by the wrapper at +0x00, lives in the work buffer
 *                 the wrapper allocated with the size from mwPlyCalcWorkCprmSfd (wrapper +0x04, freed after Destroy)
 *   mwPlyGetStat  0 stop, 1 prep, 2 playing, 3 play end, 4 error (wrapper +0x70 flags 1/2/8/0x80000000)
 *   mwPlyGetCurFrm frame object (0xA0 bytes, zeroed by the caller): word 0 = frame buffer, non-zero only when a new
 *                 frame is ready; released with mwPlyRelCurFrm
 *   mwPlyGetTime  count/scale seconds of the shown frame (wrapper: count*1000/scale ms, *100/scale, /scale s)
 * File names: the wrapper passes "<path>/<name>.sfd" (MovieManager "%s/%s", path "PS2_MOV"); the build-time
 * conversion stores <name>.M1V (assets/tools/convert_movies.py) + <name>.AST (src/aica/tools/aica_convert.py
 * --only mov) in the same directory. Audio plays on the AICA (src/aica/aica_movie.c), the A/V master clock. */
#include <string.h>
#include <stdio.h>
#include <kos.h>
#include "dc_movie.h"
#include "../platform/cri_adxf_dc.h"
#include "../platform/dc_gs_pvr.h"
#include "../platform/third_party/file_dctex.h"

#define MWSFD_W 320            /* convert_movies.py output size */
#define MWSFD_H 176
/* Picture the game's texture coordinates refer to: the SFD frame, 512x360 for all 58 movies (sfd_inventory.csv),
 * decoded by CRI into a GS texture of TW/TH 512x512. MovieManager (Init 0x0023B9F0) draws it with ST
 * (1/W2, 1/H2) .. ((w-1)/W2, (h-1)/H2) (W2/H2 = power of two >= w/h) on the quad func_0023C1C0 requests; on DC the
 * same picture is MWSFD_W x MWSFD_H of the texw x texh YUV texture, so the binding maps the UVs (frame push). */
#define MWSFD_SRC_W 512
#define MWSFD_SRC_H 360
#ifdef DC_EXPDISC   /* experimental_disc: 32 sectors per movie read (half the drive commands) */
#define STAGE_V (32 * 2048)
#define STAGE_A (32 * 2048)
#else
#define STAGE_V (16 * 2048)
#define STAGE_A (16 * 2048)
#endif    /* >= 32 KiB per audio read: fewer GD-ROM seeks between the two files */
#define MWSFD_MAGIC 0x4D575344u

typedef struct {
    ADXF f;
    uint8_t *buf;
    uint32_t nsct, sct, have, off;
    int32_t left;              /* file bytes not yet staged */
    int pending, eof;
} adxf_src;

typedef struct {
    uint32_t magic;
    int ftype, audio_ch, out_vol;      /* out_vol: CRI 0.1 dB (0 = full) */
    dcmv m;
    adxf_src vs, as;
    dc_tex tex[2];
    fDtHeader hdr[2] __attribute__((aligned(32)));
    int32_t frm_desc[8];
    uint32_t bound_tbp;
    int cprm_w, cprm_h;                /* wrapper's create size (h rounded up to 16) */
    int ast_miss, reported, uv_logged; /* .AST not found (logged once the video shows whether that is intended) */
    uint32_t sync_next_ms;             /* next "MOVIE SYNC" line (every 10 s of movie time) */
    char path[128];                    /* <dir>/<name> of the current movie */
} mwsfd_t;

static size_t work_need(void) { return sizeof(mwsfd_t) + 64 + dcmv_work_size(MWSFD_W, MWSFD_H) + STAGE_V + STAGE_A + 64; }

/* ---------------- ADXF byte source (asynchronous CRI reads, polled from dcmv_update) ---------------- */
static int32_t adxf_read(void *c, void *dst, uint32_t max) {
    adxf_src *s = (adxf_src *)c;
    for (;;) {
        if (s->off < s->have) {
            uint32_t n = s->have - s->off;
            if (n > max) n = max;
            memcpy(dst, s->buf + s->off, n);
            s->off += n;
            return (int32_t)n;
        }
        if (s->eof || !s->f || s->left <= 0) return -1;
        if (!s->pending) {
            ADXF_Seek(s->f, (int32_t)s->sct, ADXF_SEEK_SET);
            if (ADXF_ReadNw(s->f, (int32_t)s->nsct, s->buf) < 0) { s->eof = 1; return -1; }
            s->pending = 1;
        }
        {
            int32_t st = ADXF_GetStat(s->f), n;
            if (st == ADXF_STAT_READING) return 0;
            s->pending = 0;
            n = st == ADXF_STAT_ERROR ? 0 : ADXF_GetNumReadSct(s->f);
            if (n <= 0) { s->eof = 1; return -1; }
            s->sct += (uint32_t)n;
            s->have = (uint32_t)n * 2048u;
            if ((int32_t)s->have > s->left) s->have = (uint32_t)s->left;
            s->left -= (int32_t)s->have;
            s->off = 0;
        }
    }
}
static int adxf_open(adxf_src *s, const char *path, uint8_t *stage, uint32_t nsct) {
    memset(s, 0, sizeof *s);
    s->buf = stage; s->nsct = nsct;
    if (!(s->f = ADXF_Open(path, 0))) return -1;
    s->left = ADXF_GetFsizeByte(s->f);
    return 0;
}
static void adxf_close(adxf_src *s) {
    if (s->f) { if (s->pending) ADXF_Stop(s->f); ADXF_Close(s->f); }
    s->f = 0; s->pending = 0;
}

/* ---------------- texture binding for the game's GS movie texture ---------------- */
static int log2i(int v) { int k = 0; while ((8 << k) < v) k++; return k; }
static void tex_setup(mwsfd_t *h) {
    int k;
    for (k = 0; k < 2; k++) {
        fDtHeader *d = &h->hdr[k];
        memset(d, 0, sizeof *d);
        memcpy(d->fourcc, "DcTx", 4);
        d->width_pixels = (uint16_t)h->m.texw; d->height_pixels = (uint16_t)h->m.texh;
        d->pvr_type = (3u << 27) | (1u << 26) | (1u << 11) | ((uint32_t)log2i(h->m.texw) << 3) | (uint32_t)log2i(h->m.texh);
        h->tex[k].vram = h->m.tex[k];
        h->tex[k].pvr_type = d->pvr_type;
        h->tex[k].w = (uint16_t)h->m.texw; h->tex[k].h = (uint16_t)h->m.texh;
        h->tex[k].size = (uint32_t)h->m.texw * (h->m.mbh * 16 + 16) * 2;
        h->tex[k].hdr_copy = d;
    }
}
/* Replacement of the wrapper's frame push func_00240E10(obj, frame_buffer): the original flips its buffer index
 * (+0x80), copies the IPU CSC output into the RGBA buffer and selects that buffer's GS upload packet in the texture
 * object (+0x10, field +0x58). On DC the frame already is a PVR texture: bind it to the texture object's TEX0.TBP0
 * and keep the (empty) RGBA upload disabled. */
void dc_mwsfd_frame_push(uint8_t *obj, int32_t frame) {
    mwsfd_t *h = (mwsfd_t *)(uintptr_t)*(int32_t *)obj;
    uint32_t tbp, t0lo, t0hi, tw, th;
    float us, vs;
    (void)frame;
    *(int32_t *)(obj + 0x80) ^= 1;
    *(int32_t *)(obj + 0x10 + 0x58) = 0;
    if (!h || h->magic != MWSFD_MAGIC) return;
    t0lo = *(uint32_t *)(obj + 0x10 + 0x38); t0hi = *(uint32_t *)(obj + 0x10 + 0x3C);   /* texture object TEX0 */
    tbp = t0lo & 0x3FFFu;
    tw = (t0lo >> 26) & 15u; th = ((t0lo >> 30) | (t0hi << 2)) & 15u;
    /* game UV (normalized to 2^TW x 2^TH) of the SRC picture -> the MWSFD_W x MWSFD_H picture of the DC texture */
    us = (float)(1u << tw) * MWSFD_W / ((float)MWSFD_SRC_W * h->m.texw);
    vs = (float)(1u << th) * MWSFD_H / ((float)MWSFD_SRC_H * h->m.texh);
    dc_gs_pvr_bind_dt_uv(tbp, (uint32_t)(h->m.texw * h->m.texh * 4 / 256), &h->tex[h->m.front], us, vs);
    h->bound_tbp = tbp;
    if (!h->uv_logged) {
        h->uv_logged = 1;
        printf("MOVIE: texture TEX0 tbp %x %ux%u, create %dx%d, picture %dx%d -> %dx%d of %dx%d, uv scale %d/%d %d/%d (x1e4)\n",
               (unsigned)tbp, 1u << tw, 1u << th, h->cprm_w, h->cprm_h, MWSFD_SRC_W, MWSFD_SRC_H, MWSFD_W, MWSFD_H,
               h->m.texw, h->m.texh, (int)(us * 10000.0f + 0.5f), 10000, (int)(vs * 10000.0f + 0.5f), 10000);
    }
}

/* development log: pending .AST miss (not for dummies: user data marker, m1v_dec video_only) and playback summary */
static void miss_check(mwsfd_t *h, int final) {
    if (!h->ast_miss) return;
    if (!final && h->m.state == DCMV_PREP) return;        /* first picture (with the sequence header) not decoded yet */
    if (!h->m.dec.video_only) printf("MOVIE MISS %s.AST\n", h->path);
    h->ast_miss = 0;
}
/* every 10 s of movie time: shown frame time vs the master clock now, and the running A/V offset statistics */
static void sync_line(mwsfd_t *h) {
    const dcmv_stats *st = dcmv_stats_get(&h->m);
    int32_t c, sc, ms;
    if (h->m.state != DCMV_PLAYING || !st->drift_n) return;
    dcmv_time(&h->m, &c, &sc);
    ms = sc ? (int32_t)((int64_t)c * 1000 / sc) : 0;
    if ((uint32_t)ms < h->sync_next_ms) return;
    h->sync_next_ms = (uint32_t)ms / 10000u * 10000u + 10000u;
    printf("MOVIE SYNC %s: frame %d ms, clock %u ms (src %u), offset last %d min %d max %d mean %d us over %u frames, "
           "dropped %u, underruns %u\n", h->path, (int)ms, (unsigned)(dcmv_audio_clock_us(&h->m) / 1000u),
           (unsigned)st->clock_src, (int)st->drift_last_us, (int)st->drift_min_us, (int)st->drift_max_us,
           (int)(st->drift_sum_us / st->drift_n), (unsigned)st->drift_n, (unsigned)st->dropped, (unsigned)st->audio_underruns);
}
static void report(mwsfd_t *h, const char *how) {
    const dcmv_stats *st = dcmv_stats_get(&h->m);
    int32_t c, sc;
    if (h->reported || !st->decoded) return;
    h->reported = 1;
    dcmv_time(&h->m, &c, &sc);
    printf("MOVIE END %s (%s): video %d ms, frames decoded %u shown %u dropped %u, A/V offset (frame time - audio clock "
           "at decode) min %d max %d mean %d last %d us over %u frames, clock %u, underruns %u, late max %u, yuv resend %u, %s\n",
           h->path, how, sc ? (int)((int64_t)c * 1000 / sc) : 0, (unsigned)st->decoded, (unsigned)st->shown,
           (unsigned)st->dropped, st->drift_n ? (int)st->drift_min_us : 0, st->drift_n ? (int)st->drift_max_us : 0,
           st->drift_n ? (int)(st->drift_sum_us / st->drift_n) : 0, (int)st->drift_last_us, (unsigned)st->drift_n,
           (unsigned)st->clock_src, (unsigned)st->audio_underruns, (unsigned)st->late_max_frames, (unsigned)st->yuv_resend,
           h->m.has_audio ? "audio" : h->m.dec.video_only ? "video only (dummy)" : "video only");
}

/* ---------------- MWSFD API ---------------- */
void dc_mwPlySetCbFunc(void *fn, int32_t arg) { (void)fn; (void)arg; }   /* 0x006A59A8: CRI callback registration */
void dc_mwPlyInitSfdFx(void *initprm) { (void)initprm; }                /* {float vhz, disp_cycle, latency, ...} */
void dc_mwPlyFinishSfdFx(void) {}
int32_t dc_mwPlyCalcWorkCprmSfd(const int32_t *cprm) { (void)cprm; return (int32_t)work_need(); }

/* cprm: [0] ftype (1 SFD video+audio, 2 MPV video only), [1] max bps, [2] max w, [3] max h, [4] frame pool,
 * [5] max streams, [6] work, [7] work size, [8] compo mode */
int32_t dc_mwPlyCreateSofdec(const int32_t *cprm) {
    uint8_t *w = (uint8_t *)(uintptr_t)cprm[6];
    mwsfd_t *h = (mwsfd_t *)(((uintptr_t)w + 31) & ~(uintptr_t)31);
    uint8_t *p = (uint8_t *)h + ((sizeof *h + 31) & ~(size_t)31);
    size_t dw = dcmv_work_size(MWSFD_W, MWSFD_H);
    if (!w || (size_t)cprm[7] < work_need()) { printf("MOVIE: create: work %d < %u\n", (int)cprm[7], (unsigned)work_need()); return 0; }
    memset(h, 0, sizeof *h);
    if (dcmv_create(&h->m, MWSFD_W, MWSFD_H, p, dw, 0)) { printf("MOVIE: create failed (VRAM)\n"); return 0; }
    p += dw;
    h->vs.buf = p; p += STAGE_V;
    h->as.buf = p;
    h->ftype = cprm[0];
    h->cprm_w = cprm[2]; h->cprm_h = cprm[3];
    h->magic = MWSFD_MAGIC;
    tex_setup(h);
    return (int32_t)(uintptr_t)h;
}
static mwsfd_t *H(int32_t hn) { mwsfd_t *h = (mwsfd_t *)(uintptr_t)hn; return h && h->magic == MWSFD_MAGIC ? h : NULL; }

void dc_mwPlyDestroy(int32_t hn) {
    mwsfd_t *h = H(hn);
    if (!h) return;
    miss_check(h, 1);
    if (h->m.state == DCMV_PLAYING) report(h, "destroyed");
    if (h->bound_tbp) dc_gs_pvr_unbind(h->bound_tbp);
    dcmv_destroy(&h->m);
    adxf_close(&h->vs); adxf_close(&h->as);
    h->magic = 0;
}

void dc_mwPlyStartFname(int32_t hn, const char *fname) {
    mwsfd_t *h = H(hn);
    char path[128];
    size_t n;
    const char *dot;
    dcmv_src v, a;
    uint8_t *sv, *sa;
    if (!h || !fname) return;
    miss_check(h, 1);
    if (h->m.state == DCMV_PLAYING) report(h, "restarted");
    dcmv_stop(&h->m);
    adxf_close(&h->vs); adxf_close(&h->as);
    dot = strrchr(fname, '.');
    n = dot ? (size_t)(dot - fname) : strlen(fname);
    if (n > sizeof path - 5) n = sizeof path - 5;
    memcpy(path, fname, n);
    memcpy(h->path, fname, n); h->path[n] = 0;
    h->reported = 0; h->ast_miss = 0; h->sync_next_ms = 10000;
    sv = h->vs.buf; sa = h->as.buf;
    dcmv_set_db(&h->m, h->out_vol);
    strcpy(path + n, ".M1V");
    if (adxf_open(&h->vs, path, sv, STAGE_V / 2048)) { printf("MOVIE MISS %s\n", path); h->vs.buf = sv; h->m.state = DCMV_ERROR; return; }
    v.ctx = &h->vs; v.read = adxf_read;
    strcpy(path + n, ".AST");
    if (h->ftype != 2 && !adxf_open(&h->as, path, sa, STAGE_A / 2048)) {
        a.ctx = &h->as; a.read = adxf_read;
        dcmv_start(&h->m, &v, &a);
    } else {
        h->ast_miss = h->ftype != 2;   /* logged by miss_check unless the M1V carries the video-only marker */
        h->as.buf = sa;
        dcmv_start(&h->m, &v, NULL);
    }
}
void dc_mwPlyStop(int32_t hn) {
    mwsfd_t *h = H(hn);
    if (!h) return;
    miss_check(h, 1);
    if (h->m.state == DCMV_PLAYING) report(h, "stopped");
    dcmv_stop(&h->m);
    adxf_close(&h->vs); adxf_close(&h->as);
}
void dc_mwPlyPause(int32_t hn, int32_t sw) { mwsfd_t *h = H(hn); if (h) dcmv_pause(&h->m, sw != 0); }
int32_t dc_mwPlyIsPause(int32_t hn) { mwsfd_t *h = H(hn); return h ? h->m.paused : 0; }
int32_t dc_mwPlyGetStat(int32_t hn) {
    mwsfd_t *h = H(hn);
    if (!h) return DCMV_ERROR;
    dcmv_update(&h->m);
    miss_check(h, 0);
    sync_line(h);
    if (h->m.state == DCMV_PLAYEND) report(h, "end");
    return h->m.state;
}
void dc_mwPlyGetCurFrm(int32_t hn, int32_t *frm) {
    mwsfd_t *h = H(hn);
    if (!h || !frm || !h->m.new_frame) return;
    h->frm_desc[0] = (int32_t)(uintptr_t)h->m.tex[h->m.front];
    h->frm_desc[1] = (int32_t)h->m.shown_frame;
    frm[0] = (int32_t)(uintptr_t)h->frm_desc;   /* frame buffer: non-zero = new frame */
    frm[1] = (int32_t)h->m.shown_frame;         /* frame id */
    frm[2] = h->m.w; frm[3] = h->m.h;
}
void dc_mwPlyRelCurFrm(int32_t hn) { mwsfd_t *h = H(hn); if (h) h->m.new_frame = 0; }
void dc_mwPlyGetTime(int32_t hn, int32_t *count, int32_t *scale) {
    mwsfd_t *h = H(hn);
    if (!h || h->m.state != DCMV_PLAYING) { *count = 0; *scale = 1; if (h && h->m.state == DCMV_PLAYEND) dcmv_time(&h->m, count, scale); return; }
    dcmv_time(&h->m, count, scale);
}
void dc_mwPlySetAudioCh(int32_t hn, int32_t ch) { mwsfd_t *h = H(hn); if (h) h->audio_ch = ch; }   /* converted movies carry one track */
int32_t dc_mwPlyGetAudioCh(int32_t hn) { mwsfd_t *h = H(hn); return h ? h->audio_ch : 0; }
/* CRI output volume: 0 = full, negative = attenuation in 0.1 dB (-960 = mute) */
void dc_mwPlySetOutVol(int32_t hn, int32_t vol) {
    mwsfd_t *h = H(hn);
    if (!h) return;
    h->out_vol = vol > 0 ? 0 : vol < -960 ? -960 : vol;
    dcmv_set_db(&h->m, h->out_vol);
}
