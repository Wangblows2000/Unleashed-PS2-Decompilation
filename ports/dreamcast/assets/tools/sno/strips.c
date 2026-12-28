/* strips.c: triangles (numbers of equal vertices, winding as given) -> triangle strips with few entries.  Built and called by afs_plugin.py (new_strips); docs/VU1.md "New strips".
 * Every triangle is there once and keeps its winding: a strip's triangle i is (v i, v i+1, v i+2) for even i, (v i+1, v i, v i+2) for odd i; a vertex sent again turns a corner (one entry,
 * a triangle without area), a new strip costs two.
 * Neighbours: the triangle with the same edge the other way round.  A state is a set of links between neighbours, two at most a triangle, no rings; its cost is what the strips need:
 * triangles + 2 a strip + corners, and 2 more for each cut at lmax entries.  Annealed piece by piece: a random link is set, the links in its way are taken off.
 * No library functions and no clock: the same input gives the same strips on every host. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static int LMAX; static const int (*T)[3]; static int (*N)[3]; static uint8_t (*NE)[3], (*K)[3], *deg; static uint64_t rs;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 32); }
/* the walk from the end t: entries (written to o when there); *last: the other end */
static int walk(int t, int *o, int *last, int *cnt) {
    int e, n = 0, c = 0; for (e = 0; e < 3 && !K[t][e]; e++) {}
    if (e == 3) { if (o) memcpy(o, T[t], 12); *last = t; if (cnt) *cnt = 1; return 3; }
    int a = T[t][e], b = T[t][(e + 1) % 3];                      /* leaves by a -> b */
    if (o) { o[0] = T[t][(e + 2) % 3]; o[1] = a; o[2] = b; }
    n = 3; c = 1;
    for (;;) {
        const int u = N[t][e], f = NE[t][e]; int g = (f + 1) % 3; c++;   /* u is entered by its edge f; its next edges: f + 1 (from its second corner), f + 2 */
        const int apex = T[u][(f + 2) % 3]; t = u;
        if (!K[u][g]) { g = (f + 2) % 3; if (!K[u][g]) { if (o) o[n] = apex; n++; break; } }
        /* the edge left by holds the apex and x; x is the last entry: free; else the corner is turned: x again */
        const int xs = g == (f + 1) % 3 ? (f + 1) % 3 : f, x = T[u][xs];
        if (x != b) { if (o) o[n] = x; n++; }
        if (o) o[n] = apex;
        n++; a = x; b = apex; e = g;
    }
    *last = t; if (cnt) *cnt = c; return n;
}
static int cut(int n) { return n <= LMAX ? n : n + 2 * ((n - LMAX + LMAX - 3) / (LMAX - 2)); }
static int end_of(int t) {        /* an end of t's strip */
    int e = 0, p = t; while (e < 3 && !K[t][e]) e++;
    if (e == 3 || deg[t] == 1) return t;
    int u = N[t][e], f = NE[t][e];
    while (deg[u] == 2) { int g = (f + 1) % 3; if (!K[u][g]) g = (f + 2) % 3; f = NE[u][g]; u = N[u][g]; if (u == p) return -1; }
    return u;
}
static int cost(int t, int *e0, int *e1) { const int a = end_of(t); int b, d; const int x = walk(a, 0, &b, 0), y = walk(b, 0, &d, 0); *e0 = a; *e1 = b; return cut(x < y ? x : y); }
static void set(int t, int e, int on) { const int u = N[t][e], f = NE[t][e]; K[t][e] = K[u][f] = (uint8_t)on; if (on) { deg[t]++; deg[u]++; } else { deg[t]--; deg[u]--; } }
/* worse by d is taken with the chance x^d; x falls from 1/3 to 0 */
static int take(double x, int d) { double p = 4294967296.0; if (x <= 0) return 0; while (d-- > 0) p *= x; return p > rnd(); }
static long anneal(const int *L, int nl, long moves, long cool) {
    long cur = 0;
        for (long i = 0; i < moves + cool; i++) {
            const double r_ = i < moves ? 1.0 - (double)i / (double)moves : 0.0, tp = r_ * r_ / 3.0;
            const int l = L[rnd() % (uint32_t)nl], t = l / 3, e = l % 3, u = N[t][e]; int x0, x1, y0, y1, off[2][2], no = 0;
            if (K[t][e]) { const int c0 = cost(t, &x0, &x1); set(t, e, 0); const int c1 = cost(t, &x0, &x1) + cost(u, &y0, &y1); if (c1 > c0 && !take(tp, c1 - c0)) set(t, e, 1); else cur += c1 - c0; continue; }
            const int c0t = cost(t, &x0, &x1); int same = 0, c0 = c0t; { const int c = cost(u, &y0, &y1); if (y0 == x0 || y0 == x1) same = 1; else c0 += c; }
            const int tt[2] = { t, u };
            for (int s = 0; s < 2; s++) if (deg[tt[s]] == 2) { int g, r = (int)(rnd() & 1); for (g = 0; g < 3; g++) if (K[tt[s]][g] && !r--) break; off[no][0] = tt[s]; off[no][1] = g; no++; }
            /* what the links taken off leave behind */
            int rest[2], nr = 0, ok = 1;
            for (int s = 0; s < no; s++) { if (!K[off[s][0]][off[s][1]]) { off[s][0] = -1; continue; } rest[nr++] = N[off[s][0]][off[s][1]]; set(off[s][0], off[s][1], 0); }
            if (same) { int q0, q1, p0, p1; cost(t, &q0, &q1); cost(u, &p0, &p1); if (p0 == q0 || p0 == q1) ok = 0; }          /* a ring */
            int c1 = 0;
            if (ok) { set(t, e, 1); c1 = cost(t, &x0, &x1); int s0 = x0, s1 = x1, pe = -1, pf = -1;
                for (int s = 0; s < nr; s++) { const int c = cost(rest[s], &y0, &y1); if (y0 == s0 || y0 == s1 || y0 == pe || y0 == pf) continue; c1 += c; pe = y0; pf = y1; } }
            if (!ok || (c1 > c0 && !take(tp, c1 - c0))) { if (ok) set(t, e, 0); for (int s = no - 1; s >= 0; s--) if (off[s][0] >= 0) set(off[s][0], off[s][1], 1); }
            else cur += c1 - c0;
        }
    return cur;
}
typedef struct { int a, b, t; } h_t;
/* n triangles; out: the entries of all strips, one after another (3 n at most); len: each strip's; -> strips.  mv: moves a triangle, tries: runs a piece, the best one stays */
int strips(int n, const int (*tris)[3], int lmax, int mv, int tries, uint64_t seed, int *out, int *len) {
    T = tris; LMAX = lmax; rs = seed * 0x9E3779B97F4A7C15u + 0x1234567u; for (int i = 0; i < 8; i++) rnd();
    N = malloc(sizeof *N * (size_t)n); NE = calloc((size_t)n, 3); K = calloc((size_t)n, 3); deg = calloc((size_t)n, 1);
    uint32_t m = 16; while (m < 8u * (uint32_t)n) m *= 2; h_t *H = malloc(sizeof *H * m); for (uint32_t i = 0; i < m; i++) H[i].t = -1; m--;
#define HH(a, b) ((((uint32_t)(a) * 0x9E3779B1u) ^ ((uint32_t)(b) * 0x85EBCA77u)) * 0xC2B2AE35u >> 9)
    for (int t = 0; t < n; t++) for (int e = 0; e < 3; e++) { N[t][e] = -1; const int a = T[t][e], b = T[t][(e + 1) % 3]; uint32_t h = HH(a, b) & m; while (H[h].t >= 0) h = (h + 1) & m; H[h] = (h_t){ a, b, 3 * t + e }; }
    int nl = 0;
    for (int t = 0; t < n; t++) for (int e = 0; e < 3; e++) { if (N[t][e] >= 0) continue; const int a = T[t][e], b = T[t][(e + 1) % 3];
        for (uint32_t h = HH(b, a) & m; H[h].t >= 0; h = (h + 1) & m) if (H[h].a == b && H[h].b == a) { const int u = H[h].t / 3, f = H[h].t % 3; if (u == t || N[u][f] >= 0) continue;
            N[t][e] = u; NE[t][e] = (uint8_t)f; N[u][f] = t; NE[u][f] = (uint8_t)e; nl++; break; } }
    free(H);
    /* piece by piece (triangles joined by neighbours), each from one strip a triangle, tries times or until it is one strip without corners; the best one stays */
    int *pc = malloc(sizeof(int) * (size_t)n), *st = malloc(sizeof(int) * (size_t)n), *PL = malloc(sizeof(int) * (size_t)(nl + 1)); uint8_t (*B)[3] = malloc(3 * (size_t)n);
    memset(pc, -1, sizeof(int) * (size_t)n); 
    for (int s = 0; s < n; s++) { if (pc[s] >= 0) continue; int c = 0, pl = 0; st[c++] = s; pc[s] = s;
        for (int i = 0; i < c; i++) for (int e = 0; e < 3; e++) { const int u = N[st[i]][e]; if (u < 0) continue; if (pc[u] < 0) { pc[u] = s; st[c++] = u; } if (u > st[i] || (u == st[i] && NE[st[i]][e] > e)) PL[pl++] = 3 * st[i] + e; }
        if (c == 1) continue;
        long best = 1L << 40; const long lb = cut(c + 2);
        for (int k = 0; k < tries && best > lb; k++) {
            for (int i = 0; i < c; i++) { deg[st[i]] = 0; memset(K[st[i]], 0, 3); }
            const long x = 3L * c + anneal(PL, pl, (long)mv * c, 8L * c);
            if (x < best) { best = x; for (int i = 0; i < c; i++) memcpy(B[st[i]], K[st[i]], 3); }
        }
        for (int i = 0; i < c; i++) { memcpy(K[st[i]], B[st[i]], 3); deg[st[i]] = (uint8_t)(K[st[i]][0] + K[st[i]][1] + K[st[i]][2]); } }
    free(pc); free(st); free(PL); free(B);
    int ns = 0; uint8_t *done = calloc((size_t)n, 1);
    for (int i = 0; i < n; i++) { if (done[i]) continue; int a = end_of(i), b, d; const int x = walk(a, 0, &b, 0), y = walk(b, 0, &d, 0); if (y < x) a = b; const int k = walk(a, out, &b, 0); out += k; len[ns++] = k;
        for (int t = a, e, f = -1;;) { done[t] = 1; for (e = 0; e < 3; e++) if (K[t][e] && e != f) break; if (e == 3) break; f = NE[t][e]; t = N[t][e]; } }
    free(done); free(N); free(NE); free(K); free(deg); return ns;
}
typedef const float (*tri_t)[9];
static double (*planes(int n, tri_t P))[4] {                      /* each triangle's unit normal and distance */
    double (*Q)[4] = malloc(sizeof *Q * (size_t)n);
    for (int i = 0; i < n; i++) { const float *p = P[i]; double u[3], v[3], *q = Q[i], l = 0; for (int k = 0; k < 3; k++) { u[k] = (double)p[3 + k] - p[k]; v[k] = (double)p[6 + k] - p[k]; }
        for (int k = 0; k < 3; k++) { const int a = (k + 1) % 3, b = (k + 2) % 3; q[k] = u[a] * v[b] - u[b] * v[a]; l += q[k] * q[k]; }
        l = l > 1e-18 ? 1 / __builtin_sqrt(l) : 0; q[3] = 0; for (int k = 0; k < 3; k++) { q[k] *= l; q[3] += q[k] * p[k]; } }
    return Q;
}
static int cover(const double *a, const double *b, const float *p, const float *q) {   /* triangles p and q lie on one plane (either side up) and share area there */
    const double c = a[0] * b[0] + a[1] * b[1] + a[2] * b[2], sg = c < 0 ? -1 : 1, d = a[3] - sg * b[3];
    if (c * sg < 1 - 1e-5 || d > 0.02 || d < -0.02) return 0;
    int m = 0, no = 0; for (int k = 1; k < 3; k++) if (a[k] * a[k] > a[m] * a[m]) m = k;
    const int x = (m + 1) % 3, y = (m + 2) % 3;
    for (int s = 0; s < 6 && !no; s++) {                          /* an edge with all of one on its one side and all of the other on the other: no area shared */
        const float *t = s < 3 ? p : q; const int e = 3 * (s % 3), f = 3 * ((s + 1) % 3); const double ex = (double)t[e + y] - t[f + y], ey = (double)t[f + x] - t[e + x], l = __builtin_sqrt(ex * ex + ey * ey);
        double lo[2] = { 1e30, 1e30 }, hi[2] = { -1e30, -1e30 };
        for (int k = 0; k < 6; k++) { const float *r = (k < 3 ? p : q) + 3 * (k % 3); const double h = ((double)r[x] - t[e + x]) * ex + ((double)r[y] - t[e + y]) * ey; if (h < lo[k / 3]) lo[k / 3] = h; if (h > hi[k / 3]) hi[k / 3] = h; }
        no = hi[0] <= lo[1] + 1e-3 * l || hi[1] <= lo[0] + 1e-3 * l; }
    return !no;
}
/* Triangles of one plane that cover each other have the same depth there: the later one is seen.  n triangles of three positions -> level: 0, or one more than the highest of the earlier
 * triangles that share area with it on its plane.  Drawn level by level, each such pair keeps its order.  -> levels */
