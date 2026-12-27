/* Which meshes of the course lie wholly behind it (dc_occl.h has the rule; docs/VU1.md "Occlusion").
 *
 * Build time: the converter joins the triangles of a solid mesh into patches and keeps the largest behind its packet.  Bind: what is needed to choose among them is
 * noted in a small table (the model files are demand-paged).  A picture:
 *   1. A chip that draws its solid pass looks at its own faces: the OC_FACES that cover most of the picture are noted for the next one (dc_occl_chip, oc_look).  One
 *      chip in four has its turn; what the others brought stays.
 *   2. The first chip of the next picture draws the noted ones into dc_occl_buf, with THIS picture's camera and matrices, and only those of chips that this very
 *      list is going to draw and that pass the game's own tests now (oc_begin).  The old camera only chose them.
 *   3. dc_meshcull.c asks for each mesh set it would draw, by the box the converter stored, before anything of the set is prepared.
 * Only chips' mesh sets are tested, in the view and projection the cells were made with.  A face that is itself hidden still counts: what hides it hides more.
 * When the sets left out in OC_POOR pictures running were not worth the test, it rests for OC_REST pictures. */
#include <string.h>
#include "dc_occl.h"
#include "../pvr/dc_stats.h"

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define OC_VIEW 0x0087C1E0u

#define OC_FACES 12u
#define OC_LOOKS 320u      /* faces of all models */
#define OC_MODELS 96u
/* us, from the cost tables of c18 and c19 (docs/PERF_LEDGER.md): the test costs OC_COST a picture; a mesh set drawn: OC_SET + OC_QW per 16 qwords of its packet */
#define OC_COST 400u
#define OC_SET 100u
#define OC_QW 5u
#define OC_POOR 4u
#define OC_REST 30u
#define OC_TURN(c) (((c) >> 6 ^ (c) >> 9) & 3u)

uint16_t dc_occl_buf[OC_H][OC_W] __attribute__((aligned(32)));
struct dc_occl_cam dc_occl_cam;
uint32_t dc_occl_live;
extern uint32_t dc_nncull_pic, dc_nncull_chip;

/* ---- the faces of the models in memory ---- */
static struct oc_lk { uint32_t at; uint16_t area, two; int16_t nrm[3], mid[3]; int8_t axis[3], pad; uint16_t ha, hb; } oc_lk[OC_LOOKS];   /* at: the face in the model file */
static struct { uint32_t obj; uint16_t at, n; float s[4]; } oc_mod[OC_MODELS];   /* its n faces from oc_lk[at]; s: the object's sphere */
static uint32_t oc_nmod, oc_used;
static struct { uint32_t chip, obj, at; float look; } oc_next[OC_FACES];   /* chosen for the next picture, best first */
static uint32_t oc_nnext;

struct dc_occl_stats { uint32_t pics, rests, faces, cells, hid, hidqw, full; } dc_occl_st;

