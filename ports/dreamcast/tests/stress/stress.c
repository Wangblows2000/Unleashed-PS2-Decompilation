/* src/pvr stress test with REAL game content (tests/stress/mk_stress.py -> build-pvr/stress/scenes.bin, linked in):
 * Sonic Unleashed stage terrain and character meshes (Ninja .sno VIF1 packets decoded at build time) drawn with their
 * real textures as stored on the DC disc (PVN1 native leaves, uploaded by IMAGE transfers whose DMA source is the leaf,
 * exactly like the game's func_00534AB0), all through dc_gs_gif_stream / dc_gs_pvr_flip (the game's GS entry points).
 * The SH-4 transform + GIF packet build below stands in for VU1 (the VU1 agent's corpus will drive the real
 * VIF1 -> VU1 -> XGKICK path later): per strip a PATH1-style PACKED tag (PRE prim, NREG 3: ST RGBAQ XYZF2), ADC on
 * vertices of triangles that cross the near plane or leave the guard band (as the game's clipping microcode does).
 * GS memory like the game's: 640x448 CT32 frame + Z24 buffer, the remaining 232 pages hold textures; a texture not in
 * GS memory is uploaded into a ring (older textures are overwritten = released by the backend, as on the PS2).
 * Phases (PHASE_FRAMES frames each, the first WARM not measured; stress_phase = phase * 1000 + frame is logged by the
 * harness for one screenshot per phase): 0 stg061 walk 1x, 1 stg061 2x (geometry submitted twice), 2 stg061 4x,
 * 3 stg061 overview (whole stage), 4 stg174 walk, 5 stg031 walk, 6 texture wall (every texture of all sets each frame,
 * GS memory thrash) + stg061, 7 16 Sonic models (bind pose) + stg061. With -DSTRESS_VU1 (tests/vu1 corpus of the VU1
 * agent): 8 stg174_o_S01 terrain through the REAL path (VIF1 -> dc_vu1 -> translated VU1 microcode -> XGKICK ->
 * dc_gs_gif_stream), textured with its PVN1 leaves, 9 the same 4x, 10 16 Sonic (skinned program) + terrain via VU1.
 * One STRESS line per phase (averages); emulator numbers (flycast), not hardware. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvrtex.h"
#include "pvr_ta.h"
#include "../dma/dc_dma.h"

KOS_INIT_FLAGS(INIT_DEFAULT);
extern const uint8_t stress_blob[];

typedef struct { char name[24]; uint32_t m0, nm, t0, nused, nt; float c[3], r, f[3], e; } scene_t;   /* f/e: vertex median / 70th pct radius */
typedef struct { uint32_t kind, dpsm, rrw, rrh, off, bytes; } xf_t;
typedef struct { uint32_t pay, pf, vpsm, tw, th, nx; xf_t x[16]; char name[32]; } tex_t;
typedef struct { int32_t tex; uint32_t tr, test, alpha, b0, nb; float c[3], r; } mesh_t;
typedef struct { uint32_t v0, nv, prim; } batch_t;
typedef struct { float x, y, z, s, t; uint32_t c; } vert_t;
static const scene_t *SC; static const tex_t *TX; static const mesh_t *ME; static const batch_t *BA; static const vert_t *VE;
static const uint8_t *LE; static uint32_t nscene, ntex;

#define PK_QW 6144
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static inline void qw(uint64_t lo, uint64_t hi) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; }
static void flush(void) { if (pq) dc_gs_gif_stream(pk, pq); pq = 0; }
static void giftag(uint32_t nloop, int eop, int pre, uint32_t prim, int flg, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | ((uint64_t)eop << 15) | ((uint64_t)pre << 46) | ((uint64_t)(prim & 0x7FF) << 47) |
       ((uint64_t)flg << 58) | ((uint64_t)(nreg & 15) << 60), regs);
}
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { if (pq + 16 > PK_QW) flush(); ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }
enum { TEX0_1 = 0x06, CLAMP_1 = 0x08, TEX1_1 = 0x14, XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, ALPHA_1 = 0x42,
       TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E, BITBLTBUF = 0x50, TRXPOS = 0x51, TRXREG = 0x52, TRXDIR = 0x53 };