int layers(int n, tri_t P, int *level) {
    double (*Q)[4] = planes(n, P); int top = 0;
    for (int j = 0; j < n; j++) { level[j] = 0; for (int i = 0; i < j; i++) if (level[i] >= level[j] && cover(Q[i], Q[j], P[i], P[j])) { level[j] = level[i] + 1; if (level[j] > top) top = level[j]; } }
    free(Q); return n ? top + 1 : 0;
}
/* the same between the ns meshes the triangles belong to (set, ascending): m[i * ns + j] = 1: i has a triangle that covers one of j, i < j */
void before(int n, tri_t P, const int *set, int ns, unsigned char *m) {
    double (*Q)[4] = planes(n, P);
    for (int j = 0; j < n; j++) for (int i = 0; i < j && set[i] < set[j]; i++) { unsigned char *const x = &m[set[i] * ns + set[j]]; if (!*x) *x = (unsigned char)cover(Q[i], Q[j], P[i], P[j]); }
    free(Q);
}
/* ---- strips that face one way together (docs/VU1.md "Batches turned away") ---- */
typedef struct { double c[3], m[3], lo[3], hi[3], s, sa; int n, t0, t1; } sd_t;       /* a strip: its box's centre, the sum of its triangles' normals, the share of the views that draw it, its cone's sine, entries, normals */
/* the cone about the unit normals N (nn of them): the axis into a, its sine; 1: none under a right angle */
static double cone(const double (*N)[3], int nn, double *a) {
    double l = 0; a[0] = a[1] = a[2] = 0;
    for (int i = 0; i < nn; i++) for (int k = 0; k < 3; k++) a[k] += N[i][k];
    for (int j = 0;; j++) {
        l = a[0] * a[0] + a[1] * a[1] + a[2] * a[2]; if (!(l > 1e-12)) return 1;
        l = 1 / __builtin_sqrt(l); int w = 0; double d = 2; for (int k = 0; k < 3; k++) a[k] *= l;
        for (int i = 0; i < nn; i++) { const double x = N[i][0] * a[0] + N[i][1] * a[1] + N[i][2] * a[2]; if (x < d) { d = x; w = i; } }
        if (j == 24) return d > 0 ? d < 1 ? __builtin_sqrt(1 - d * d) : 0 : 1;
        for (int k = 0; k < 3; k++) a[k] += N[w][k] / (j + 2);
    }
}
static int normals(int n, const float (*v)[3], double (*N)[3]) {      /* of a strip's triangles, as wound */
    int c = 0;
    for (int i = 0; i + 2 < n; i++) {
        double a[3], b[3], q[3], l = 0;
        for (int k = 0; k < 3; k++) { a[k] = (double)v[i + 1][k] - v[i][k]; b[k] = (double)v[i + 2][k] - v[i][k]; }
        for (int k = 0; k < 3; k++) { const int x = (k + 1) % 3, y = (k + 2) % 3; q[k] = a[x] * b[y] - a[y] * b[x]; l += q[k] * q[k]; }
        if (!(l > 0)) continue;
        l = (i & 1 ? -1 : 1) / __builtin_sqrt(l); for (int k = 0; k < 3; k++) N[c][k] = q[k] * l;
        c++;
    }
    return c;
}
/* half the diagonal of the box about two boxes */
static double half(const double *a, const double *b, const double *c, const double *d) {
    double q = 0;
    for (int k = 0; k < 3; k++) { const double x = (b[k] > d[k] ? b[k] : d[k]) - (a[k] < c[k] ? a[k] : c[k]); q += x * x; }
    return __builtin_sqrt(q) / 2;
}
/* what a batch of the k strips at t costs (turn), without `fixed`; its entries into n */
typedef struct { const sd_t *D; const double (*N)[3]; double (*G)[3], fixed, wide; int vmax, one; } bt_t;
static double batch(const bt_t *z, const int *t, int k, int *n) {
    double lo[3] = { 1e300, 1e300, 1e300 }, hi[3] = { -1e300, -1e300, -1e300 }, s = 0, a[3]; int g = 0; *n = 0;
    for (int i = 0; i < k; i++) {
        const sd_t *d = &z->D[t[i]]; *n += d->n; if (d->s > s) s = d->s;
        for (int j = 0; j < 3; j++) { if (d->lo[j] < lo[j]) lo[j] = d->lo[j]; if (d->hi[j] > hi[j]) hi[j] = d->hi[j]; }
        if (z->one) { memcpy(z->G + g, z->N + d->t0, sizeof *z->G * (size_t)(d->t1 - d->t0)); g += d->t1 - d->t0; }
    }
    if (!k) return 0;
    return *n * s * (1 + (z->one ? cone((const double (*)[3])z->G, g, a) : 1)) / 2 + z->wide * half(lo, hi, lo, hi);
}
/* the batches (order, size: turn's) with strips moved to, or changed for one of, a batch near by as long as that makes both cheaper together; none is added.  -> batches */
static int settle(const bt_t *z, int nb, int *order, int *size) {
    enum { M = 16, NEAR = 8 };
    int (*T)[M] = malloc(sizeof *T * (size_t)nb), *K = malloc(sizeof *K * (size_t)nb), *V = malloc(sizeof *V * (size_t)nb), p = 0, out = 0, moved = 1; double *C = malloc(sizeof *C * (size_t)nb), (*c)[3] = malloc(sizeof *c * (size_t)nb);
    for (int b = 0; b < nb; b++) { K[b] = size[b]; memcpy(T[b], order + p, sizeof(int) * (size_t)size[b]); p += size[b]; C[b] = batch(z, T[b], K[b], &V[b]); }
#define MID(b) for (int k = 0; k < 3; k++) { double x = 1e300, y = -1e300; for (int j = 0; j < K[b]; j++) { const sd_t *d = &z->D[T[b][j]]; if (d->lo[k] < x) x = d->lo[k]; if (d->hi[k] > y) y = d->hi[k]; } c[b][k] = K[b] ? (x + y) / 2 : 1e150; }
    for (int b = 0; b < nb; b++) { MID(b) }
    for (int pass = 0; pass < 6 && moved; pass++) {
        moved = 0;
        for (int a = 0; a < nb; a++) for (int i = 0; i < K[a]; i++) {
            const sd_t *d = &z->D[T[a][i]]; int near[NEAR], nn = 0; double q[NEAR];
            for (int b = 0; b < nb; b++) if (b != a && K[b]) {
                double x = 0; for (int k = 0; k < 3; k++) x += (c[b][k] - d->c[k]) * (c[b][k] - d->c[k]);
                if (nn == NEAR && x >= q[nn - 1]) continue;
                int j = nn < NEAR ? nn++ : nn - 1; for (; j && q[j - 1] > x; j--) { q[j] = q[j - 1]; near[j] = near[j - 1]; }
                q[j] = x; near[j] = b; }
            double best = 1e-6; int to = -1, for_ = -1;
            for (int m = 0; m < nn; m++) {
                const int b = near[m]; int A[M + 1], B[M + 1], n0, n1;
                for (int j = -1; j < K[b]; j++) {                 /* -1: moved; else: changed for b's j */
                    int x = 0, y = 0; const int na = V[a] - d->n + (j < 0 ? 0 : z->D[T[b][j]].n), nv = V[b] + d->n - (j < 0 ? 0 : z->D[T[b][j]].n);
                    if (na > z->vmax || nv > z->vmax || (j < 0 && K[b] == M)) continue;
                    for (int k = 0; k < K[a]; k++) if (k != i) A[x++] = T[a][k];
                    for (int k = 0; k < K[b]; k++) if (k != j) B[y++] = T[b][k];
                    B[y++] = T[a][i]; if (j >= 0) A[x++] = T[b][j];
                    const double g = C[a] + C[b] + (x ? 0 : z->fixed) - batch(z, A, x, &n0) - batch(z, B, y, &n1);
                    if (g > best) { best = g; to = b; for_ = j; }
                }
            }
            if (to < 0) continue;
            const int t = T[a][i];
            if (for_ < 0) { memmove(&T[a][i], &T[a][i + 1], sizeof(int) * (size_t)(--K[a] - i)); T[to][K[to]++] = t; i--; } else { T[a][i] = T[to][for_]; T[to][for_] = t; }
            C[a] = batch(z, T[a], K[a], &V[a]); C[to] = batch(z, T[to], K[to], &V[to]); MID(a) MID(to) moved++;
        }
    }
#undef MID
    p = 0; for (int b = 0; b < nb; b++) if (K[b]) { memcpy(order + p, T[b], sizeof(int) * (size_t)K[b]); p += K[b]; size[out++] = K[b]; }
    free(T); free(K); free(V); free(C); free(c); return out;
}
/* ns strips (len entries each, their positions v one after another) -> order, and size[]: the strips of each batch of at most vmax entries; -> batches.  one: the strips are drawn from one side.  A batch is what costs least: `fixed` and its
 * entries by the share of the views in which it is drawn (seen x the largest strip's radius, 1 at most: afs_plugin.py groups) and in which not all of it is turned away, (1 + the cone's sine) / 2 (1 if not `one`).
 * Put together from the strips that face one way, `far` less good for each unit they add to half the diagonal of its box, then settle() with `wide` for each unit of that: a wide batch crosses the
 * near plane and the drawn area's edges, and there it is looked at vertex by vertex */