static int oc_find(uint32_t obj) {
    for (uint32_t i = 0; i < oc_nmod; i++) if (oc_mod[i].obj == obj) return (int)i;
    return -1;
}
void dc_occl_purge(uint32_t from, uint32_t size) {
    uint32_t n = 0, to = 0;
    for (uint32_t i = 0; i < oc_nmod; i++) {
        if (oc_mod[i].obj - from < size) continue;
        if (to != oc_mod[i].at) memmove(oc_lk + to, oc_lk + oc_mod[i].at, oc_mod[i].n * sizeof oc_lk[0]);
        oc_mod[n] = oc_mod[i]; oc_mod[n].at = (uint16_t)to;
        to += oc_mod[n++].n;
    }
    oc_nmod = n; oc_used = to; n = 0;
    for (uint32_t i = 0; i < oc_nnext; i++) if (oc_next[i].at - from >= size && oc_next[i].obj - from >= size) oc_next[n++] = oc_next[i];
    oc_nnext = n;
}
void dc_occl_bind(uint32_t obj) {
    if (oc_nmod == OC_MODELS || oc_find(obj) >= 0) return;
    const uint32_t first = oc_used;
    for (uint32_t n = W(obj + 0x38), sub = W(obj + 0x3C); n; n--, sub += 0x14) {
        if (W(sub) != 0x101u) continue;
        for (uint32_t k = W(sub + 4), ms = W(sub + 8); k; k--, ms += 0x24) {
            const uint32_t ve = W(obj + 0x1C) + (W(ms + 0x1C) << 3);
            if (W(ve) & 0x00FF0000u) continue;
            const uint32_t vl = W(ve + 4);
            uint32_t nf = W(vl + 0xC), p = W(vl + 8) + (W(vl + 4) << 4);
            for (uint32_t i = first; nf && i < oc_used; i++) if (oc_lk[i].at == p) nf = 0;   /* the list of another mesh set, too */
            for (; nf; nf--) {
                const oc_face_t *const f = (const oc_face_t *)(uintptr_t)p;
                if (oc_used == OC_LOOKS) { DC_STAT(dc_occl_st.full++); goto out; }
                struct oc_lk *const l = &oc_lk[oc_used++];
                l->at = p; l->area = f->area; l->two = f->two; l->ha = f->ha; l->hb = f->hb;
                for (int j = 0; j < 3; j++) { l->nrm[j] = f->nrm[j]; l->mid[j] = f->mid[j]; l->axis[j] = f->axis[j]; }
                p += OC_FSIZE(f->n);
            }
        }
    }
out:
    if (oc_used == first) return;
    memcpy(oc_mod[oc_nmod].s, (const void *)(uintptr_t)obj, 16);
    oc_mod[oc_nmod].obj = obj; oc_mod[oc_nmod].at = (uint16_t)first; oc_mod[oc_nmod++].n = (uint16_t)(oc_used - first);
}

/* ---- the cells ---- */
static inline int oc_fl(float x) { const int i = (int)x; return i - (x < (float)i); }
static inline float oc_abs(float x) { return __builtin_fabsf(x); }

/* Which cells the face covers whole: those no edge of its outlines runs through and round whose middle they go once, by crossings counted along the row (up +1,
 * down -1, two bits a cell: 1 = one of its triangles that look at the eye is there; -1 = one that looks away, drawn only when seen from both sides).  Bit
 * 31 - x % 32 of word x / 32.  Each cell gets the farthest point of a plane behind the whole patch. */
static inline __attribute__((always_inline)) uint32_t oc_from(int x, int w) {   /* cells x and on, word w */
    x -= 32 * w;
    return x <= 0 ? 0xFFFFFFFFu : x >= 32 ? 0u : 0xFFFFFFFFu >> x;
}
static inline __attribute__((always_inline)) int oc_col(float x) { return !(x > 0.0f) ? 0 : x >= (float)OC_W ? OC_W : (int)x; }

