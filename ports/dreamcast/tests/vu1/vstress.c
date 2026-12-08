/* VU1-path stress test with REAL game content (tests/vu1/vstress.mk; derived from tests/stress/stress.c of the
 * PVR agent): the stg174 boss stage (Egg Dragoon) drawn the way the game draws Ninja models, through the CURRENT tree
 * path: corpus VIF1 traffic (tests/vu1/mesh_corpus.py: library / program microcode, constants + MSCAL, the .sno's
 * prebuilt mesh packets) -> dc_vu1 (native kernels, direct TA into the src/pvr pool; translated programs for the rest)
 * -> src/pvr, textured with the real PVN1 leaves of the DC disc AFS (GS IMAGE uploads whose source is the leaf, into a
 * GS memory ring like the game's), all through the game's GS entry points (dc_gs_gif_stream / dc_gs_pvr_flip).
 * Scene (12 models, 164 mesh sets, 51,144 vertices once): terrain stg174_o_S01 + stg174_a_S01 (tower ring, ground, sea /
 * sky planes), Egg Dragoon + 2 drills, 4 ice walls, 20 rings + a super ring, Sonic + shadow, the werehog, an NPC.
 * Camera: third person behind Sonic running round the tower base (radius 178, 0.012 rad per frame), the boss ahead.
 * Per mesh set a bounding-sphere frustum test before its kick (stands in for the game's object culling).
 * Scale N: the whole set N times (terrain copy k rotated k * 13 deg about the tower axis, objects / characters copy k
 * further along the path), i.e. N times the VU1 work, TA entries and texture binds of the 1x scene.
 * Phases (PHASE_FRAMES frames, the first WARM not measured, same camera path each): 0 objects + characters (no
 * terrain), 1 terrain only, 2 1x, 3 2x, 4 4x, 5 1x from a high camera (30 back, 25 up: fewer terrain triangles cross
 * the guard band), 6 1x through the GS parser (dc_vu1_ta_on = 0).
 * One VSTRESS line per phase (averages, flycast numbers), dc_gs_pvr_report; stress_phase for one PNG per phase
 * (tests/stress/run.sh). -DDC_VU1_PROF build (vstress_p): the VU1 time split (dc_vu1_prof_ns) per phase. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvrtex.h"
#include "pvr_ta.h"
#include "dc_vu1.h"
#include "vmc.h"

KOS_INIT_FLAGS(INIT_DEFAULT);
extern const uint8_t stress_blob[], stress_bnd[];
extern uint8_t stress_vmc[], stress_vmc_end[];

typedef struct { uint32_t kind, dpsm, rrw, rrh, off, bytes; } xf_t;
typedef struct { uint32_t pay, pf, vpsm, tw, th, nx; xf_t x[16]; char name[32]; } tex_t;
typedef struct { int32_t tex; uint32_t skinned; float w[16]; } vmcx_t;
typedef struct { float c[3], r; } bnd_t;
static const tex_t *TX; static const uint8_t *LE; static uint32_t ntex;
static const vmcx_t *VX; static uint32_t nvx; static const bnd_t *BN;
static vmc_t VMC;

/* dc_vu1.c VU0 section externs (unused) + the XGKICK consumer (dc_ps2hw.c in the game) */
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { dc_gs_gif_stream(p, qwc); }

/* ---------------- GS packets (PATH3-style A+D state, IMAGE uploads) */
#define PK_QW 512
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

/* textures: GS memory ring after frame (pages 0..139) and Z (140..279); a texture not in GS memory is uploaded from its
 * PVN1 leaf (DMA REF source = the loaded asset), older ones it overlaps are dropped (released by the backend) */
