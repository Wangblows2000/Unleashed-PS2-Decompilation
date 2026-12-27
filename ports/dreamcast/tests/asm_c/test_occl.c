/* Host check of src/platform/dc_occl.c: random places with flat walls, stars and holes among them (chips with faces behind their packets), a picture that chooses faces, then one with another
 * camera and with chips hidden, moved, replaced or turned off in between.  Every box the test calls hidden is looked at along rays from the eye: at each one that
 * meets the box a wall that is really drawn must be nearer.  Then the rest after pictures that were not worth it, and the emptied pool. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
#include "dc_occl.h"

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define F(a) (*(volatile float *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define VIEW 0x0087C1E0u
#define CHIPS 24
#define CHIP(i) (0x01000000u + 0x200u * (uint32_t)(i))
#define FILE_(i) (0x01100000u + 0x4000u * (uint32_t)(i))
#define OBJ(i) (FILE_(i) + 0x40u)
uint32_t dc_nncull_pic, dc_nncull_chip;
static float PJ[6]; static uint32_t pj_n = 1;
static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static double U(double a, double b) { return a + (b - a) * (rnd() % 100003) / 100002.0; }
static int fails;
#define FAIL(...) do { if (fails++ < 5) { printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

uint32_t func_005184C0(uint32_t d, uint32_t a, uint32_t b) {   /* d = a b, column major */
    float r[16];
    for (int c = 0; c < 4; c++) for (int i = 0; i < 4; i++) { float s = 0; for (int k = 0; k < 4; k++) s += F(a + 4 * (4 * k + i)) * F(b + 4 * (4 * c + k)); r[4 * c + i] = s; }
    memcpy((void *)(uintptr_t)d, r, 64); return 0;
}
static int out1[CHIPS], out2[CHIPS], coming[CHIPS];
uint32_t func_005169E0(uint32_t obj, uint32_t m) {
    (void)m;
    for (int i = 0; i < CHIPS; i++) if (dc_nncull_chip == CHIP(i)) return out1[i] && W(W(CHIP(i) + 0x68) + 4) == obj;
    return 1;
}
uint32_t func_005160C0(uint32_t c, uint32_t m, float r) {
    (void)m; (void)r;
    for (int i = 0; i < CHIPS; i++) if (c == CHIP(i) + 0x160) return out2[i] ? 0x10 : 0;
    return 0x10;
}
uint32_t dc_mc_proj(float *p) { memcpy(p, PJ, sizeof PJ); return pj_n; }
uint32_t dc_disp_coming(const uint32_t *own, uint32_t n) {
    uint32_t r = 0;
    for (uint32_t k = 0; k < n; k++) for (int i = 0; i < CHIPS; i++) if (own[k] == CHIP(i) && coming[i]) r |= 1u << k;
    return r;
}