int dc_occl_face(const float *m, const float *s, const oc_face_t *f) {
    const float k = 1.0f / 32767.0f, a = (float)f->nrm[0] * k, b = (float)f->nrm[1] * k, c = (float)f->nrm[2] * k;
    const float nx = m[0] * a + m[4] * b + m[8] * c, ny = m[1] * a + m[5] * b + m[9] * c, nz = m[2] * a + m[6] * b + m[10] * c;
    /* the plane behind the patch: its lower bound when the eye is above that, else the upper one */
    const float cd = nx * m[12] + ny * m[13] + nz * m[14] + a * s[0] + b * s[1] + c * s[2];   /* the sphere's centre along the normal, from the eye */
    float D = cd + (float)f->lo * (1.0f / 32.0f), X[2 * OC_CORNERS], Y[2 * OC_CORNERS], Q[2 * OC_CORNERS], y0 = 1e9f, y1 = -1e9f;
    const float D1 = cd + (float)f->hi * (1.0f / 32.0f);
    const uint32_t away = D < 0.0f ? 0 : 0xFFFFFFFFu;
    if (away && !f->two) return 0;
    const float near = away ? D : D1;                /* the other bound */
    D = away ? D1 + OC_BACK : D - OC_BACK;
    uint8_t len[OC_LOOPS];
    const int16_t *v = f->c;
    int n = 0, clip = 0;
    for (int l = 0; l < OC_LOOPS; l++) {   /* corners -> cells, cut at OC_NEAR */
        const int first = n;
        float px = 0, py = 0, pw = 0, fx = 0, fy = 0, fw = 0;
        for (int i = 0; i <= f->len[l] && f->len[l]; i++) {
            float x, y, w;
            if (i < f->len[l]) {
                const float ox = s[0] + (float)v[0] * (1.0f / 32.0f), oy = s[1] + (float)v[1] * (1.0f / 32.0f), oz = s[2] + (float)v[2] * (1.0f / 32.0f);
                v += 3;
                x = m[0] * ox + m[4] * oy + m[8] * oz + m[12]; y = m[1] * ox + m[5] * oy + m[9] * oz + m[13]; w = -(m[2] * ox + m[6] * oy + m[10] * oz + m[14]);
            } else { x = fx; y = fy; w = fw; }
            if (!i) { fx = x; fy = y; fw = w; }
            else {
                if ((w >= OC_NEAR) != (pw >= OC_NEAR)) {
                    const float t = (OC_NEAR - pw) / (w - pw), q = 1.0f / OC_NEAR;
                    clip = 1; Q[n] = q;
                    X[n] = dc_occl_cam.ox + dc_occl_cam.kx * (px + t * (x - px)) * q; Y[n++] = dc_occl_cam.oy + dc_occl_cam.ky * (py + t * (y - py)) * q;
                }
                if (w >= OC_NEAR) { const float q = 1.0f / w; Q[n] = q; X[n] = dc_occl_cam.ox + dc_occl_cam.kx * x * q; Y[n++] = dc_occl_cam.oy + dc_occl_cam.ky * y * q; }
            }
            px = x; py = y; pw = w;
        }
        len[l] = (uint8_t)(n - first);
    }
    for (int i = 0; i < n; i++) { if (Y[i] < y0) y0 = Y[i]; if (Y[i] > y1) y1 = Y[i]; }
    if (!(y1 > 0.0f && y0 < (float)OC_H)) return 0;
    const int r0 = y0 <= 0.0f ? 0 : (int)y0, r1 = y1 >= (float)OC_H ? OC_H : (int)y1 + 1;
    uint32_t in[OC_H][2], in2[OC_H][2], cut[OC_H][2];
    memset(in[r0], 0, (uint32_t)(r1 - r0) * 8u); memset(in2[r0], 0, (uint32_t)(r1 - r0) * 8u); memset(cut[r0], 0, (uint32_t)(r1 - r0) * 8u);
    for (int l = 0, at = 0; l < OC_LOOPS; at += len[l++]) for (int i = 0; i < len[l]; i++) {
        int p = at + i, q = at + (i + 1 == len[l] ? 0 : i + 1);
        uint32_t up = 0;
        if (Y[p] > Y[q]) { const int t = p; p = q; q = t; up = 0xFFFFFFFFu; }
        const float ya = Y[p], yb = Y[q], E = OC_E + dc_occl_cam.kx * (Q[p] > Q[q] ? Q[p] : Q[q]) * (1.0f / 32.0f);   /* the corners are rounded */
        if (yb < -E || ya >= (float)OC_H + E) continue;
        int e = oc_fl(ya - E), e1 = yb + E >= (float)OC_H ? OC_H : (int)(yb + E) + 1;
        if (e < 0) e = 0;
        const float lo = X[p] < X[q] ? X[p] : X[q], hi = X[p] < X[q] ? X[q] : X[p], dy = yb - ya, sl = dy > 1e-3f ? (X[q] - X[p]) / dy : 0.0f, hs = (0.5f + E) * oc_abs(sl) + E;
        float x = X[p] + ((float)e + 0.5f - ya) * sl;            /* the edge at the row's middle */
        for (; e < e1; e++, x += sl) {
            float xa = lo - E, xb = hi + E;
            if (dy > 1e-3f) { if (x - hs > xa) xa = x - hs; if (x + hs < xb) xb = x + hs; }
            const int ca = oc_col(xa), cb = xb < 0.0f ? 0 : xb >= (float)OC_W ? OC_W : (int)xb + 1;
            cut[e][0] |= oc_from(ca, 0) & ~oc_from(cb, 0); cut[e][1] |= oc_from(ca, 1) & ~oc_from(cb, 1);
            const float yc = (float)e + 0.5f;
            if (ya <= yc && yc < yb) {
                const int co = oc_col((x > lo ? x < hi ? x : hi : lo) + 0.5f);
                for (int k2 = 0; k2 < 2; k2++) { const uint32_t t = oc_from(co, k2); in2[e][k2] ^= t & (in[e][k2] ^ up); in[e][k2] ^= t; }
            }
        }
    }
    const float g = OC_Z / D, gx = nx * g / dc_occl_cam.kx, gy = ny * g / dc_occl_cam.ky;   /* the plane: OC_Z / w over the cells */
    const float g0 = -nz * g - gx * dc_occl_cam.ox - gy * dc_occl_cam.oy - (oc_abs(gx) + oc_abs(gy)) * 0.5f - 2.0f;
    /* cut: the patch meets the near plane in a curve of its own, not in the straight line the outline got; the two lie between its bounds there, and so do the
     * cells that may differ */
    const float top = clip ? OC_Z * near / D - oc_abs(gx) - oc_abs(gy) - 2.0f : 65535.0f;
    int done = 0;
    for (int y = r0; y < r1; y++) for (int w = 0; w < OC_W / 32; w++) {
        uint32_t bits = in[y][w] & ~(in2[y][w] ^ away) & ~cut[y][w];
        if (!bits) continue;
        float z = g0 + ((float)y + 0.5f) * gy + ((float)(32 * w) + 0.5f) * gx;
        for (uint16_t *d = &dc_occl_buf[y][32 * w]; bits; bits <<= 1, d++, z += gx) {
            if ((int32_t)bits >= 0 || !(z < top)) continue;
            const int t = (int)z;
            done++;
            if (t > *d) *d = (uint16_t)t;
        }
    }
    return done;
}

