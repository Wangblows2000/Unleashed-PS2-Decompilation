/* Contract test of src/movie/dc_mwsfd.c: drives the Sofdec entry points exactly like the game's movie wrapper
 * (create 0x00240650, update 0x00240A30, status 0x00240AE0, time 0x00240C70, destroy 0x00240990) with the CRI file
 * layer mocked over the embedded movie (asynchronous: every read reports READING once before READEND), and draws
 * the texture the shim binds to the wrapper's GS texture through fDtSetTAParameters, as the PVR backend does. */
#include <kos.h>
#include <malloc.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "dc_movie.h"
#include "../../src/dma/dc_dma.h"
#include "../../src/platform/cri_adxf_dc.h"
#include "../../src/platform/dc_gs_pvr.h"
#include "../../src/platform/third_party/file_dctex.h"

extern const uint8_t mv_m1v[], mv_m1v_end[], mv_ast[], mv_ast_end[];

/* shim entry points (normally reached through src/game/sdk_map.txt aliases) */
void dc_mwPlySetCbFunc(void *fn, int32_t arg);
void dc_mwPlyInitSfdFx(void *initprm);
void dc_mwPlyFinishSfdFx(void);
int32_t dc_mwPlyCalcWorkCprmSfd(const int32_t *cprm);
int32_t dc_mwPlyCreateSofdec(const int32_t *cprm);
void dc_mwPlyDestroy(int32_t h);
void dc_mwPlyStartFname(int32_t h, const char *fname);
void dc_mwPlyStop(int32_t h);
void dc_mwPlyPause(int32_t h, int32_t sw);
int32_t dc_mwPlyIsPause(int32_t h);
int32_t dc_mwPlyGetStat(int32_t h);
void dc_mwPlyGetCurFrm(int32_t h, int32_t *frm);
void dc_mwPlyRelCurFrm(int32_t h);
void dc_mwPlyGetTime(int32_t h, int32_t *count, int32_t *scale);
void dc_mwPlySetOutVol(int32_t h, int32_t vol);
void dc_mwsfd_frame_push(uint8_t *obj, int32_t frame);

/* ---- CRI ADXF mock over the embedded files ---- */
struct ADXF_OBJ { const uint8_t *p; uint32_t n, sct, last; int state, polls; };
static struct ADXF_OBJ files[4];
static int opens, reads;
static int ends_with(const char *s, const char *e) { size_t a = strlen(s), b = strlen(e); return a >= b && !strcasecmp(s + a - b, e); }
ADXF ADXF_Open(const char *f, void *a) {
    int i;
    (void)a;
    if (!strstr(f, "PS2_MOV/MOVIE1/M3_04.")) return 0;
    for (i = 0; i < 4 && files[i].p; i++) {}
    if (i == 4) return 0;
    if (ends_with(f, ".M1V")) { files[i].p = mv_m1v; files[i].n = (uint32_t)(mv_m1v_end - mv_m1v); }
    else if (ends_with(f, ".AST")) { files[i].p = mv_ast; files[i].n = (uint32_t)(mv_ast_end - mv_ast); }
    else return 0;
    files[i].sct = 0; files[i].state = ADXF_STAT_STOP;
    opens++;
    return &files[i];
}
void ADXF_Close(ADXF a) { if (a) memset(a, 0, sizeof *a); }
int32_t ADXF_Seek(ADXF a, int32_t p, int32_t t) { (void)t; a->sct = (uint32_t)p; return p; }
int32_t ADXF_ReadNw(ADXF a, int32_t n, void *b) {
    uint32_t off = a->sct * 2048u, k = off < a->n ? a->n - off : 0;
    if (k > (uint32_t)n * 2048u) k = (uint32_t)n * 2048u;
    memcpy(b, a->p + off, k);
    a->last = (k + 2047) / 2048; a->sct += a->last;
    a->state = ADXF_STAT_READING; a->polls = 0;
    reads++;
    return (int32_t)a->last;
}
int32_t ADXF_GetStat(ADXF a) { if (a->state == ADXF_STAT_READING && ++a->polls > 1) a->state = ADXF_STAT_READEND; return a->state; }
int32_t ADXF_GetNumReadSct(ADXF a) { return (int32_t)a->last; }
int32_t ADXF_GetFsizeByte(ADXF a) { return (int32_t)a->n; }
int32_t ADXF_Stop(ADXF a) { a->state = ADXF_STAT_STOP; return 0; }

