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