/* ---------------- textures: GS memory ring, uploads straight from the PVN1 leaves */
#define GS_TEX_LO (280u * 32)          /* after frame (pages 0..139) and Z (140..279) */
#define GS_TEX_HI (512u * 32)
#define NTEX_MAX 512
static uint32_t r_lo[NTEX_MAX], r_hi[NTEX_MAX], r_tbp[NTEX_MAX], r_cbp[NTEX_MAX];
static uint8_t r_ok[NTEX_MAX];
static uint32_t ring = GS_TEX_LO;
static uint32_t f_up_bytes, f_up_tex;   /* this frame: GS upload bytes / textures uploaded */

static void upload_ref(uint32_t dbp, uint32_t dpsm, uint32_t rrw, uint32_t rrh, const void *src, uint32_t bytes) {
    uint32_t dbw = rrw / 64 ? rrw / 64 : 1;
    ad_begin();
    ad(BITBLTBUF, ((uint64_t)dbp << 32) | ((uint64_t)dbw << 48) | ((uint64_t)dpsm << 56));
    ad(TRXPOS, 0); ad(TRXREG, rrw | ((uint64_t)rrh << 32)); ad(TRXDIR, 0);
    ad_end();
    giftag((bytes + 15) / 16, 1, 0, 0, 2, 0, 0);
    flush();
    dc_gs_gif_stream((const uint64_t *)src, (bytes + 15) / 16);   /* DMA REF: the GIF reads the loaded asset in place */
}
static void tex_bind(int i) {
    if (r_ok[i]) return;
    const tex_t *T = &TX[i];
    uint32_t need = 0;
    for (uint32_t k = 0; k < T->nx; k++) need += (T->x[k].bytes + 255) / 256;
    if (ring + need > GS_TEX_HI) ring = GS_TEX_LO;
    uint32_t lo = ring, hi = ring + need;
    ring = (hi + 31) & ~31u;
    for (uint32_t j = 0; j < ntex; j++) if (r_ok[j] && r_lo[j] < hi && lo < r_hi[j]) r_ok[j] = 0;
    uint32_t b = lo;
    for (uint32_t k = 0; k < T->nx; k++) {
        const xf_t *x = &T->x[k];
        if (x->kind == 0) r_cbp[i] = b;
        if (x->kind == 1) r_tbp[i] = b;
        upload_ref(b, x->dpsm, x->rrw, x->rrh, LE + T->pay + x->off, x->bytes);
        b += (x->bytes + 255) / 256;
        f_up_bytes += x->bytes;
    }
    r_lo[i] = lo; r_hi[i] = hi; r_ok[i] = 1; f_up_tex++;
}
static uint64_t tex0(int i, int tfx) {
    const tex_t *T = &TX[i];
    uint32_t w = 1u << T->tw;
    return r_tbp[i] | (uint64_t)(w / 64 ? w / 64 : 1) << 14 | (uint64_t)T->vpsm << 20 | (uint64_t)T->tw << 26 |
           (uint64_t)T->th << 30 | 1ull << 34 | (uint64_t)tfx << 35 | (uint64_t)r_cbp[i] << 37 | (uint64_t)(T->pf == 9 ? 0 : 2) << 51;
}

/* ---------------- camera / transform (VU1 stand-in) */
typedef struct { float m[16]; } mat4;   /* column-major: clip = M * (x, y, z, 1) */
static mat4 mmul(const mat4 *a, const mat4 *b) {
    mat4 r;
    for (int c = 0; c < 4; c++) for (int k = 0; k < 4; k++)
        r.m[c * 4 + k] = a->m[k] * b->m[c * 4] + a->m[4 + k] * b->m[c * 4 + 1] + a->m[8 + k] * b->m[c * 4 + 2] + a->m[12 + k] * b->m[c * 4 + 3];
    return r;
}
static mat4 lookat(const float e[3], const float t[3]) {
    float f[3] = { t[0] - e[0], t[1] - e[1], t[2] - e[2] }, l = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]);
    f[0] /= l; f[1] /= l; f[2] /= l;
    float s[3] = { f[2], 0, -f[0] }; l = sqrtf(s[0] * s[0] + s[2] * s[2]); if (l < 1e-6f) { s[0] = 1; l = 1; } s[0] /= l; s[2] /= l;
    float u[3] = { f[1] * s[2] - f[2] * s[1], f[2] * s[0] - f[0] * s[2], f[0] * s[1] - f[1] * s[0] };   /* up = f x s */
    mat4 v = { { s[0], u[0], f[0], 0, s[1], u[1], f[1], 0, s[2], u[2], f[2], 0,
                 -(s[0] * e[0] + s[1] * e[1] + s[2] * e[2]), -(u[0] * e[0] + u[1] * e[1] + u[2] * e[2]),
                 -(f[0] * e[0] + f[1] * e[1] + f[2] * e[2]), 1 } };
    return v;
}
/* view space (x right, y up, z forward) -> (pixel x * w, pixel y * w, -, w), viewport 640 x 448, 60 deg vertical */
static mat4 proj(void) {
    float fy = 224.0f / tanf(30.0f * (float)M_PI / 180.0f);
    mat4 p = { { fy, 0, 0, 0, 0, -fy, 0, 0, 320, 224, 0, 1, 0, 0, 0, 0 } };
    return p;
}
static float g_near = 1.0f, g_zk, g_far;   /* g_far > 0: draw distance (view depth) */
static mat4 VP, V;
static uint32_t f_verts, f_tris, f_strips, f_adc, f_mesh, f_cull;
static float f_area_op, f_area_tr;