#define GS_TEX_LO (280u * 32)
#define GS_TEX_HI (512u * 32)
#define NTEX_MAX 512
static uint32_t r_lo[NTEX_MAX], r_hi[NTEX_MAX], r_tbp[NTEX_MAX], r_cbp[NTEX_MAX];
static uint8_t r_ok[NTEX_MAX];
static uint32_t ring = GS_TEX_LO;
static uint32_t f_up_bytes, f_up_tex, f_binds;
static void upload_ref(uint32_t dbp, uint32_t dpsm, uint32_t rrw, uint32_t rrh, const void *src, uint32_t bytes) {
    uint32_t dbw = rrw / 64 ? rrw / 64 : 1;
    ad_begin();
    ad(BITBLTBUF, ((uint64_t)dbp << 32) | ((uint64_t)dbw << 48) | ((uint64_t)dpsm << 56));
    ad(TRXPOS, 0); ad(TRXREG, rrw | ((uint64_t)rrh << 32)); ad(TRXDIR, 0);
    ad_end();
    giftag((bytes + 15) / 16, 1, 0, 0, 2, 0, 0);
    flush();
    dc_gs_gif_stream((const uint64_t *)src, (bytes + 15) / 16);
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
static int cur_tex = -2, cur_tr = -1;
static void mesh_state(int tex, int tr) {   /* the material state the game sets before a mesh (TEX0 / TEST / ALPHA / ZBUF) */
    if (tex == cur_tex && tr == cur_tr) return;
    if (tex >= 0) tex_bind(tex);
    ad_begin();
    if (tex >= 0) ad(TEX0_1, tex0(tex, 0));
    ad(TEST_1, 0x5000d | 1u << 16 | 2u << 17);         /* ATE GREATER AREF 0, depth GEQUAL */
    ad(ALPHA_1, 0x44);
    ad(ZBUF_1, 140 | (1ull << 24) | ((uint64_t)(tr ? 1 : 0) << 32));   /* Z pages 140..279 */
    ad_end();
    flush();
    cur_tex = tex; cur_tr = tr; f_binds++;
}

/* ---------------- camera */
typedef struct { float m[16]; } mat4;   /* column-major: clip = M * (x, y, z, 1) */
static mat4 mmul(const mat4 *a, const mat4 *b) {
    mat4 r;
    for (int c = 0; c < 4; c++) for (int k = 0; k < 4; k++)
        r.m[c * 4 + k] = a->m[k] * b->m[c * 4] + a->m[4 + k] * b->m[c * 4 + 1] + a->m[8 + k] * b->m[c * 4 + 2] + a->m[12 + k] * b->m[c * 4 + 3];
    return r;
}
static mat4 lookat(const float e[3], const float t[3]) {   /* view space: x right, y up, z forward */
    float f[3] = { t[0] - e[0], t[1] - e[1], t[2] - e[2] }, l = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]);
    f[0] /= l; f[1] /= l; f[2] /= l;
    float s[3] = { f[2], 0, -f[0] }; l = sqrtf(s[0] * s[0] + s[2] * s[2]); if (l < 1e-6f) { s[0] = 1; l = 1; } s[0] /= l; s[2] /= l;
    float u[3] = { f[1] * s[2] - f[2] * s[1], f[2] * s[0] - f[0] * s[2], f[0] * s[1] - f[1] * s[0] };
    mat4 v = { { s[0], u[0], f[0], 0, s[1], u[1], f[1], 0, s[2], u[2], f[2], 0,
                 -(s[0] * e[0] + s[1] * e[1] + s[2] * e[2]), -(u[0] * e[0] + u[1] * e[1] + u[2] * e[2]),
                 -(f[0] * e[0] + f[1] * e[1] + f[2] * e[2]), 1 } };
    return v;
}
static mat4 place(float x, float y, float z, float yaw, float sc) {   /* model -> world: scale, yaw about +y, translate */
    float c = cosf(yaw) * sc, s = sinf(yaw) * sc;
    mat4 m = { { c, 0, -s, 0, 0, sc, 0, 0, s, 0, c, 0, x, y, z, 1 } };
    return m;
}
#define NEAR 0.25f
static mat4 V, PV;                       /* view, projection (VU constants: clip z = near, w = depth) */
static uint32_t f_verts, f_mesh, f_cull, f_kick_err;
static uint64_t f_kick_ns, f_state_ns;
static int sphere_vis(const mat4 *MV, const bnd_t *b) {   /* MV: mesh space -> view; conservative 55 x 70 deg frustum */
    if (b->r < 0.0f) return 1;
    const float *m = MV->m, *c = b->c;
    float sx = sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);   /* uniform scale of the instance */
    float r = b->r * sx;
    float x = m[0] * c[0] + m[4] * c[1] + m[8] * c[2] + m[12];
    float y = m[1] * c[0] + m[5] * c[1] + m[9] * c[2] + m[13];
    float z = m[2] * c[0] + m[6] * c[1] + m[10] * c[2] + m[14];
    if (z + r < NEAR) return 0;
    if (x - r > z * 0.75f + r * 0.3f || -x - r > z * 0.75f + r * 0.3f) return 0;
    if (y - r > z * 0.55f + r * 0.2f || -y - r > z * 0.55f + r * 0.2f) return 0;
    return 1;
}
static void vu_mesh(uint32_t i, const mat4 *W) {           /* W: instance model -> world */
    const vmc_mesh_t *m = &VMC.m[i];
    mat4 Wn; memcpy(Wn.m, VX[i].w, 64);
    mat4 MW = mmul(W, &Wn), MV = mmul(&V, &MW);
    if (!sphere_vis(&MV, &BN[i])) { f_cull++; return; }
    uint64_t t0 = timer_ns_gettime64();
    mesh_state(VX[i].tex, (m->prmode & 0x40) != 0);
    uint64_t t1 = timer_ns_gettime64();
    mat4 M = mmul(&PV, &MV);
    float *c = (float *)vmc_stream(&VMC, m->s_const, NULL);
    memcpy(c + m->mvp_word, M.m, 64);                   /* VU column layout = column-major */
    if (vmc_kick(&VMC, i, VMC_PATH_VIF)) f_kick_err++;
    f_kick_ns += timer_ns_gettime64() - t1; f_state_ns += t1 - t0;
    f_verts += m->nvert; f_mesh++;
}
/* corpus mesh ranges per model (by name) */
enum { M_TERR, M_TERRA, M_BOSS, M_DRILL, M_ICE0, M_ICE1, M_RING, M_SRING, M_SHADOW, M_SONIC, M_EVIL, M_NPC, NMOD };
static const char *mname[NMOD] = { "stg174_o_S01", "stg174_a_S01", "EggDragoon_h", "edrn_Drill", "icewall_00", "icewall_01",
                                   "ring_h", "superring_05", "sonic_shadow", "/sonic.sno", "evilsonic.sno", "ptr_npc_boy01_h" };