typedef struct { double c[21][3], n[3], r; int k, ko, nt, two; uint8_t t[24][3]; } wall;   /* object space: ko corners round it, then as many round a hole or one in the middle; triangles; r: radius about c[20] */
static wall wl[CHIPS][4]; static int nw[CHIPS];
static double sph[CHIPS][4];
static void cross(const double *a, const double *b, double *r) { r[0] = a[1] * b[2] - a[2] * b[1]; r[1] = a[2] * b[0] - a[0] * b[2]; r[2] = a[0] * b[1] - a[1] * b[0]; }
static double dot(const double *a, const double *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
static void unit(double *a) { const double l = sqrt(dot(a, a)); for (int i = 0; i < 3; i++) a[i] /= l; }
static void rotation(double r[3][3], double yaw, double pitch) {   /* columns: the axes */
    const double cy = cos(yaw), sy = sin(yaw), cp = cos(pitch), sp = sin(pitch);
    const double m[3][3] = { { cy, sy * sp, sy * cp }, { 0, cp, -sp }, { -sy, cy * sp, cy * cp } };
    memcpy(r, m, sizeof m);
}
static void put(uint32_t a, double r[3][3], const double *t) {
    for (int c = 0; c < 3; c++) for (int i = 0; i < 4; i++) F(a + 4 * (4 * c + i)) = i < 3 ? (float)r[i][c] : 0;
    for (int i = 0; i < 3; i++) F(a + 48 + 4 * i) = (float)t[i];
    F(a + 60) = 1;
}
static void model(int f) {   /* a model file: one solid mesh set, its walls behind the packet */
    const uint32_t o = OBJ(f), sub = o + 0x100, ms = o + 0x120, ve = o + 0x160, vl = o + 0x180, pk = o + 0x200;
    memset((void *)(uintptr_t)FILE_(f), 0, 0x4000);
    for (int i = 0; i < 3; i++) { sph[f][i] = U(-300, 300); F(o + 4 * i) = (float)sph[f][i]; sph[f][i] = F(o + 4 * i); }
    F(o + 12) = 200; W(o + 0x38) = 1; W(o + 0x3C) = sub; W(sub) = 0x101; W(sub + 4) = 1; W(sub + 8) = ms; W(o + 0x1C) = ve; W(ve + 4) = vl;
    W(vl + 4) = 4; W(vl + 8) = pk;
    nw[f] = 1 + (int)(rnd() % 4);
    W(vl + 0xC) = (uint32_t)nw[f];
    uint32_t p = pk + 64;
    for (int q = 0; q < nw[f]; q++) {
        wall *w = &wl[f][q]; double a[3], b[3], c[3];
        const int hole = rnd() % 3 == 0, ko = w->ko = 3 + (int)(rnd() % 8), star = ko > 5 && rnd() % 2;
        w->k = hole ? 2 * ko : ko; w->two = rnd() % 4 == 0; w->nt = 0;
        for (int i = 0; i < 3; i++) { w->n[i] = U(-1, 1); a[i] = U(-1, 1); c[i] = sph[f][i] + U(-60, 60); }
        if (rnd() % 2) w->n[1] = 0;
        unit(w->n); cross(w->n, a, b); unit(b); cross(b, w->n, a);   /* a x b = n */
        const double R = U(8, 120), S = R * U(0.2, 1), ph = U(0, 6.28), th = rnd() % 2 ? 0 : S * (rnd() % 3 ? U(0, 0.3) : U(0.3, 1.5));   /* th: not flat */
        for (int i = 0; i <= 2 * ko; i++) {
            const double t = ph + 6.283185307 * i / ko, z = i == 2 * ko ? 0 : (i >= ko ? 0.25 : 1) * (star && i % ko & 1 ? 0.6 : 1), h = U(-th, th);
            for (int j = 0; j < 3; j++) w->c[i][j] = c[j] + a[j] * R * z * cos(t) + b[j] * S * z * sin(t) + w->n[j] * h;
        }
        for (int i = 0; i < ko; i++) {
            const int i1 = (i + 1) % ko;
            w->t[w->nt][0] = (uint8_t)i; w->t[w->nt][1] = (uint8_t)i1; w->t[w->nt++][2] = (uint8_t)(hole ? ko + i1 : 2 * ko);
            if (hole) { w->t[w->nt][0] = (uint8_t)i; w->t[w->nt][1] = (uint8_t)(ko + i1); w->t[w->nt++][2] = (uint8_t)(ko + i); }
        }
        oc_face_t h = { 0 }; int16_t v[60]; double lo = 1e9, hi = -1e9;
        w->r = 0;
        for (int i = 0; i <= 2 * ko; i++) {
            double d[3], o = 0, l;
            for (int j = 0; j < 3; j++) { d[j] = w->c[i][j] - c[j]; o += w->n[j] * (w->c[i][j] - sph[f][j]); }
            l = sqrt(dot(d, d)); if (l > w->r) w->r = l;
            if (o < lo) lo = o;
            if (o > hi) hi = o;
        }
        for (int i = 0; i < w->k; i++) for (int j = 0; j < 3; j++) v[3 * i + j] = (int16_t)lrint((w->c[i < ko ? i : 3 * ko - 1 - i][j] - sph[f][j]) * 32);   /* a hole the other way round */
        if (ko != 10) memcpy(w->c[20], c, sizeof c);
        w->r += th;
        h.area = (uint16_t)(R * S / 4); h.n = (uint8_t)w->k; h.two = (uint8_t)w->two; h.len[0] = (uint8_t)ko; h.len[1] = (uint8_t)(w->k - ko);
        h.lo = (int16_t)(floor(lo * 32) - 1); h.hi = (int16_t)(ceil(hi * 32) + 1); h.ha = (uint16_t)(R * 32); h.hb = (uint16_t)(S * 32);
        for (int j = 0; j < 3; j++) { h.nrm[j] = (int16_t)lrint(w->n[j] * 32767); h.mid[j] = (int16_t)lrint((c[j] - sph[f][j]) * 32); h.axis[j] = (int8_t)lrint(a[j] * 127); }
        memcpy((void *)(uintptr_t)p, &h, 32); memcpy((void *)(uintptr_t)(p + 32), v, 6u * (unsigned)w->k);
        p += OC_FSIZE(w->k);
    }
}
static double CR[CHIPS][3][3], CT[CHIPS][3], VR[3][3], VT[3];
static int mir[CHIPS];   /* mirrored: the triangles that run left round on the screen are the others */
static void bend(int i, double s, int axis) {   /* another matrix: one axis longer, or mirrored */
    double r[3][3];
    memcpy(r, CR[i], sizeof r);
    for (int j = 0; j < 3; j++) r[j][axis] *= s;
    put(CHIP(i) + 0x120, r, CT[i]);
    if (s == -1) { memcpy(CR[i], r, sizeof r); mir[i] = 1; }
}
static void chip(int i) {
    const uint32_t c = CHIP(i);
    memset((void *)(uintptr_t)c, 0, 0x200); mir[i] = 0;
    rotation(CR[i], rnd() % 2 ? 0 : U(0, 6.28), 0);
    for (int j = 0; j < 3; j++) CT[i][j] = U(-150, 150) - (rnd() % 2 ? sph[i][j] : 0);
    W(c + 0x68) = c + 0x1C0; W(c + 0x1C4) = OBJ(i); W(c + 0x40) = 0xFFFFFFFFu; W(c + 0x194) = 1; B(c + 0x28) = 1;
    put(c + 0x120, CR[i], CT[i]);
}
static void camera(int jump) {
    static double e[3], yaw, pitch;
    if (jump) { for (int j = 0; j < 3; j++) e[j] = U(-150, 150); yaw = U(0, 6.28); pitch = U(-0.5, 0.5); }
    else if (rnd() % 2) { for (int j = 0; j < 3; j++) e[j] += U(-6, 6); yaw += U(-0.2, 0.2); }
    if (jump && rnd() % 3 == 0) {   /* straight at a wall */
        const int i = (int)(rnd() % CHIPS); const wall *w = &wl[i][0]; double n[3];
        for (int j = 0; j < 3; j++) { n[j] = 0; e[j] = CT[i][j]; for (int k = 0; k < 3; k++) { n[j] += CR[i][j][k] * w->n[k]; e[j] += CR[i][j][k] * w->c[20][k]; } }
        const double u = U(3, 60);
        for (int j = 0; j < 3; j++) e[j] += u * n[j];
        yaw = atan2(n[0], n[2]); pitch = -asin(fmax(-1, fmin(1, n[1])));
    }
    double A[3][3];
    rotation(A, yaw, pitch);
    for (int i = 0; i < 3; i++) { VT[i] = 0; for (int j = 0; j < 3; j++) { VR[i][j] = A[j][i]; VT[i] -= A[j][i] * e[j]; } }
    put(VIEW, VR, VT);
    PJ[2] = (float)-U(200, 320); PJ[3] = (float)U(200, 320); PJ[4] = (float)-U(150, 240); PJ[5] = (float)U(150, 240);
    PJ[0] = (float)U(250, 700); PJ[1] = -PJ[0] * (float)U(0.8, 1.2);
    pj_n++;
}
static int drawn[CHIPS];
/* the nearest wall that is drawn, but not `not`, along the ray d (view space, d[2] = -1): its w */
static double wall_at(const double *d, const wall *not) {
    double best = 1e30, o[3], g[3], t[3];
    for (int i = 0; i < CHIPS; i++) {
        if (!drawn[i]) continue;
        double e[3];
        for (int j = 0; j < 3; j++) {   /* world */
            t[j] = 0; e[j] = -CT[i][j];
            for (int k = 0; k < 3; k++) { t[j] += VR[k][j] * d[k]; e[j] -= VR[k][j] * VT[k]; }
        }
        for (int j = 0; j < 3; j++) { g[j] = o[j] = 0; for (int k = 0; k < 3; k++) { g[j] += CR[i][k][j] * t[k]; o[j] += CR[i][k][j] * e[k]; } }   /* object */
        for (int q = 0; q < nw[i]; q++) {
            const wall *w = &wl[i][q]; double r[3], x[3];
            if (w == not) continue;
            for (int j = 0; j < 3; j++) r[j] = w->c[20][j] - o[j];
            cross(r, g, x);
            if (dot(x, x) > (w->r + 1) * (w->r + 1) * 1.2 * dot(g, g)) continue;
            for (int k = 0; k < w->nt; k++) {
                const double *A = w->c[w->t[k][0]], *B_ = w->c[w->t[k][1]], *C = w->c[w->t[k][2]]; double e1[3], e2[3], s_[3], pv[3], qv[3];
                for (int j = 0; j < 3; j++) { e1[j] = B_[j] - A[j]; e2[j] = C[j] - A[j]; s_[j] = o[j] - A[j]; }
                cross(g, e2, pv);
                const double dt = dot(e1, pv);                 /* > 0: seen from the front */
                if (fabs(dt) < 1e-12 || ((dt < 0) != mir[i] && !w->two)) continue;
                const double u = dot(s_, pv) / dt;
                if (u < 0 || u > 1) continue;
                cross(s_, e1, qv);
                const double v = dot(g, qv) / dt, t = dot(e2, qv) / dt;
                if (v >= 0 && u + v <= 1 && t > 0 && t < best) best = t;
            }
        }
    }
    return best;
}
static long n_box, n_hid, n_ray, n_self, n_live;
static void look_at(const double *c, double e[3][3], const wall *own) {
    float ef[3][3];
    for (int k = 0; k < 3; k++) for (int j = 0; j < 3; j++) ef[k][j] = (float)e[k][j];
    n_box++; n_self += own != NULL;
    const int box = dc_occl_box((float)c[0], (float)c[1], (float)c[2], ef);
    if (!dc_occl_may((float)c[0], (float)c[1], (float)c[2])) {
        if (box) FAIL("the cell of the middle says seen, the box says hidden");
        return;
    }
    if (!box) return;
    n_hid++;
    for (int it = 0; it < 60; it++) {   /* a point of the box's surface -> its ray */
        double p[3], s[3], d[3];
        for (int k = 0; k < 3; k++) s[k] = it < 8 ? (it >> k & 1 ? 1 : -1) * 0.99999 : U(-1, 1);
        if (it >= 8) s[rnd() % 3] = rnd() % 2 ? 1 : -1;
        for (int j = 0; j < 3; j++) { p[j] = c[j]; for (int k = 0; k < 3; k++) p[j] += s[k] * e[k][j]; }
        if (!(p[2] < 0)) { FAIL("hidden though it crosses the eye's plane"); return; }
        for (int j = 0; j < 3; j++) d[j] = p[j] / -p[2];
        const double X = d[0] * PJ[0], Y = d[1] * PJ[1];
        if (X < PJ[2] || X > PJ[3] || Y < PJ[4] || Y > PJ[5]) continue;
        n_ray++;
        const double w = wall_at(d, own);
        if (w > -p[2] + 1e-4) { FAIL("a hidden box is seen: box at %.4f, wall at %.4f", -p[2], w); return; }
    }
}
static void to_view(int i, const double *o, double *v) {
    double t[3];
    for (int j = 0; j < 3; j++) { t[j] = CT[i][j]; for (int k = 0; k < 3; k++) t[j] += CR[i][j][k] * o[k]; }
    for (int j = 0; j < 3; j++) { v[j] = VT[j]; for (int k = 0; k < 3; k++) v[j] += VR[j][k] * t[k]; }
}
static void picture(void) {
    dc_nncull_pic++; dc_occl_live = 0;
    for (int i = 0; i < CHIPS; i++) if (coming[i]) dc_occl_chip(CHIP(i), 1);
    n_live += dc_occl_live != 0;
}
int main(int argc, char **argv) {
    const int places = argc > 1 ? atoi(argv[1]) : 2000;
    if (mmap((void *)0x00800000, 0x01800000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    for (int i = 0; i < CHIPS; i++) { model(i); dc_occl_bind(OBJ(i)); }
    for (int s = 0; s < places; s++) {
        for (int i = 0; i < CHIPS; i++) { chip(i); out1[i] = out2[i] = 0; coming[i] = 1; }
        camera(1); picture();
        camera(rnd() % 8 == 0);
        for (int i = 0; i < CHIPS; i++) {   /* what may change until the next picture */
            const uint32_t c = CHIP(i), k = rnd() % 40;
            drawn[i] = !(k < 5 || k == 7 || k == 8);
            if (k == 0) B(c + 0x28) = 0;
            else if (k == 1) out1[i] = 1;
            else if (k == 2) out2[i] = 1;
            else if (k == 3) coming[i] = 0;
            else if (k == 4) W(c + 0x40) = 3;
            else if (k == 5) chip(i);
            else if (k == 6) { dc_occl_purge(FILE_(i), 0x4000); model(i); dc_occl_bind(OBJ(i)); }
            else if (k == 7) W(c + 0x24) = 1;
            else if (k == 8) bend(i, U(1.3, 3), (int)(rnd() % 3));   /* drawn, but not where the test's walls are: nothing may count it */
            else if (k == 9) bend(i, -1, (int)(rnd() % 3));
        }
        picture();
        if (!dc_occl_live) continue;
        dc_occl_hid(100000);   /* worth it */
        for (int q = 0; q < 300; q++) {
            double c[3], e[3][3], r[3][3];
            c[2] = -(rnd() % 4 ? U(2, 400) : U(0, 8)); c[0] = c[2] * U(-1.2, 1.2); c[1] = c[2] * U(-1, 1);
            rotation(r, U(0, 6.28), U(-1.5, 1.5));
            const double z = rnd() % 3 ? U(0.1, 12) : U(0.1, 60);
            for (int k = 0; k < 3; k++) { const double h = z * (rnd() % 4 ? U(0, 1) : 0); for (int j = 0; j < 3; j++) e[k][j] = r[j][k] * h; }
            look_at(c, e, NULL);
        }
        for (int i = 0; i < CHIPS; i++) {   /* the walls' own meshes, and pieces in their planes */
            if (!drawn[i]) continue;
            for (int q = 0; q < nw[i]; q++) for (int part = 0; part < 6; part++) {
                const wall *w = &wl[i][q];
                double a[3], b[3], m[3] = { 0 }, v[3][3], pa[3], pb[3], e[3][3] = { { 0 } }, A = 0, H = 0;
                const double u = part ? U(0.01, 0.3) : 1;
                for (int k = 0; k < w->ko; k++) for (int j = 0; j < 3; j++) m[j] += w->c[k][j] / w->ko;
                if (part) { const unsigned k = rnd() % (unsigned)w->ko; const double t = U(0, 0.7); for (int j = 0; j < 3; j++) m[j] += t * (w->c[k][j] - m[j]); }
                for (int j = 0; j < 3; j++) a[j] = w->c[1][j] - w->c[0][j];
                unit(a); cross(w->n, a, b);
                for (int k = 0; k < w->k; k++) { double d[3]; for (int j = 0; j < 3; j++) d[j] = w->c[k][j] - m[j]; A = fmax(A, fabs(dot(d, a))); H = fmax(H, fabs(dot(d, b))); }
                for (int j = 0; j < 3; j++) { pa[j] = m[j] + a[j] * A * u; pb[j] = m[j] + b[j] * H * u; }
                to_view(i, m, v[0]); to_view(i, pa, v[1]); to_view(i, pb, v[2]);
                for (int j = 0; j < 3; j++) { e[0][j] = v[1][j] - v[0][j]; e[1][j] = v[2][j] - v[0][j]; }
                look_at(v[0], e, w);
            }
        }
    }
    printf("occl: %d places, %ld with cells, %ld boxes (%ld in a wall's own plane), %ld hidden, %ld rays\n", places, n_live, n_box, n_self, n_hid, n_ray);
    if (n_hid < places || n_live < places / 3) FAIL("coverage too thin");
    /* the rest: a still place where nothing is hidden is tested 5 pictures, then about 1 in 31 */
    for (int i = 0; i < CHIPS; i++) { chip(i); out1[i] = out2[i] = 0; coming[i] = 1; }
    for (int t = 0; t < 200; t++) { camera(1); picture(); dc_occl_hid(100000); picture(); dc_occl_hid(100000); if (dc_occl_live) break; }
    int on = 0;
    for (int i = 0; i < 40; i++) { dc_occl_hid(100000); picture(); on += dc_occl_live != 0; }
    if (on != 40) FAIL("worth it, but tested in %d pictures of 40", on);
    on = 0;
    for (int i = 0; i < 316; i++) { picture(); on += dc_occl_live != 0; }
    if (on < 12 || on > 17) FAIL("not worth it: tested in %d pictures of 316", on);
    for (int i = 0; i < CHIPS; i++) dc_occl_purge(FILE_(i), 0x4000);
    for (int i = 0; i < 40; i++) { picture(); if (dc_occl_live) { FAIL("cells without a model"); break; } }
    if (fails) printf("OCCL FAIL (%d)\n", fails); else printf("OCCL PASS\n");
    return fails != 0;
}
