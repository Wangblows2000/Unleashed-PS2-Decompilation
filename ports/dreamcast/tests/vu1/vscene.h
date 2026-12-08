/* The stg174 stress scene of tests/vu1/vstress.c: camera path, instance placement and the per-mesh bounding-sphere
 * cull, shared by vstress.c (SH-4, flycast) and meshrun -S (host: the same views through the reference interpreter,
 * the translation and the native kernels).  TEST ONLY.  The includer defines
 *     static void vs_mesh(uint32_t i, const mat4 *W);     corpus mesh i, instance model -> world W
 * and calls vs_models() once, then per frame vs_frame(ph, fi) and vs_draw(ph).  vs_mvp(i, W) = the VU MVP of mesh i
 * (PV * V * W * node), 0 when its bounding sphere is outside the view. */
#ifndef VSCENE_H
#define VSCENE_H
#include <math.h>
#include <string.h>
#include "vmc.h"

typedef struct { int32_t tex; uint32_t skinned; float w[16]; } vmcx_t;   /* s174_tex.bin side table: node world matrix */
typedef struct { float c[3], r; } bnd_t;                                /* s174_bnd.bin: bounding sphere (r < 0: none) */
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
static const vmcx_t *VX; static const bnd_t *BN;
static vmc_t VMC;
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
/* 1 and the VU MVP of mesh i in M (column layout) when its bounding sphere is in view */
static int vs_mvp(uint32_t i, const mat4 *W, mat4 *M) {
    mat4 Wn; memcpy(Wn.m, VX[i].w, 64);
    mat4 MW = mmul(W, &Wn), MV = mmul(&V, &MW);
    if (!sphere_vis(&MV, &BN[i])) return 0;
    *M = mmul(&PV, &MV);
    return 1;
}
static void vs_mesh(uint32_t i, const mat4 *W);
/* corpus mesh ranges per model (by name) */
enum { M_TERR, M_TERRA, M_BOSS, M_DRILL, M_ICE0, M_ICE1, M_RING, M_SRING, M_SHADOW, M_SONIC, M_EVIL, M_NPC, NMOD };
static const char *mname[NMOD] = { "stg174_o_S01", "stg174_a_S01", "EggDragoon_h", "edrn_Drill", "icewall_00", "icewall_01",
                                   "ring_h", "superring_05", "sonic_shadow", "/sonic.sno", "evilsonic.sno", "ptr_npc_boy01_h" };
static uint32_t m0[NMOD], mn[NMOD];
/* -1 (model k missing) or the vertices of one model set */
static int vs_models(uint32_t *tot) {
    *tot = 0;
    for (int k = 0; k < NMOD; k++) {
        for (uint32_t i = 0; i < VMC.h->nmesh; i++)
            if (strstr(vmc_str(&VMC, VMC.m[i].model), mname[k])) { if (!mn[k]) m0[k] = i; mn[k]++; *tot += VMC.m[i].nvert; }
        if (!mn[k]) return -1 - k;
    }
    return 0;
}
static void draw_model(int k, const mat4 *W) { for (uint32_t j = 0; j < mn[k]; j++) vs_mesh(m0[k] + j, W); }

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

/* phases (PHASE_FRAMES frames each, same camera path): 0 objects + characters (no terrain), 1 terrain only, 2 1x, 3 2x,
 * 4 4x, 5 1x from a high camera (30 back, 25 up: fewer terrain triangles cross the guard band), 6 1x GS parser */
enum { NPHASE = 7 };
static const char *pname[NPHASE] = { "objects+characters", "terrain only", "1x", "2x", "4x", "1x high camera", "1x GS parser" };
static const int pcopies[NPHASE] = { 1, 1, 1, 2, 4, 1, 1 };
static float vs_a;                       /* path angle of the frame */
/* camera of frame fi of phase ph: V, PV */
static void vs_frame(int ph, int fi) {
    const float tn = 1.0f / tanf(27.5f * (float)M_PI / 180.0f);
    const mat4 P = { { tn * 0.75f, 0, 0, 0, 0, tn, 0, 0, 0, 0, 0, 1, 0, 0, NEAR, 0 } };   /* clip z = near, w = depth */
    /* third person: Sonic at path angle a, eye 7 units behind and 2.5 up (a little outside), looking past him */
    float a = 0.3f + fi * 0.012f, eye[3], at[3], s[3];
    path_pt(a, R_RUN, 0, s);
    float tx = -sinf(a), tz = cosf(a), ox = cosf(a), oz = sinf(a);
    const float back = ph == 5 ? 30.0f : 7.0f, up = ph == 5 ? 25.0f : 2.5f;
    eye[0] = s[0] - back * tx + 1.5f * ox; eye[1] = s[1] + up; eye[2] = s[2] - back * tz + 1.5f * oz;
    at[0] = s[0] + 8.0f * tx - 1.0f * ox; at[1] = s[1] + 1.2f; at[2] = s[2] + 8.0f * tz - 1.0f * oz;
    V = lookat(eye, at); PV = P; vs_a = a;
}
static void vs_draw(int ph) { draw_scene(vs_a, pcopies[ph], ph != 0, ph != 1); }
#endif