__attribute__((noinline)) int dc_occl_box(float x, float y, float z, float e[3][3]) {
    const float w = -z, wn = w - oc_abs(e[0][2]) - oc_abs(e[1][2]) - oc_abs(e[2][2]) - OC_BACK;
    if (!(wn > OC_NEAR)) return 0;
    const int d0 = (int)(OC_Z / wn) + 1;
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    for (int i = 0; i < 8; i++) {
        float a = x, b = y, c = w;
        for (int k = 0; k < 3; k++) if (i >> k & 1) { a += e[k][0]; b += e[k][1]; c -= e[k][2]; } else { a -= e[k][0]; b -= e[k][1]; c += e[k][2]; }
        const float q = 1.0f / c;
        a = dc_occl_cam.ox + dc_occl_cam.kx * a * q; b = dc_occl_cam.oy + dc_occl_cam.ky * b * q;
        if (a < x0) x0 = a;
        if (a > x1) x1 = a;
        if (b < y0) y0 = b;
        if (b > y1) y1 = b;
    }
    x0 -= OC_E; y0 -= OC_E; x1 += OC_E; y1 += OC_E;
    if (!(x1 > 0.0f && y1 > 0.0f && x0 < (float)OC_W && y0 < (float)OC_H)) return 0;   /* beside the picture: the view test's */
    const int a = x0 <= 0.0f ? 0 : (int)x0, b = x1 >= (float)OC_W ? OC_W : (int)x1 + 1, c = y0 <= 0.0f ? 0 : (int)y0, d = y1 >= (float)OC_H ? OC_H : (int)y1 + 1;
    for (int i = c; i < d; i++) for (int j = a; j < b; j++) if (dc_occl_buf[i][j] <= d0) return 0;
    return 1;
}

/* ---- a picture ---- */
static uint32_t oc_pic, oc_proj, oc_view[16];   /* dc_occl_buf: made in picture oc_pic for this projection (0: none) and view */
static uint32_t oc_gain, oc_poor, oc_rest;
uint32_t func_005184C0(uint32_t d, uint32_t a, uint32_t b), func_005169E0(uint32_t obj, uint32_t m), func_005160C0(uint32_t c, uint32_t m, float r);
#ifdef __sh__
#define OC_AUTO
#else
#define OC_AUTO static   /* host test: an address below 4 GB */
#endif

void dc_occl_hid(uint32_t qwc) {
    oc_gain += OC_SET + (qwc * OC_QW >> 4);
    DC_STAT(dc_occl_st.hid++; dc_occl_st.hidqw += qwc);
}

/* a chip whose faces may cover: rigid, one matrix, no block that comes and goes (its materials fade), no sky; its model is obj */
static inline int oc_plain(uint32_t c, uint32_t obj) {
    return !(W(c + 0x24) & 3u) && (int32_t)W(c + 0x40) < 0 && B(c + 0x2A) != 1 && W(c + 0x194) && B(c + 0x28) && W(W(c + 0x68) + 4) == obj;
}