static int sphere_vis(const float c[3], float r) {
    float x = V.m[0] * c[0] + V.m[4] * c[1] + V.m[8] * c[2] + V.m[12];
    float y = V.m[1] * c[0] + V.m[5] * c[1] + V.m[9] * c[2] + V.m[13];
    float z = V.m[2] * c[0] + V.m[6] * c[1] + V.m[10] * c[2] + V.m[14];
    if (z + r < g_near) return 0;
    if (g_far > 0.0f && z - r > g_far) return 0;
    /* side planes of a 60 deg vertical / 80 deg horizontal frustum (conservative) */
    if (x - r > z * 0.84f + r * 0.4f || -x - r > z * 0.84f + r * 0.4f) return 0;
    if (y - r > z * 0.58f + r * 0.2f || -y - r > z * 0.58f + r * 0.2f) return 0;
    return 1;
}

#ifdef MESH_ID   /* diagnosis: meshes untextured, vertex colour = global mesh index (4 bits per channel, x8 + 4) */
static uint32_t g_idc;
#endif
static void draw_strip(const mat4 *M, const vert_t *v, uint32_t nv, uint32_t prim, int tr) {
    if (pq + 1 + 3 * nv > PK_QW) flush();
    giftag(nv, 1, 1, prim, 0, 3, 0x412);
    float px[3] = { 0 }, py[3] = { 0 }; int bad[3] = { 0, 0, 0 };
    float area = 0;
    const float *m = M->m;
    for (uint32_t i = 0; i < nv; i++) {
        float x = v[i].x, y = v[i].y, z = v[i].z;
        float cx = m[0] * x + m[4] * y + m[8] * z + m[12];
        float cy = m[1] * x + m[5] * y + m[9] * z + m[13];
        float cw = m[3] * x + m[7] * y + m[11] * z + m[15];
        int b = cw < g_near;
        float q = b ? 1.0f / g_near : 1.0f / cw;
        float sx = cx * q, sy = cy * q;
        if (sx < -1600 || sx >= 2048 || sy < -1700 || sy >= 2048) b = 1;   /* GS 12.4 window coordinates (XYOFFSET 2048) wrap at 4096 */
        int k = i % 3; px[k] = sx; py[k] = sy; bad[k] = b;
        int adc = i < 2 || bad[0] || bad[1] || bad[2];
        if (!adc) {
            float a = (px[1] - px[0]) * (py[2] - py[0]) - (px[2] - px[0]) * (py[1] - py[0]);
            area += a < 0 ? -a : a;
        } else if (i >= 2) f_adc++;
        union { float f; uint32_t u; } S = { v[i].s * q }, T = { v[i].t * q }, Q = { q };
        uint32_t c = v[i].c;
#ifdef MESH_ID
        c = g_idc;
#endif
        qw(S.u | (uint64_t)T.u << 32, Q.u);
        qw((c & 0xFF) | (uint64_t)((c >> 8) & 0xFF) << 32, ((c >> 16) & 0xFF) | (uint64_t)(c >> 24) << 32);
        int ix = (int)((2048.0f + (b ? 0 : sx)) * 16.0f), iy = (int)((2048.0f + (b ? 0 : sy)) * 16.0f);
        uint32_t z24 = (uint32_t)(q * g_zk); if (z24 > 0xFFFFFF) z24 = 0xFFFFFF;
        qw((uint32_t)(ix & 0xFFFF) | (uint64_t)(uint32_t)(iy & 0xFFFF) << 32, ((uint64_t)z24 << 4) | ((uint64_t)adc << 47));
    }
    f_verts += nv; f_strips++; f_tris += nv >= 2 ? nv - 2 : 0;
    if (tr) f_area_tr += area * 0.5f; else f_area_op += area * 0.5f;
}