int turn(int ns, const int *len, const float (*v)[3], int vmax, double fixed, double seen, double far, double fill, double wide, int one, int *order, int *size) {
    int e = 0, nt = 0, nb = 0, out = 0; if (ns <= 0) return 0;
    for (int i = 0; i < ns; i++) e += len[i];
    double (*N)[3] = malloc(sizeof *N * (size_t)e), (*G)[3] = malloc(sizeof *G * (size_t)(e + 1)); sd_t *D = malloc(sizeof *D * (size_t)ns); uint8_t *done = calloc((size_t)ns, 1);
    double last[3] = { 0, 0, 0 };
    for (int i = 0, p = 0; i < ns; p += len[i++]) {
        sd_t *d = &D[i]; double a[3], r = 0; d->n = len[i]; d->t0 = nt; nt += normals(len[i], v + p, N + nt); d->t1 = nt;
        for (int k = 0; k < 3; k++) { double x = 1e300, y = -1e300; for (int j = 0; j < len[i]; j++) { const double z = v[p + j][k]; if (z < x) x = z; if (z > y) y = z; }
            d->c[k] = (x + y) / 2; d->lo[k] = x; d->hi[k] = y; d->m[k] = 0; for (int j = d->t0; j < nt; j++) d->m[k] += N[j][k]; }
        for (int j = 0; j < len[i]; j++) { double l = 0; for (int k = 0; k < 3; k++) l += (v[p + j][k] - d->c[k]) * (v[p + j][k] - d->c[k]); if (l > r) r = l; }
        d->s = seen * __builtin_sqrt(r); if (d->s > 1) d->s = 1;
        if (!one) { nt = d->t0; d->t1 = nt; d->m[0] = d->m[1] = d->m[2] = 0; }
        d->sa = one ? cone((const double (*)[3])N + d->t0, d->t1 - d->t0, a) : 1;
    }
    while (out < ns) {
        int b = -1, n, g, first = out; double x = -1e300, A[3], s, cost;
        for (int i = 0; i < ns; i++) if (!done[i]) { const double *m = D[i].m, l = m[0] * m[0] + m[1] * m[1] + m[2] * m[2], y = l > 0 ? (m[0] * last[0] + m[1] * last[1] + m[2] * last[2]) / __builtin_sqrt(l) : 0; if (y > x) { x = y; b = i; } }
        done[b] = 1; order[out++] = b; n = D[b].n; s = D[b].s; g = D[b].t1 - D[b].t0; memcpy(G, N + D[b].t0, sizeof *G * (size_t)g); memcpy(A, D[b].m, sizeof A); cost = n * s * (1 + D[b].sa) / 2;
        double L[3], H[3]; memcpy(L, D[b].lo, sizeof L); memcpy(H, D[b].hi, sizeof H);
        for (;;) {
            double l = A[0] * A[0] + A[1] * A[1] + A[2] * A[2], best = -1e300, a[3]; int w = -1; l = l > 0 ? 1 / __builtin_sqrt(l) : 0;
            for (int i = 0; i < ns; i++) {
                if (done[i] || n + D[i].n > vmax) continue;
                double z = 1, f = D[i].s - s; const double q = half(L, H, D[i].lo, D[i].hi) - half(L, H, L, H); for (int j = D[i].t0; j < D[i].t1; j++) { const double y = (N[j][0] * A[0] + N[j][1] * A[1] + N[j][2] * A[2]) * l; if (y < z) z = y; }
                z -= far * q + (f < 0 ? -f : f); if (z > best) { best = z; w = i; }
            }
            if (w < 0) break;
            const int t = D[w].t1 - D[w].t0; memcpy(G + g, N + D[w].t0, sizeof *G * (size_t)t);
            const double s1 = D[w].s > s ? D[w].s : s, c1 = (n + D[w].n) * s1 * (1 + (one ? cone((const double (*)[3])G, g + t, a) : 1)) / 2;
            if (c1 - cost > D[w].n * (D[w].s * (1 + D[w].sa) / 2 + fixed / vmax * fill)) break;
            g += t; s = s1; cost = c1; n += D[w].n; done[w] = 1; order[out++] = w; for (int k = 0; k < 3; k++) { A[k] += D[w].m[k]; if (D[w].lo[k] < L[k]) L[k] = D[w].lo[k]; if (D[w].hi[k] > H[k]) H[k] = D[w].hi[k]; }
        }
        size[nb++] = out - first; memcpy(last, A, sizeof last);
    }
    const bt_t z = { D, (const double (*)[3])N, G, fixed, wide, vmax, one };
    nb = settle(&z, nb, order, size);
    free(N); free(G); free(D); free(done); return nb;
}
/* the direction word's numbers for the n positions of a batch's strips (first[i]: i starts one), about the centre c: the cone of the triangles' normals, as bytes: axis, |axis| sine, |axis| offset / r, rounded up; 0 0 0 127 127: never */
void away(int n, const float (*v)[3], const unsigned char *first, const double *c, double r, signed char *o) {
    double N[64][3], P[64], A[3]; int m = 0;
    for (int i = 0, e; i < n; i = e) { for (e = i + 1; e < n && !first[e]; e++) {}
        for (int j = i; j + 2 < e; j++) { double q[1][3]; float t[3][3]; memcpy(t, v + j, sizeof t); if (!normals(3, (const float (*)[3])t, q)) continue;
            const double s = (j - i) & 1 ? -1 : 1; P[m] = 0; for (int k = 0; k < 3; k++) { N[m][k] = q[0][k] * s; P[m] += N[m][k] * (c[k] - v[j][k]); } m++; } }
    o[0] = o[1] = o[2] = 0; o[3] = o[4] = 127;
    if (!m || cone((const double (*)[3])N, m, A) >= 1) return;
    double l = 0, d = 2, h = 0; int q[3];
    for (int k = 0; k < 3; k++) { q[k] = (int)__builtin_floor(A[k] * 127 + .5); l += q[k] * q[k]; }
    l = __builtin_sqrt(l);
    for (int i = 0; i < m; i++) { const double x = (N[i][0] * q[0] + N[i][1] * q[1] + N[i][2] * q[2]) / l; if (x < d) d = x; if (P[i] > h) h = P[i]; }
    if (!(d > 0)) return;
    const double s = __builtin_ceil(l * __builtin_sqrt(d < 1 ? 1 - d * d : 0) + .01), f = __builtin_ceil(l * h / r + .01);
    if (s > 126 || f > 126) return;
    for (int k = 0; k < 3; k++) o[k] = (signed char)q[k];
    o[3] = (signed char)s; o[4] = (signed char)f;
}