/* does the matrix only turn (or mirror) and move?  The plane of a patch is right only then */
static inline int oc_unit(const float *m) {
    for (int i = 0; i < 12; i += 4) if (!(oc_abs(m[i] * m[i] + m[i + 1] * m[i + 1] + m[i + 2] * m[i + 2] - 1.0f) < 2e-3f)) return 0;
    return 1;
}

/* the first chip of a picture: the cells from the faces chosen in the last one */
static __attribute__((noinline)) void oc_begin(void) {
    float p[6];
    const uint32_t n = oc_nnext, had = oc_proj;
    oc_pic = dc_nncull_pic; oc_proj = 0;
    if (had) {   /* was the last picture's test worth it? */
        if (oc_gain >= OC_COST) oc_poor = 0;
        else if (++oc_poor > OC_POOR) { oc_poor = OC_POOR; oc_rest = OC_REST; DC_STAT(dc_occl_st.rests++); }
        oc_gain = 0;
    }
    if (oc_rest && --oc_rest) return;          /* in its last 4 pictures the chips look for faces again */
    if (!n) return;
    const uint32_t proj = dc_mc_proj(p);
    if (!proj) return;
    uint32_t own[OC_FACES], done = 0, cells = 0, drawn = 0;
    for (uint32_t i = 0; i < n; i++) own[i] = oc_next[i].chip;
    const uint32_t come = dc_disp_coming(own, n);
    if (!come) return;
    for (int i = 0; i < 16; i++) oc_view[i] = W(OC_VIEW + 4u * (uint32_t)i);
    const float sx = (float)OC_W / (p[3] - p[2]), sy = (float)OC_H / (p[5] - p[4]);
    dc_occl_cam.kx = p[0] * sx; dc_occl_cam.ox = -p[2] * sx; dc_occl_cam.ky = p[1] * sy; dc_occl_cam.oy = -p[4] * sy;
    const uint32_t outer = dc_nncull_chip;
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t c = own[i], obj = oc_next[i].obj;
        if (!(come >> i & 1) || (done >> i & 1)) continue;
        for (uint32_t j = i; j < n; j++) if (own[j] == c) done |= 1u << j;
        const int k = oc_find(obj);
        if (k < 0 || !oc_plain(c, obj)) continue;
        /* does the game draw it now?  the tests of dc_chipdraw.c cd_draw and 0xD9580, the draw distance among them */
        OC_AUTO float m[16] __attribute__((aligned(16)));
        const uint32_t ma = (uint32_t)(uintptr_t)m;
        func_005184C0(ma, OC_VIEW, c + 0x120);
        if (!oc_unit(m)) continue;
        dc_nncull_chip = c;
        const uint32_t out = (W(c + 0x4C) != 8 && func_005160C0(c + 0x160, OC_VIEW, oc_mod[k].s[3]) == 0x10) || func_005169E0(obj, ma) == 1;
        dc_nncull_chip = outer;
        if (out) continue;
        for (uint32_t j = i; j < n; j++) {
            if (own[j] != c || oc_next[j].obj != obj) continue;
            const oc_face_t *const f = (const oc_face_t *)(uintptr_t)oc_next[j].at;
            if (!drawn++) memset(dc_occl_buf, 0, sizeof dc_occl_buf);
            cells += (uint32_t)dc_occl_face(m, oc_mod[k].s, f);
        }
    }
    DC_STAT(dc_occl_st.pics++; dc_occl_st.faces += drawn; dc_occl_st.cells += cells);
    if (cells) oc_proj = proj;
}

/* the faces of a chip that is drawn: those that cover most are the next picture's.  Only a choice: area x cosine / distance^2, all squared, at the point of the
 * face's rectangle nearest to where the camera looks */