static int cur_tex = -2, cur_tr = -1; static uint32_t cur_test, cur_alpha;
static void mesh_state(const mesh_t *m) {
    if (m->tex == cur_tex && (int)m->tr == cur_tr && m->test == cur_test && m->alpha == cur_alpha) return;
    if (m->tex >= 0) tex_bind(m->tex);
    ad_begin();
    if (m->tex >= 0) ad(TEX0_1, tex0(m->tex, 0));
    ad(TEST_1, (m->test & ~(3u << 17)) | 1u << 16 | 2u << 17);      /* material TEST, depth GEQUAL */
    ad(ALPHA_1, m->alpha);
    ad(ZBUF_1, 140 | (1ull << 24) | ((uint64_t)(m->tr ? 1 : 0) << 32));
    ad_end();
    cur_tex = m->tex; cur_tr = m->tr; cur_test = m->test; cur_alpha = m->alpha;
}
#ifndef STRESS_PASSES
#define STRESS_PASSES 3                                   /* bit 0 opaque meshes, bit 1 transparent meshes (diagnosis) */
#endif
static void draw_scene(int s, const mat4 *M, int copies) {
    const scene_t *S = &SC[s];
    for (int pass = 0; pass < 2; pass++)                  /* opaque, then transparent */
        for (uint32_t k = 0; k < S->nm && ((STRESS_PASSES >> pass) & 1); k++) {
            const mesh_t *m = &ME[S->m0 + k];
            if ((int)m->tr != pass) continue;
            if (!sphere_vis(m->c, m->r)) { f_cull++; continue; }
            f_mesh++;
            mesh_state(m);
            uint32_t prim = (m->tex >= 0 ? 0x1C : 0x0C) | (m->tr ? 0x40 : 0);
#ifdef MESH_ID
            { uint32_t gi = S->m0 + k; prim &= ~0x10u;
              g_idc = 0x80000000u | (((gi >> 8) & 15) * 8 + 4) << 16 | (((gi >> 4) & 15) * 8 + 4) << 8 | ((gi & 15) * 8 + 4); }
#endif
            for (int c = 0; c < copies; c++)
                for (uint32_t b = 0; b < m->nb; b++) { const batch_t *B = &BA[m->b0 + b]; draw_strip(M, VE + B->v0, B->nv, prim, m->tr); }
        }
    flush();
}
static void frame_begin(void) {
    ad_begin();
    ad(FRAME_1, 0 | (10ull << 16)); ad(ZBUF_1, 140 | (1ull << 24));
    ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad(PRMODECONT, 1); ad(TEX1_1, 0x60); ad(CLAMP_1, 0); ad(TEST_1, 1 << 16 | 1 << 17); ad(ALPHA_1, 0x44);
    ad_end();
    giftag(1, 0, 1, 6, 0, 4, 0x5151);                     /* clear: SPRITE, depth always, z 0 */
    qw(60 | (70ull << 32), 90 | (128ull << 32)); qw((2048 * 16) | ((uint64_t)(2048 * 16) << 32), 0);
    qw(60 | (70ull << 32), 90 | (128ull << 32)); qw(((2048 + 640) * 16) | ((uint64_t)((2048 + 448) * 16) << 32), 0);
    flush();
    cur_tex = -2; cur_tr = -1;
}

/* texture wall: every texture of all sets in one frame (cells of 26 px, STQ strips like the game's 2D) */
#ifndef STRESS_WALL_TEST
#define STRESS_WALL_TEST 0x5000d                          /* stage material: ATE GREATER AREF 0 (PT list) */
#endif
static void draw_wall(void) {
    mat4 I = { { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 } };
    uint32_t cols = 24;
    for (uint32_t i = 0; i < ntex; i++) {
        mesh_t m = { (int32_t)i, 0, STRESS_WALL_TEST, 0x44, 0, 0, { 0, 0, 0 }, 0 };
        mesh_state(&m);
        float x0 = (i % cols) * 26.0f + 8, y0 = (i / cols) * 26.0f + 8;
        vert_t q[4] = { { x0, y0, 0, 0, 0, 0x80808080 }, { x0 + 24, y0, 0, 1, 0, 0x80808080 },
                        { x0, y0 + 24, 0, 0, 1, 0x80808080 }, { x0 + 24, y0 + 24, 0, 1, 1, 0x80808080 } };
        float w = 2.0f * g_near;                            /* in front of everything: q = 1/w */
        for (int k = 0; k < 4; k++) { q[k].x *= w; q[k].y *= w; q[k].z = w; }
        mat4 M = I; M.m[3] = 0; M.m[7] = 0; M.m[11] = 1; M.m[15] = 0; M.m[10] = 0;   /* w = z */
        draw_strip(&M, q, 4, 0x1C, 0);
    }
    flush();
}

