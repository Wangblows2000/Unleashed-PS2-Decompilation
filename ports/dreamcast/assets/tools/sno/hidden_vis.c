/* What one eye sees of a set of meshes in all directions: six pictures of 90 degrees, hiders made one pixel smaller on every side.
 * Seen: a pixel centre of a face not turned away, or a corner of it, that is not behind the hiders.  A face of a hider turned away hides nothing. */
#include <math.h>
#include <string.h>
#include <stdlib.h>
#ifndef R
#define R 256
#endif
static float Z[R * R], E[R * R], H[R * R];
static const float *V; static const int *Tn; static int nm; static float (*bb)[6];   /* V: triangles x 9 of mesh i: Tn[i] .. Tn[i + 1] */
void setup(const float *v, const int *tn, int n) {
    V = v; Tn = tn; nm = n; bb = realloc(bb, sizeof *bb * (size_t)n);
    for (int i = 0; i < n; i++) { float *b = bb[i]; for (int z = 0; z < 3; z++) { b[z] = 1e9f; b[3 + z] = -1e9f; }
        for (int t = tn[i] * 3; t < tn[i + 1] * 3; t++) for (int z = 0; z < 3; z++) { b[z] = fminf(b[z], v[3 * t + z]); b[3 + z] = fmaxf(b[3 + z], v[3 * t + z]); } }
}
typedef struct { int n; float p[5][3]; } pg_t;
static inline int tri_(const float *t, const float *e, int f, pg_t *o, float side) {      /* 0: turned away or beside the picture */
    static const int ax[6] = { 2, 2, 0, 0, 1, 1 }, ux[6] = { 0, 0, 2, 2, 0, 0 }, vx[6] = { 1, 1, 1, 1, 2, 2 }; static const float sw[6] = { 1, -1, 1, -1, 1, -1 };
    float p[3][3], q[3][3]; const float h = R * .5f, lo = .15f; int m = 0, in = 0;
    for (int j = 0; j < 3; j++) for (int z = 0; z < 3; z++) p[j][z] = t[3 * j + z] - e[z];
    const float nx = (p[1][1] - p[0][1]) * (p[2][2] - p[0][2]) - (p[1][2] - p[0][2]) * (p[2][1] - p[0][1]), ny = (p[1][2] - p[0][2]) * (p[2][0] - p[0][0]) - (p[1][0] - p[0][0]) * (p[2][2] - p[0][2]), nz = (p[1][0] - p[0][0]) * (p[2][1] - p[0][1]) - (p[1][1] - p[0][1]) * (p[2][0] - p[0][0]);
    if ((nx * p[0][0] + ny * p[0][1] + nz * p[0][2]) * side >= 0) return 0;
    for (int j = 0; j < 3; j++) { const float w = p[j][ax[f]] * sw[f]; q[j][0] = (p[j][ux[f]] + w) * h; q[j][1] = (p[j][vx[f]] + w) * h; q[j][2] = w; in += w >= lo; }
    if (!in) return 0;
    if (in == 3) { memcpy(o->p, q, sizeof q); m = 3; }
    else for (int i = 0; i < 3; i++) { const float *a = q[i], *b = q[(i + 1) % 3]; const int ia = a[2] >= lo, ib = b[2] >= lo;
        if (ia) memcpy(o->p[m++], a, 12);
        if (ia != ib) { const float g = (lo - a[2]) / (b[2] - a[2]); o->p[m][0] = a[0] + g * (b[0] - a[0]); o->p[m][1] = a[1] + g * (b[1] - a[1]); o->p[m++][2] = lo; } }
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    for (int i = 0; i < m; i++) { const float r = 1 / o->p[i][2]; o->p[i][0] *= r; o->p[i][1] *= r; o->p[i][2] = r; x0 = fminf(x0, o->p[i][0]); x1 = fmaxf(x1, o->p[i][0]); y0 = fminf(y0, o->p[i][1]); y1 = fmaxf(y1, o->p[i][1]); }
    o->n = m; return x1 > 0 && y1 > 0 && x0 < R && y0 < R;
}
static inline int tri(const float *t, const float *e, int f, pg_t *o) { return tri_(t, e, f, o, 1); }
static inline int ras_(const pg_t *g, int test, float *to) {
    for (int k = 1; k + 1 < g->n; k++) {
        const float *a = g->p[0], *b = g->p[k], *c = g->p[k + 1]; const float ar = (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]); if (fabsf(ar) < 1e-9f) continue;
        const float ia = 1 / ar, ux = (c[1] - a[1]) * ia, uy = -(c[0] - a[0]) * ia, vx = -(b[1] - a[1]) * ia, vy = (b[0] - a[0]) * ia, zu = b[2] - a[2], zv = c[2] - a[2], wx = -ux - vx;
        const float y0 = fminf(a[1], fminf(b[1], c[1])), y1 = fmaxf(a[1], fmaxf(b[1], c[1])), x0 = fminf(a[0], fminf(b[0], c[0])), x1 = fmaxf(a[0], fmaxf(b[0], c[0]));
        const int ya = (int)fmaxf(0, ceilf(y0 - .5f)), yb = (int)fminf(R - 1, floorf(y1 - .5f)); const float X0 = fmaxf(0, ceilf(x0 - .5f)), X1 = fminf(R - 1, floorf(x1 - .5f));
        for (int y = ya; y <= yb; y++) {
            const float u0 = (.5f - a[0]) * ux + (y + .5f - a[1]) * uy, v0 = (.5f - a[0]) * vx + (y + .5f - a[1]) * vy, w0 = 1 - u0 - v0; float s = X0, t = X1;   /* the span at once */
            const float c0[3] = { u0, v0, w0 }, d0[3] = { ux, vx, wx };
            for (int j = 0; j < 3; j++) { if (d0[j] > 0) s = fmaxf(s, ceilf(-c0[j] / d0[j])); else if (d0[j] < 0) t = fminf(t, floorf(-c0[j] / d0[j])); else if (c0[j] < 0) t = -1; }
            const float q0 = a[2] + u0 * zu + v0 * zv, dq = ux * zu + vx * zv; const int xa = (int)s, xb = (int)t;
            if (!test) { float *z = to + y * R; for (int x = xa; x <= xb; x++) { const float q = q0 + x * dq; z[x] = z[x] > q ? z[x] : q; } }
            else { const float *z = E + y * R; int hit = 0; for (int x = xa; x <= xb; x++) hit |= q0 + x * dq >= z[x] * .999f; if (hit) return 1; }
        }
    }
    return 0;
}
static inline int ras(const pg_t *g, int test) { return ras_(g, test, Z); }
static int beside(const float *b, const float *e, int f) {       /* the mesh's box wholly outside this side of the cube */
    static const int ax[6] = { 2, 2, 0, 0, 1, 1 }, ux[6] = { 0, 0, 2, 2, 0, 0 }, vx[6] = { 1, 1, 1, 1, 2, 2 };
    const int a = ax[f]; const float w = f & 1 ? e[a] - b[a] : b[3 + a] - e[a];
    if (w < .15f) return 1;
    return b[ux[f]] - e[ux[f]] > w || e[ux[f]] - b[3 + ux[f]] > w || b[vx[f]] - e[vx[f]] > w || e[vx[f]] - b[3 + vx[f]] > w;
}
/* share of directions (1/1000) in which the first solid surface is met from behind: an eye in the ground or in a wall */
static int behind(const float *e, const unsigned char *hide) {
    static float F[R * R]; pg_t g; int n = 0;
    for (int f = 0; f < 6; f++) {                                /* F: faces met from the front, Z: from behind */
        memset(F, 0, sizeof F); memset(Z, 0, sizeof Z);
        for (int i = 0; i < nm; i++) if (hide[i] && !beside(bb[i], e, f)) for (int t = Tn[i]; t < Tn[i + 1]; t++) {
            if (tri_(V + 9 * t, e, f, &g, 1)) ras_(&g, 0, F); else if (tri_(V + 9 * t, e, f, &g, -1)) ras_(&g, 0, Z);
        }
        for (int k = 0; k < R * R; k++) n += Z[k] > F[k] * 1.001f;
    }
    return (int)(n * 1000L / (6L * R * R));
}
void behinds(const float *e, int n, const unsigned char *hide, int *out) { for (int i = 0; i < n; i++) out[i] = behind(e + 3 * i, hide); }
#define TL 8
static float TM[R / TL][R / TL];                                 /* the farthest hider of each tile of E */
static int covered(float x0, float x1, float y0, float y1, float q) {   /* every pixel of the rectangle has a hider nearer than 1 / q: the tests below could only say no */
    const int a = (int)fmaxf(0, floorf(x0) - 1) / TL, b = (int)fminf(R - 1, floorf(x1) + 1) / TL, c = (int)fmaxf(0, floorf(y0) - 1) / TL, d = (int)fminf(R - 1, floorf(y1) + 1) / TL;
    for (int y = c; y <= d; y++) for (int x = a; x <= b; x++) if (q >= TM[y][x] * .998f) return 0;
    return 1;
}
static int box_covered(const float *b, const float *e, int f) {
    static const int ax[6] = { 2, 2, 0, 0, 1, 1 }, ux[6] = { 0, 0, 2, 2, 0, 0 }, vx[6] = { 1, 1, 1, 1, 2, 2 }; static const float sw[6] = { 1, -1, 1, -1, 1, -1 };
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f, q = 0;
    for (int k = 0; k < 8; k++) {
        const float p[3] = { b[k & 1 ? 3 : 0] - e[0], b[k & 2 ? 4 : 1] - e[1], b[k & 4 ? 5 : 2] - e[2] }, w = p[ax[f]] * sw[f]; if (w < .15f) return 0;
        const float r = 1 / w, x = (p[ux[f]] * r + 1) * (R * .5f), y = (p[vx[f]] * r + 1) * (R * .5f); x0 = fminf(x0, x); x1 = fmaxf(x1, x); y0 = fminf(y0, y); y1 = fmaxf(y1, y); q = fmaxf(q, r);
    }
    return covered(x0, x1, y0, y1, q);
}
/* hide, cand: a byte a mesh; vis: 1 = already known as seen, set for every one seen */
void look(const float *e, const unsigned char *hide, const unsigned char *cand, unsigned char *vis) {
    pg_t g;
    for (int f = 0; f < 6; f++) {
        const int a = f < 2 ? 2 : f < 4 ? 0 : 1; float far_ = 0;     /* the far side of what is asked for in this picture: a hider beyond it hides nothing of it */
        for (int i = 0; i < nm; i++) if (cand[i] && !vis[i] && !beside(bb[i], e, f)) far_ = fmaxf(far_, f & 1 ? e[a] - bb[i][a] : bb[i][3 + a] - e[a]);
        if (!(far_ > 0)) continue;
        memset(Z, 0, sizeof Z);
        for (int i = 0; i < nm; i++) if (hide[i] && !beside(bb[i], e, f) && (f & 1 ? e[a] - bb[i][3 + a] : bb[i][a] - e[a]) < far_) for (int t = Tn[i]; t < Tn[i + 1]; t++) if (tri(V + 9 * t, e, f, &g)) ras(&g, 0);
        for (int y = 0; y < R; y++) { const float *z = Z + y * R; float *o = H + y * R; o[0] = fminf(z[0], z[1]); o[R - 1] = fminf(z[R - 1], z[R - 2]); for (int x = 1; x < R - 1; x++) { const float m = z[x - 1] < z[x + 1] ? z[x - 1] : z[x + 1]; o[x] = m < z[x] ? m : z[x]; } }
        for (int y = 0; y < R; y++) { const float *z = H + y * R, *a = y ? z - R : z, *b = y < R - 1 ? z + R : z; float *o = E + y * R; for (int x = 0; x < R; x++) { const float m = a[x] < b[x] ? a[x] : b[x]; o[x] = m < z[x] ? m : z[x]; } }
        for (int y = 0; y < R / TL; y++) for (int x = 0; x < R / TL; x++) { float m = 1e9f; for (int v = 0; v < TL; v++) for (int u = 0; u < TL; u++) m = fminf(m, E[(y * TL + v) * R + x * TL + u]); TM[y][x] = m; }
        for (int i = 0; i < nm; i++) if (cand[i] && !vis[i] && !beside(bb[i], e, f) && !box_covered(bb[i], e, f)) for (int t = Tn[i]; t < Tn[i + 1] && !vis[i]; t++) if (tri(V + 9 * t, e, f, &g)) {
            float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f, q = 0; for (int j = 0; j < g.n; j++) { const float *p = g.p[j]; x0 = fminf(x0, p[0]); x1 = fmaxf(x1, p[0]); y0 = fminf(y0, p[1]); y1 = fmaxf(y1, p[1]); q = fmaxf(q, p[2]); }
            if (covered(x0, x1, y0, y1, q)) continue;
            for (int j = 0; j < g.n; j++) { const int x = (int)floorf(g.p[j][0]), y = (int)floorf(g.p[j][1]); if (x >= 0 && y >= 0 && x < R && y < R && g.p[j][2] >= E[y * R + x] * .999f) { vis[i] = 1; break; } }
            if (!vis[i] && ras(&g, 1)) vis[i] = 1;
        }
    }
}
/* n eyes, one row of nm bytes each */
void looks(const float *e, int n, const unsigned char *hide, const unsigned char *cand, unsigned char *vis) { for (int i = 0; i < n; i++) look(e + 3 * i, hide, cand, vis + (size_t)i * (size_t)nm); }
/* one eye, hiders at their full size: how many pixels of every mesh asked for are really seen (its own faces may cover one another: a pixel counts once) */
void count(const float *e, const unsigned char *hide, const unsigned char *ask, int *px) {
    static float W[R * R]; pg_t g;
    for (int f = 0; f < 6; f++) {
        memset(Z, 0, sizeof Z);
        for (int i = 0; i < nm; i++) if (hide[i] && !ask[i] && !beside(bb[i], e, f)) for (int t = Tn[i]; t < Tn[i + 1]; t++) if (tri(V + 9 * t, e, f, &g)) ras(&g, 0);
        memcpy(W, Z, sizeof W);
        for (int i = 0; i < nm; i++) if (ask[i] && !beside(bb[i], e, f)) { memset(Z, 0, sizeof Z); for (int t = Tn[i]; t < Tn[i + 1]; t++) if (tri(V + 9 * t, e, f, &g)) ras(&g, 0); for (int k = 0; k < R * R; k++) px[i] += Z[k] > W[k]; }
    }
}
/* cells of 5 units over the solid ground t (n triangles x 9, seen from above), sampled every 2.5: rows x, y, z, near (1: up to 8 units over it, 0: up to 12); returns their number */
int reach(const float *t, int n, const float *lo, const float *hi, int *out, int max) {
    int c = 0;
    for (int i = 0; i < n; i++, t += 9) {
        const float *a = t, *b = t + 3, *q = t + 6; const float d = (b[0] - a[0]) * (q[2] - a[2]) - (q[0] - a[0]) * (b[2] - a[2]); if (fabsf(d) < 1e-6f) continue;
        const int x0 = (int)ceilf((fminf(a[0], fminf(b[0], q[0])) - 1.25f) / 2.5f), x1 = (int)floorf((fmaxf(a[0], fmaxf(b[0], q[0])) - 1.25f) / 2.5f), z0 = (int)ceilf((fminf(a[2], fminf(b[2], q[2])) - 1.25f) / 2.5f), z1 = (int)floorf((fmaxf(a[2], fmaxf(b[2], q[2])) - 1.25f) / 2.5f);
        const int X0 = (int)floorf(lo[0] / 2.5f), X1 = (int)floorf(hi[0] / 2.5f), Z0 = (int)floorf(lo[2] / 2.5f), Z1 = (int)floorf(hi[2] / 2.5f);
        for (int x = x0 > X0 ? x0 : X0; x <= x1 && x <= X1; x++) for (int z = z0 > Z0 ? z0 : Z0; z <= z1 && z <= Z1; z++) {
            const float X = x * 2.5f + 1.25f - a[0], Y = z * 2.5f + 1.25f - a[2], u = (X * (q[2] - a[2]) - (q[0] - a[0]) * Y) / d, v = ((b[0] - a[0]) * Y - X * (b[2] - a[2])) / d;
            if (u < 0 || v < 0 || u + v > 1) continue;
            const float h = a[1] + u * (b[1] - a[1]) + v * (q[1] - a[1]); const int e = (int)floorf((h + 8) / 5);
            for (int y = (int)floorf((h + .5f) / 5); y <= (int)floorf((h + 12) / 5); y++) { if (c == max) return -1; int *o = out + 4 * c++; o[0] = x >> 1; o[1] = y; o[2] = z >> 1; o[3] = y <= e; }
        }
    }
    return c;
}