static uint32_t m0[NMOD], mn[NMOD];
static void draw_model(int k, const mat4 *W) { for (uint32_t j = 0; j < mn[k]; j++) vu_mesh(m0[k] + j, W); }

#define R_RUN 178.0f                    /* path radius round the tower (ring wall 120..145, ground beyond) */
#define Y_RUN (-158.0f)                 /* tower base */
static void path_pt(float a, float r, float dy, float *p) { p[0] = r * cosf(a); p[1] = Y_RUN + dy; p[2] = r * sinf(a); }
static void draw_scene(float a, int copies, int terrain, int objects) {
    for (int c = 0; c < copies; c++) {
        const float da = c * 0.045f;                    /* copy c: 8 units further along the path */
        float p[3];
        if (terrain) {
            mat4 R = place(0, 0, 0, c * 0.2269f, 1.0f);   /* 13 deg about the tower axis */
            draw_model(M_TERR, &R);
        }
        if (objects) {
            /* boss ahead outside the path, facing back; drills at its sides; ice walls across the path */
            path_pt(a + 0.13f + da, R_RUN + 22.0f, 12.0f, p); mat4 B = place(p[0], p[1], p[2], -(a + da), 1.0f); draw_model(M_BOSS, &B);
            for (int s = -1; s <= 1; s += 2) {
                path_pt(a + 0.13f + da + s * 0.05f, R_RUN + 16.0f, 4.0f, p); mat4 D = place(p[0], p[1], p[2], -(a + da), 1.0f); draw_model(M_DRILL, &D);
            }
            for (int w = 0; w < 4; w++) {
                path_pt(a + 0.05f + da + w * 0.012f, R_RUN + (w & 1 ? 2.5f : -2.5f), 0, p);
                mat4 I = place(p[0], p[1], p[2], -(a + da), 1.0f); draw_model(w & 2 ? M_ICE1 : M_ICE0, &I);
            }
            for (int r = 0; r < 20; r++) {
                path_pt(a + 0.012f + da + r * 0.0035f, R_RUN, 1.0f, p); mat4 Rg = place(p[0], p[1], p[2], r * 0.3f, 1.0f); draw_model(M_RING, &Rg);
            }
            path_pt(a + 0.09f + da, R_RUN, 1.5f, p); mat4 S = place(p[0], p[1], p[2], a, 1.0f); draw_model(M_SRING, &S);
            /* characters: Sonic on the path (facing along it) with his shadow, the werehog and an NPC beside him */
            float yaw = -(a + da) + (float)M_PI;            /* model +z along the path tangent */
            path_pt(a + da, R_RUN, 0, p); mat4 C = place(p[0], p[1], p[2], yaw, 1.0f); draw_model(M_SONIC, &C);
            mat4 Sh = place(p[0], p[1] + 0.02f, p[2], yaw, 1.0f); draw_model(M_SHADOW, &Sh);
            path_pt(a + da + 0.018f, R_RUN - 2.0f, 0, p); mat4 E = place(p[0], p[1], p[2], yaw, 1.0f); draw_model(M_EVIL, &E);
            path_pt(a + da + 0.03f, R_RUN + 2.5f, 0, p); mat4 N = place(p[0], p[1], p[2], yaw + 0.6f, 1.0f); draw_model(M_NPC, &N);
        }
        if (terrain) { mat4 R = place(0, 0, 0, c * 0.2269f, 1.0f); draw_model(M_TERRA, &R); }   /* alpha terrain last */
    }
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
    /* the game's mesh state: PRMODE from the program's A+D, viewport centred by the VU constants */
    ad_begin(); ad(PRMODECONT, 0); ad(XYOFFSET_1, ((2048 - 320) * 16) | ((uint64_t)((2048 - 224) * 16) << 32)); ad_end();
    flush();
    cur_tex = -2; cur_tr = -1;
}