/* ---- PVR backend mock: remembers the bound texture ---- */
static const dc_tex *bound;
static uint32_t bound_tbp;
static int binds;
int dc_gs_pvr_bind_dt(uint32_t tbp0, uint32_t blocks, const dc_tex *t) { (void)blocks; bound = t; bound_tbp = tbp0; binds++; return 0; }
void dc_gs_pvr_unbind(uint32_t tbp0) { if (tbp0 == bound_tbp) bound = NULL; }

/* ---- the game's wrapper object (fields used: +0 handle, +4 work, +0x10 texture object, +0x70 flags, +0x80) ---- */
static uint8_t obj[0x90] __attribute__((aligned(8)));
#define O32(off) (*(int32_t *)(obj + (off)))

static void wrapper_status(void) {   /* func_00240AE0 */
    uint32_t f = 0;
    if (O32(0)) switch (dc_mwPlyGetStat(O32(0))) {
        case 2: f |= 2; /* fall through */
        case 1: f |= 1; break;
        case 4: f |= 0x80000000u; break;
        case 3: f |= 8; break;
    }
    O32(0x70) = (int32_t)f;
}
static int wrapper_update(void) {     /* func_00240A30; returns 1 when a new frame was pushed */
    int32_t frm[0x28];
    int got = 0;
    wrapper_status();
    if (O32(0)) {
        memset(frm, 0, sizeof frm);
        if (!dc_mwPlyIsPause(O32(0))) dc_mwPlyGetCurFrm(O32(0), frm);
        if (frm[0]) { dc_mwsfd_frame_push(obj, frm[0]); dc_mwPlyRelCurFrm(O32(0)); O32(0x70) |= 4; got = 1; }
        else O32(0x70) &= ~4;
    }
    return got;
}
static int32_t wrapper_ms(void) {     /* func_00240C70 */
    int32_t a = 0, b = 0;
    dc_mwPlyGetTime(O32(0), &a, &b);
    return a * 1000 / b;
}

static void draw(void) {
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t v;
    float u1 = 320.0f / bound->w, v1 = 176.0f / bound->h;
    pvr_poly_cxt_txr(&cxt, PVR_LIST_OP_POLY, PVR_TXRFMT_RGB565, bound->w, bound->h, bound->vram, PVR_FILTER_BILINEAR);
    pvr_poly_compile(&hdr, &cxt);
    fDtSetTAParameters(&hdr, (const fDtHeader *)bound->hdr_copy, bound->vram);   /* as src/pvr/gs_pvr.c does */
    pvr_prim(&hdr, sizeof hdr);
    v.argb = 0xFFFFFFFF; v.oargb = 0; v.z = 1;
    v.flags = PVR_CMD_VERTEX; v.x = 0; v.y = 416; v.u = 0; v.v = v1; pvr_prim(&v, sizeof v);
    v.y = 64; v.v = 0; pvr_prim(&v, sizeof v);
    v.x = 640; v.y = 416; v.u = u1; v.v = v1; pvr_prim(&v, sizeof v);
    v.flags = PVR_CMD_VERTEX_EOL; v.y = 64; v.v = 0; pvr_prim(&v, sizeof v);
}