/* ---------------- VU1 path (tests/vu1 corpus, VU1 agent): VIF1 -> dc_vu1 -> translated VU1 -> XGKICK -> src/pvr */
#ifdef STRESS_VU1
#include "dc_vu1.h"
#include "vmc.h"
const dc_vu1_prog_t dc_vu0_progs[1];                      /* dc_vu1.c VU0 section externs (unused) */
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { dc_gs_gif_stream(p, qwc); }
extern uint8_t stress_vmc[], stress_vmc_end[];
typedef struct { int32_t tex; uint32_t skinned; float w[16]; } vmcx_t;
static vmc_t VMC; static const vmcx_t *VX; static uint32_t nvx;
static uint32_t vsel_terrain[128], n_terrain, vsel_sonic[32], n_sonic;
static mat4 g_pvu;
static void vu_mesh(uint32_t i, const mat4 *VW) {
    const vmc_mesh_t *m = &VMC.m[i];
    if (i < nvx && VX[i].tex >= 0) { mesh_t ms = { VX[i].tex, 0, 0x5000d, 0x44, 0, 0, { 0, 0, 0 }, 0 }; mesh_state(&ms); flush(); }
    mat4 W; memcpy(W.m, VX[i].w, 64);
    mat4 M = mmul(VW, &W); M = mmul(&g_pvu, &M);
    float *c = (float *)vmc_stream(&VMC, m->s_const, NULL);
    memcpy(c + m->mvp_word, M.m, 64);                    /* VU column layout = column-major */
    vmc_kick(&VMC, i, VMC_PATH_VIF);
    f_verts += m->nvert; f_strips += m->nbatch; f_mesh++;
}
#endif

volatile uint32_t stress_phase __attribute__((used));
#ifndef PHASE_FRAMES
#define PHASE_FRAMES 30
#endif
#ifndef WARM
#define WARM 8
#endif
#ifndef STRESS_PHASES
#define STRESS_PHASES 0xFFF   /* bit p: run phase p */
#endif
enum { NPHASE = 12 };
static const char *pname[NPHASE] = { "stg061 1x", "stg061 2x", "stg061 4x", "stg061 overview", "stg174", "stg031",
    "texture wall + stg061", "16 Sonic + stg061", "VU1 stg174 terrain", "VU1 stg174 terrain 4x", "VU1 16 Sonic + terrain",
    "stg061 draw dist E/3" };
typedef struct { uint64_t frame, cpu, gif, flip, upl; uint64_t verts, tris, strips, adc, mesh, cull, upb, upt, eop, ept, etr,
                 chunks, flushes, area_op, area_tr, scenes, tabytes, tawait, tasub, n; uint32_t vram_tex, vram_free, evict, palfull, inl_vram, dma, sq,
                 reuse, ovf, drop, speak; } acc_t;

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    const uint32_t *H = (const uint32_t *)stress_blob;
    if (H[0] != 0x31525453) { printf("STRESS: bad blob\n"); return 1; }
    nscene = H[2]; ntex = H[3];
    SC = (const scene_t *)(stress_blob + H[7]); TX = (const tex_t *)(stress_blob + H[8]); ME = (const mesh_t *)(stress_blob + H[9]);
    BA = (const batch_t *)(stress_blob + H[10]); VE = (const vert_t *)(stress_blob + H[11]); LE = stress_blob + H[12];
    printf("STRESS: blob %u scenes, %u textures, %u meshes, %u strips, %u verts, leaves %u B, vu1 table %u\n", (unsigned)nscene,
           (unsigned)ntex, (unsigned)H[4], (unsigned)H[5], (unsigned)H[6], (unsigned)H[13], (unsigned)H[15]);
    for (uint32_t s = 0; s < nscene; s++)
        printf("STRESS: scene %u %s: %u meshes, %u textures drawn (+%u resident only), focus %.0f %.0f %.0f extent %.0f (bbox radius %.0f)\n",
               (unsigned)s, SC[s].name, (unsigned)SC[s].nm, (unsigned)SC[s].nused, (unsigned)(SC[s].nt - SC[s].nused), SC[s].f[0], SC[s].f[1],
               SC[s].f[2], SC[s].e, SC[s].r);
    dc_gs_pvr_init();
    static uint64_t gspriv[0x400];
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);   /* DISPLAY1 640 x 448 */
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    gspriv[0x70 >> 3] = 0; dc_gs_pvr_priv_write(0x12000070, gspriv);       /* DISPFB1 = FBP 0 */
    int nph = 8;