volatile uint32_t stress_phase __attribute__((used));
#ifndef PHASE_FRAMES
#define PHASE_FRAMES 16
#endif
#ifndef WARM
#define WARM 4
#endif
#ifndef STRESS_PHASES
#define STRESS_PHASES 0x7F
#endif
enum { NPHASE = 7 };
static const char *pname[NPHASE] = { "objects+characters", "terrain only", "1x", "2x", "4x", "1x high camera", "1x GS parser" };
static const int pcopies[NPHASE] = { 1, 1, 1, 2, 4, 1, 1 };
typedef struct { uint64_t frame, cpu, kick, state, gif, flip, tawait, tasub, render, verts, mesh, cull, upb, upt, binds, tabytes,
                 eop, ept, etr, flushes, scenes, direct, xgk, nat, nfb, n; uint32_t chunks, peak, vram_tex, vram_peak, evict, free, kerr;
                 uint64_t pns[4]; } acc_t;
#ifdef DC_VU1_PROF
extern uint64_t dc_vu1_prof_ns[4];
void dc_vu1_prof_report(void);
#endif

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    const uint32_t *H = (const uint32_t *)stress_blob;
    if (H[0] != 0x31525453 || ((const uint32_t *)stress_bnd)[0] != 0x31444E42) { printf("VSTRESS: bad blob\n"); return 1; }
    ntex = H[3]; TX = (const tex_t *)(stress_blob + H[8]); LE = stress_blob + H[12];
    VX = (const vmcx_t *)(stress_blob + H[14]); nvx = H[15]; BN = (const bnd_t *)(stress_bnd + 8);
    dc_gs_pvr_init();
    static uint64_t gspriv[0x400];
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);   /* DISPLAY1 640 x 448 */
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    gspriv[0x70 >> 3] = 0; dc_gs_pvr_priv_write(0x12000070, gspriv);       /* DISPFB1 = FBP 0 */
    dc_vu1_init();
    if (vmc_open(&VMC, stress_vmc, (uint32_t)(stress_vmc_end - stress_vmc)) || VMC.h->nmesh != nvx ||
        ((const uint32_t *)stress_bnd)[1] != nvx) { printf("VSTRESS: corpus rejected\n"); return 1; }
    uint32_t tot = 0;
    for (int k = 0; k < NMOD; k++) {
        for (uint32_t i = 0; i < VMC.h->nmesh; i++)
            if (strstr(vmc_str(&VMC, VMC.m[i].model), mname[k])) { if (!mn[k]) m0[k] = i; mn[k]++; tot += VMC.m[i].nvert; }
        if (!mn[k]) { printf("VSTRESS: model %s missing\n", mname[k]); return 1; }
    }
    printf("VSTRESS: corpus %u meshes %u streams %u B, %u textures (%u B leaves), %u vertices per model set\n", (unsigned)VMC.h->nmesh,
           (unsigned)VMC.h->nstream, (unsigned)VMC.h->total, (unsigned)ntex, (unsigned)H[13], (unsigned)tot);
    float tn = 1.0f / tanf(27.5f * (float)M_PI / 180.0f);
    mat4 P = { { tn * 0.75f, 0, 0, 0, 0, tn, 0, 0, 0, 0, 0, 1, 0, 0, NEAR, 0 } };   /* clip z = near, w = depth */
    static acc_t A[NPHASE];
    uint64_t tprev = timer_ns_gettime64();
    for (uint32_t frame = 0; frame < NPHASE * PHASE_FRAMES; frame++) {
        int ph = frame / PHASE_FRAMES, fi = frame % PHASE_FRAMES;
        if (!((STRESS_PHASES >> ph) & 1)) { frame += PHASE_FRAMES - 1 - fi; continue; }
        stress_phase = ph * 1000 + fi;
        dc_vu1_ta_on = ph != 6;
        /* third person: Sonic at path angle a, eye 7 units behind and 2.5 up (a little outside), looking past him */
        float a = 0.3f + fi * 0.012f, eye[3], at[3], s[3];
        path_pt(a, R_RUN, 0, s);
        float tx = -sinf(a), tz = cosf(a), ox = cosf(a), oz = sinf(a);
        const float back = ph == 5 ? 30.0f : 7.0f, up = ph == 5 ? 25.0f : 2.5f;
        eye[0] = s[0] - back * tx + 1.5f * ox; eye[1] = s[1] + up; eye[2] = s[2] - back * tz + 1.5f * oz;
        at[0] = s[0] + 8.0f * tx - 1.0f * ox; at[1] = s[1] + 1.2f; at[2] = s[2] + 8.0f * tz - 1.0f * oz;
        V = lookat(eye, at); PV = P;
        f_verts = f_mesh = f_cull = f_up_bytes = f_up_tex = f_binds = 0; f_kick_ns = f_state_ns = 0;
        uint32_t d0 = dc_vu1_stats.ta_direct, x0 = dc_vu1_stats.xgkick, n0 = dc_vu1_stats.native, b0 = dc_vu1_stats.native_fallback;
#ifdef DC_VU1_PROF
        uint64_t p0[4]; memcpy(p0, dc_vu1_prof_ns, sizeof p0);
#endif
        uint64_t t0 = timer_ns_gettime64();
        frame_begin();
        draw_scene(a, pcopies[ph], ph != 0, ph != 1);
        ad_begin(); ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(PRMODECONT, 1); ad_end(); flush();
        uint64_t t1 = timer_ns_gettime64();
        dc_gs_pvr_flip();
        uint64_t t2 = timer_ns_gettime64();
        if (fi >= WARM) {
            acc_t *X = &A[ph];
            gs_pvr_vram_t vu; gs_pvr_vram_usage(&vu);
            pvr_stats_t st; pvr_get_stats(&st);
            X->frame += t2 - tprev; X->cpu += t1 - t0; X->kick += f_kick_ns; X->state += f_state_ns; X->gif += gs_pvr_stats.gif_ns;
            X->flip += t2 - t1; X->tawait += ta_last.wait_ns; X->tasub += ta_last.submit_ns; X->render += st.rnd_last_time;
            X->verts += f_verts; X->mesh += f_mesh; X->cull += f_cull; X->upb += f_up_bytes; X->upt += f_up_tex; X->binds += f_binds;
            X->tabytes += ta_last.bytes; X->eop += gs_pvr_stats.entries[0]; X->ept += gs_pvr_stats.entries[1]; X->etr += gs_pvr_stats.entries[2];
            X->flushes += ta_last.flushes; X->scenes += gs_pvr_stats.scenes;
            X->direct += dc_vu1_stats.ta_direct - d0; X->xgk += dc_vu1_stats.xgkick - x0; X->n++;
            X->nat += dc_vu1_stats.native - n0; X->nfb += dc_vu1_stats.native_fallback - b0;
            if (ta_last.chunks > X->chunks) X->chunks = ta_last.chunks;
            X->peak = ta_peak; X->vram_tex = vu.tex; X->vram_peak = vu.tex_peak; X->evict = vu.evictions; X->free = vu.free;
            X->kerr += f_kick_err;
#ifdef DC_VU1_PROF
            for (int k = 0; k < 4; k++) X->pns[k] += dc_vu1_prof_ns[k] - p0[k];
#endif
        }
        tprev = t2;
        if (fi == PHASE_FRAMES - 1) {
            acc_t *X = &A[ph]; uint64_t n = X->n ? X->n : 1;
            uint64_t fr = X->frame / n;
            printf("VSTRESS: phase %d %-18s frame %6lu us (%.1f fps) | cpu %6lu: VU1 kick %6lu, mesh state+tex %5lu, GS backend (in both) %6lu | "
                   "flip %5lu (TA wait %lu submit %lu) | PVR render %lu us | verts %lu (%lu k/s) meshes %lu culled %lu | "
                   "batches native %lu handed back %lu | packets direct %lu xgkick %lu | TA %lu B/frame, entries op %lu pt %lu tr %lu, pool peak %lu/%u chunks (batch max %lu), "
                   "flushes %.2f/frame, scenes %.2f | upload %lu B/frame (%lu tex), binds %lu | VRAM tex %lu (peak %lu) free %lu evict %lu | kick err %lu\n",
                   ph, pname[ph], (unsigned long)(fr / 1000), fr ? 1e9 / (double)fr : 0.0, (unsigned long)(X->cpu / n / 1000),
                   (unsigned long)(X->kick / n / 1000), (unsigned long)(X->state / n / 1000), (unsigned long)(X->gif / n / 1000),
                   (unsigned long)(X->flip / n / 1000), (unsigned long)(X->tawait / n / 1000), (unsigned long)(X->tasub / n / 1000),
                   (unsigned long)(X->render / n / 1000), (unsigned long)(X->verts / n),
                   (unsigned long)(fr ? X->verts / n * 1000000ull / fr : 0), (unsigned long)(X->mesh / n), (unsigned long)(X->cull / n),
                   (unsigned long)(X->nat / n), (unsigned long)(X->nfb / n), (unsigned long)(X->direct / n), (unsigned long)(X->xgk / n), (unsigned long)(X->tabytes / n),
                   (unsigned long)(X->eop / n), (unsigned long)(X->ept / n), (unsigned long)(X->etr / n), (unsigned long)X->peak,
                   (unsigned)TA_NCHUNKS, (unsigned long)X->chunks, (double)X->flushes / n, (double)X->scenes / n,
                   (unsigned long)(X->upb / n), (unsigned long)(X->upt / n), (unsigned long)(X->binds / n), (unsigned long)X->vram_tex,
                   (unsigned long)X->vram_peak, (unsigned long)X->free, (unsigned long)X->evict, (unsigned long)X->kerr);
#ifdef DC_VU1_PROF
            printf("VSTRESS: phase %d VU1 split: kernels %lu us (incl. direct TA), translated %lu, UNPACK %lu, GIF/TA %lu (per frame)\n", ph,
                   (unsigned long)(X->pns[0] / n / 1000), (unsigned long)(X->pns[1] / n / 1000), (unsigned long)(X->pns[2] / n / 1000),
                   (unsigned long)(X->pns[3] / n / 1000));
            dc_vu1_prof_report();
#endif
            dc_gs_pvr_report();
        }
    }
    printf("STRESS: done\n");
    for (;;) { frame_begin(); dc_gs_pvr_flip(); }
    return 0;
}