int main(void) {
    pvr_init_params_t pp = { { PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_0, PVR_BINSIZE_0, PVR_BINSIZE_0 }, 256 * 1024, 0, 0, 0, 0, 0 };
    int32_t cprm[15], h, ws, ms_prev = -1, ms_back = 0, frames = 0, fail = 0, seen_prep = 0, seen_play = 0, vbl = 0, paused_frames = 0;
    uint32_t flags_prev = 0;
    pvr_init(&pp);
    pvr_set_bg_color(0.0f, 0.2f, 0.0f);
    dc_dma_init();
    /* create: same order as func_00240650 */
    dc_mwPlySetCbFunc(NULL, 0);
    { float initprm[8] = { 59.94f }; dc_mwPlyInitSfdFx(initprm); }
    memset(cprm, 0, sizeof cprm);
    cprm[0] = 1; cprm[1] = 10 << 20; cprm[2] = 320; cprm[3] = 240; cprm[4] = 2; cprm[5] = 1;   /* VIDEO_AUDIO defaults */
    ws = dc_mwPlyCalcWorkCprmSfd(cprm);
    O32(4) = (int32_t)(uintptr_t)memalign(32, (size_t)ws);
    cprm[6] = O32(4); cprm[7] = ws;
    h = dc_mwPlyCreateSofdec(cprm);
    O32(0) = h;
    *(uint32_t *)(obj + 0x10 + 0x38) = 0x2A40u;    /* TEX0.TBP0 of the GS movie texture (any value) */
    O32(0x10 + 0x58) = 0x1234;                     /* upload packet pointer: the shim must clear it */
    printf("SHIMTEST: work %d handle %s\n", (int)ws, h ? "ok" : "NULL");
    if (!h) { printf("SHIMTEST: FAIL\nSHIMTEST: exit\n"); return 1; }
    dc_mwPlyPause(h, 0);                           /* MovieManager Play: Pause(0) then Start */
    dc_mwPlyStartFname(h, "PS2_MOV/MOVIE1/M3_04.sfd");
    dc_mwPlySetOutVol(h, 0);
    for (;;) {
        int32_t ms;
        uint32_t f;
        pvr_wait_ready();
        vbl++;
        if (vbl == 300) dc_mwPlyPause(h, 1);       /* 1 s pause at 5 s (MovieManager pauses on game state >= 5) */
        if (vbl == 360) dc_mwPlyPause(h, 0);
        if (dc_mwPlyIsPause(h)) paused_frames++;
        frames += wrapper_update();
        f = (uint32_t)O32(0x70);
        if (f & 1) seen_prep = 1;
        if (f & 2) seen_play = 1;
        ms = wrapper_ms();
        if (ms < ms_prev) ms_back++;
        ms_prev = ms;
        if (O32(0x10 + 0x58)) fail |= 1;
        pvr_scene_begin();
        pvr_list_begin(PVR_LIST_OP_POLY);
        if (bound) draw();
        pvr_list_finish();
        pvr_scene_finish();
        if (f != flags_prev) { printf("SHIMTEST: vbl %d flags %08x time %d ms frames %d\n", vbl, (unsigned)f, (int)ms, frames); flags_prev = f; }
        if (f & 8) break;                          /* play end */
        if ((f & 0x80000000u) || vbl > 60 * 60) { fail |= 2; break; }
    }
    printf("SHIMTEST: frames pushed %d binds %d tbp %04x time_end %d ms time_backwards %d paused_vbl %d opens %d reads %d prep %d play %d\n",
           frames, binds, (unsigned)bound_tbp, (int)wrapper_ms(), (int)ms_back, paused_frames, opens, reads, seen_prep, seen_play);
    dc_mwPlyStop(h);
    dc_mwPlyDestroy(h);                            /* destroy order of func_00240990 */
    dc_mwPlyFinishSfdFx();
    if (frames != 600 || bound_tbp != 0x2A40u || ms_back || !seen_play || bound) fail |= 4;
    printf("SHIMTEST: %s (fail mask %d)\nSHIMTEST: exit\n", fail ? "FAIL" : "PASS", fail);
    return 0;
}