static void oc_look(uint32_t c, uint32_t obj, int k) {
    OC_AUTO float m[16] __attribute__((aligned(16)));
    func_005184C0((uint32_t)(uintptr_t)m, OC_VIEW, c + 0x120);
    /* the eye from the sphere's centre, in object space (the matrix turns and moves) */
    const float *const s = oc_mod[k].s, u = 1.0f / 32.0f;
    const float ex = -(m[0] * m[12] + m[1] * m[13] + m[2] * m[14]) - s[0], ey = -(m[4] * m[12] + m[5] * m[13] + m[6] * m[14]) - s[1], ez = -(m[8] * m[12] + m[9] * m[13] + m[10] * m[14]) - s[2];
    for (const struct oc_lk *l = oc_lk + oc_mod[k].at, *const end = l + oc_mod[k].n; l < end; l++) {
        const float nx = (float)l->nrm[0] * (1.0f / 32767.0f), ny = (float)l->nrm[1] * (1.0f / 32767.0f), nz = (float)l->nrm[2] * (1.0f / 32767.0f);
        const float ax = (float)l->axis[0] * (1.0f / 127.0f), ay = (float)l->axis[1] * (1.0f / 127.0f), az = (float)l->axis[2] * (1.0f / 127.0f);
        float x = (float)l->mid[0] * u - ex, y = (float)l->mid[1] * u - ey, z = (float)l->mid[2] * u - ez;   /* eye -> middle */
        const float co = x * nx + y * ny + z * nz;
        if (co >= 0.0f && !l->two) continue;
        const float r = __builtin_sqrtf(x * x + y * y + z * z), tx = -m[2] * r - x, ty = -m[6] * r - y, tz = -m[10] * r - z;
        const float bx = ny * az - nz * ay, by = nz * ax - nx * az, bz = nx * ay - ny * ax, ha = (float)l->ha * u, hb = (float)l->hb * u;
        float p = tx * ax + ty * ay + tz * az, q = tx * bx + ty * by + tz * bz;
        if (p > ha) p = ha;
        if (p < -ha) p = -ha;
        if (q > hb) q = hb;
        if (q < -hb) q = -hb;
        x += p * ax + q * bx; y += p * ay + q * by; z += p * az + q * bz;
        if (!(x * m[2] + y * m[6] + z * m[10] < 0.0f)) continue;   /* behind the eye */
        const float d = x * x + y * y + z * z + 1.0f;
        float a = (float)l->area * 8.0f;
        if (a > 1.5f * d) a = 1.5f * d;
        a *= co;
        const float look = a * a / (d * d * d);
        uint32_t i = oc_nnext;
        if (i == OC_FACES) { if (!(look > oc_next[OC_FACES - 1].look)) continue; i--; } else oc_nnext++;
        for (; i && look > oc_next[i - 1].look; i--) oc_next[i] = oc_next[i - 1];
        oc_next[i].chip = c; oc_next[i].obj = obj; oc_next[i].at = l->at; oc_next[i].look = look;
    }
}

void dc_occl_chip(uint32_t c, uint32_t opaque) {
    dc_occl_live = 0;
    if (!c || !oc_nmod) return;
    if (oc_pic != dc_nncull_pic) {
        if (!opaque) return;
        oc_begin();
        uint32_t n = 0;                            /* those whose chips have their turn now go */
        for (uint32_t i = 0; i < oc_nnext; i++) if (OC_TURN(oc_next[i].chip) != (oc_pic & 3u)) oc_next[n++] = oc_next[i];
        oc_nnext = oc_rest > 4 ? 0 : n;
    }
    if (oc_rest > 4) return;
    if (opaque && OC_TURN(c) == (oc_pic & 3u)) {
        const uint32_t obj = W(W(c + 0x68) + 4);
        const int k = oc_find(obj);
        if (k >= 0 && oc_plain(c, obj)) oc_look(c, obj, k);
    }
    if (!oc_proj) return;
    uint32_t d = 0;
    for (int i = 0; i < 16; i++) d |= oc_view[i] ^ W(OC_VIEW + 4u * (uint32_t)i);
    if (!d) dc_occl_live = oc_proj;
}

#ifndef DC_NOSTATS
#include <stdio.h>
void dc_occl_report(void) {
    const struct dc_occl_stats *s = &dc_occl_st;
    printf("occl: %lu pictures tested, %lu faces, %lu cells, %lu mesh sets hidden (%lu qw), %lu rests; %lu models %lu faces, %lu models without room\n",
           (unsigned long)s->pics, (unsigned long)s->faces, (unsigned long)s->cells, (unsigned long)s->hid, (unsigned long)s->hidqw, (unsigned long)s->rests,
           (unsigned long)oc_nmod, (unsigned long)oc_used, (unsigned long)s->full);
}
#endif