#ifdef STRESS_VU1
    dc_vu1_init();
    if (vmc_open(&VMC, stress_vmc, (uint32_t)(stress_vmc_end - stress_vmc))) printf("STRESS: corpus rejected\n");
    else {
        VX = (const vmcx_t *)(stress_blob + H[14]); nvx = H[15];
        for (uint32_t i = 0; i < VMC.h->nmesh; i++) {
            const char *mn = vmc_str(&VMC, VMC.m[i].model);
            if (strstr(mn, "stg174_o_S01") && n_terrain < 128) vsel_terrain[n_terrain++] = i;
            if (strstr(mn, "/sonic.sno") && n_sonic < 32) vsel_sonic[n_sonic++] = i;
        }
        printf("STRESS: vu1 corpus %u meshes: terrain %u, sonic %u\n", (unsigned)VMC.h->nmesh, (unsigned)n_terrain, (unsigned)n_sonic);
        nph = NPHASE;
    }
#endif
    const mat4 P = proj();
    static acc_t A[NPHASE];
    const gs_pvr_tex_stats_t *TS = &gs_pvr_tex_stats;
    uint64_t tprev = timer_ns_gettime64();
    for (uint32_t frame = 0; frame < (uint32_t)nph * PHASE_FRAMES; frame++) {
        int ph = frame / PHASE_FRAMES, fi = frame % PHASE_FRAMES;
        if (!((STRESS_PHASES >> ph) & 1)) { frame += PHASE_FRAMES - 1 - fi; continue; }
        stress_phase = ph * 1000 + fi;
        int s = ph == 4 || (ph >= 8 && ph <= 10) ? 1 : ph == 5 ? 2 : 0;
        if (s >= (int)nscene) s = 0;
        const scene_t *S = &SC[s];
        float a = frame * 0.01f, E = S->e;
        float eye[3], at[3];
        if (ph == 3) {                                    /* overview: the whole stage in view */
            eye[0] = S->c[0] + S->r * 1.1f * cosf(a); eye[1] = S->c[1] + S->r * 0.8f; eye[2] = S->c[2] + S->r * 1.1f * sinf(a);
            at[0] = S->c[0]; at[1] = S->c[1]; at[2] = S->c[2];
        } else {                                          /* walk: around the dense part, looking across it */
            eye[0] = S->f[0] + E * 0.6f * cosf(a); eye[1] = S->f[1] + E * 0.15f; eye[2] = S->f[2] + E * 0.6f * sinf(a);
            at[0] = S->f[0] - E * 0.3f * cosf(a); at[1] = S->f[1]; at[2] = S->f[2] - E * 0.3f * sinf(a);
        }
        g_near = (ph == 3 ? S->r : E) * 0.002f + 0.05f; g_zk = 16777215.0f * g_near; g_far = ph == 11 ? E / 3.0f : 0.0f;
        V = lookat(eye, at); VP = mmul(&P, &V);
        f_verts = f_tris = f_strips = f_adc = f_mesh = f_cull = f_up_bytes = f_up_tex = 0; f_area_op = f_area_tr = 0;
        uint64_t upl0 = TS->inl_ns + TS->upload_ns, t0 = timer_ns_gettime64();
        frame_begin();
        if (ph < 8 || ph == 11) draw_scene(s, &VP, ph == 1 ? 2 : ph == 2 ? 4 : 1);
        if (ph == 6) draw_wall();
        if (ph == 7 && nscene > 3) {                       /* 16 Sonics in bind pose, 4 x 4 in front of the camera */
            for (int k = 0; k < 16; k++) {
                float sc = E * 0.03f, ox = ((k & 3) - 1.5f) * sc * 1.2f, oz = E * 0.15f + (k >> 2) * sc * 1.5f;
                mat4 W = { { sc, 0, 0, 0, 0, sc, 0, 0, 0, 0, sc, 0, ox, -sc * 0.6f, oz, 1 } };   /* model -> view */
                mat4 M = mmul(&P, &W), Vs = V;
                V = W;                                     /* mesh culling: model -> view of this instance */
                draw_scene(3, &M, 1);
                V = Vs;
            }
        }
#ifdef STRESS_VU1
        if (ph >= 8 && ph <= 10) {
            float t = 1.0f / tanf(27.5f * (float)M_PI / 180.0f);
            mat4 Pv = { { t * 0.75f, 0, 0, 0, 0, t, 0, 0, 0, 0, 0, 1, 0, 0, g_near, 0 } };   /* clip z = near, w = depth */
            g_pvu = Pv;
            ad_begin(); ad(PRMODECONT, 0); ad(XYOFFSET_1, ((2048 - 320) * 16) | ((uint64_t)((2048 - 224) * 16) << 32)); ad_end(); flush();
            for (int c = 0; c < (ph == 9 ? 4 : 1); c++)
                for (uint32_t k = 0; k < n_terrain; k++) vu_mesh(vsel_terrain[k], &V);
            if (ph == 10)
                for (int k = 0; k < 16; k++) {
                    float sc = E * 0.03f, ox = ((k & 3) - 1.5f) * sc * 1.2f, oz = E * 0.15f + (k >> 2) * sc * 1.5f;
                    mat4 W = { { sc, 0, 0, 0, 0, sc, 0, 0, 0, 0, sc, 0, ox, -sc * 0.6f, oz, 1 } };
                    for (uint32_t j = 0; j < n_sonic; j++) vu_mesh(vsel_sonic[j], &W);
                }
            ad_begin(); ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(PRMODECONT, 1); ad_end(); flush();
        }
#endif
        uint64_t t1 = timer_ns_gettime64();
        dc_gs_pvr_flip();
        uint64_t t2 = timer_ns_gettime64();
        if (fi >= WARM) {                                  /* skip the warm-up (first uploads) */
            acc_t *X = &A[ph];
            gs_pvr_vram_t vu; gs_pvr_vram_usage(&vu);
            X->frame += t2 - tprev; X->cpu += t1 - t0; X->gif += gs_pvr_stats.gif_ns; X->flip += t2 - t1;
            X->upl += TS->inl_ns + TS->upload_ns - upl0;
            X->verts += f_verts; X->tris += f_tris; X->strips += f_strips; X->adc += f_adc; X->mesh += f_mesh; X->cull += f_cull;
            X->upb += f_up_bytes; X->upt += f_up_tex;
#ifdef TA_STATS_LISTS   /* TA bytes per list, most bytes of one scene (src/pvr/pvr_ta.h) */
            X->eop += ta_last.lbytes[0]; X->ept += ta_last.lbytes[1]; X->etr += ta_last.lbytes[2];
            if (ta_last.scene_peak > X->speak) X->speak = ta_last.scene_peak;
#else                   /* entries of the last batch x 32 */
            X->eop += 32 * gs_pvr_stats.entries[0]; X->ept += 32 * gs_pvr_stats.entries[1]; X->etr += 32 * gs_pvr_stats.entries[2];
#endif
            if (ta_last.chunks > X->chunks) X->chunks = ta_last.chunks;
            X->flushes += ta_last.flushes; X->area_op += (uint64_t)f_area_op; X->area_tr += (uint64_t)f_area_tr;
            X->scenes += gs_pvr_stats.scenes; X->tabytes += ta_last.bytes; X->tawait += ta_last.wait_ns; X->tasub += ta_last.submit_ns; X->n++;
            X->vram_tex = vu.tex; X->vram_free = vu.free; X->evict = vu.evictions; X->palfull = TS->pal_full; X->inl_vram = TS->inl_vram;
            X->dma = TS->dma; X->sq = TS->sq; X->reuse = TS->inl_reuse; X->ovf = ta_ovf; X->drop = TS->inl_drop;
        }
#ifdef STRESS_DMALOG     /* per phase (measured frames): DMA cache writeback / waits (src/dma stats), TA transfers */
        {   extern dc_dma_stats_t dc_dma_stats; static dc_dma_stats_t d0; static uint64_t wb, wt, tw; static uint32_t nx, ndx, nf;
            if (fi >= WARM) { wb += dc_dma_stats.wback_ns - d0.wback_ns; wt += dc_dma_stats.wait_ns - d0.wait_ns;
                              tw += ta_last.dmawait_ns; nx += ta_last.xfers; ndx += ta_last.dma_xfers; nf++; }
            d0 = dc_dma_stats;
            if (fi == PHASE_FRAMES - 1 && nf) {
                printf("STRESSD: phase %d per frame: dma wback %u us, dma waits %u us (TA before CPU writes %u us), TA xfers %u (dma %u)\n",
                       ph, (unsigned)(wb / nf / 1000), (unsigned)(wt / nf / 1000), (unsigned)(tw / nf / 1000), (unsigned)(nx / nf), (unsigned)(ndx / nf));
                wb = wt = tw = 0; nx = ndx = nf = 0;
            }
        }
#endif
#ifdef STRESS_FRAMELOG   /* per frame: times, TA, DMA waits (src/dma stats deltas) */
        {   extern dc_dma_stats_t dc_dma_stats; static dc_dma_stats_t d0;
            printf("STRESSF: phase %d frame %d: frame %u us cpu %u gs %u flip %u | TA %u B flushes %u scenes %u | dma waits %u (%u us) start_fail %u rejected %u\n",
                   ph, fi, (unsigned)((t2 - tprev) / 1000), (unsigned)((t1 - t0) / 1000), (unsigned)(gs_pvr_stats.gif_ns / 1000), (unsigned)((t2 - t1) / 1000),
                   (unsigned)ta_last.bytes, (unsigned)ta_last.flushes, (unsigned)gs_pvr_stats.scenes, (unsigned)(dc_dma_stats.waits - d0.waits),
                   (unsigned)((dc_dma_stats.wait_ns - d0.wait_ns) / 1000), (unsigned)(dc_dma_stats.start_fail - d0.start_fail), (unsigned)(dc_dma_stats.rejected - d0.rejected));
            d0 = dc_dma_stats; }
#endif
        tprev = t2;
        if (fi == PHASE_FRAMES - 1) {
            acc_t *X = &A[ph]; uint64_t n = X->n ? X->n : 1;
            printf("STRESS: phase %d %-24s frame %6u us | cpu %6u (gs backend %6u, tex upload %4u, rest = transform/VU1 %6u) flip %5u | "
                   "verts %6u tris %6u strips %5u adc %u meshes %u culled %u | TA %u B/frame (op %u pt %u tr %u), scene peak %u B, wait %u us submit %u us, pool peak %u chunks, "
                   "flushes %.2f/frame, scenes %.2f | GS upload %u B/frame (%u tex) | vram tex %u free %u evict %u inl %u dma %u sq %u "
                   "reuse %u drop %u pal full %u ovf %u | area op %.2f tr %.2f screens\n",
                   ph, pname[ph], (unsigned)(X->frame / n / 1000), (unsigned)(X->cpu / n / 1000), (unsigned)(X->gif / n / 1000),
                   (unsigned)(X->upl / n / 1000), (unsigned)((X->cpu - X->gif - X->upl) / n / 1000), (unsigned)(X->flip / n / 1000),
                   (unsigned)(X->verts / n), (unsigned)(X->tris / n), (unsigned)(X->strips / n), (unsigned)(X->adc / n),
                   (unsigned)(X->mesh / n), (unsigned)(X->cull / n), (unsigned)(X->tabytes / n), (unsigned)(X->eop / n), (unsigned)(X->ept / n), (unsigned)(X->etr / n), (unsigned)X->speak,
                   (unsigned)(X->tawait / n / 1000), (unsigned)(X->tasub / n / 1000),
                   (unsigned)X->chunks, (double)X->flushes / n, (double)X->scenes / n, (unsigned)(X->upb / n), (unsigned)(X->upt / n),
                   (unsigned)X->vram_tex, (unsigned)X->vram_free, (unsigned)X->evict, (unsigned)X->inl_vram, (unsigned)X->dma,
                   (unsigned)X->sq, (unsigned)X->reuse, (unsigned)X->drop, (unsigned)X->palfull, (unsigned)X->ovf,
                   (double)X->area_op / n / (640.0 * 448.0), (double)X->area_tr / n / (640.0 * 448.0));
            dc_gs_pvr_report();
        }
    }
    printf("STRESS: done\n");
    for (;;) { frame_begin(); draw_scene(0, &VP, 1); dc_gs_pvr_flip(); }
    return 0;
}
