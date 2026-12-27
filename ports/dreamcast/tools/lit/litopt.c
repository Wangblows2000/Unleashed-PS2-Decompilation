/* litopt: which literal lies in which word of the pools, so that a run misses fewer operand cache lines (tools/litpack.py).
 *
 * stdin (u32): N, then per word: address, lowest and highest address its loads reach, class, id of its value (0: none); then E and
 * per event: time, word. Class: 0 stays where it is, 1 may move, 2 free (nobody reads it). stdout: per word the address its loads
 * read from now on.
 * Expected misses of a line: an event misses with 1 - exp(-t / TAU), t = instructions since the last event of the line.
 * Steps, each only when it lowers the sum: loads of equal values share a word (the other gets free); two words change places. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned u;
typedef struct { u at, lo, hi, cl, id, n, to; u *t; double w; } word;
static word *W;
static float *P;
#define PN 65536
static u in(void) { u x; if (fread(&x, 4, 1, stdin) != 1) exit(2); return x; }
static double cost(const int *m, int n, int skip, int add) {
    const u *p[10], *e[10]; int k = 0; u last = 0; double c = 0; int first = 1;
    for (int i = 0; i < n + 1; i++) {
        const int x = i < n ? m[i] : add;
        if (x < 0 || (i < n && x == skip) || !W[x].n) continue;
        p[k] = W[x].t; e[k++] = W[x].t + W[x].n;
    }
    while (k) {
        int b = 0;
        for (int i = 1; i < k; i++) if (*p[i] < *p[b]) b = i;
        const u t = *p[b]++, g = t - last;
        if (p[b] == e[b]) { k--; p[b] = p[k]; e[b] = e[k]; }
        c += first || g >= PN ? 1 : P[g]; first = 0; last = t;
    }
    return c;
}
static u *ls; static int L; static int (*mem)[8]; static double *lc;
static int find(u l) { int a = 0, b = L; while (a < b) { const int m = (a + b) / 2; if (ls[m] < l) a = m + 1; else b = m; } return a; }
static int cu(const void *a, const void *b) { const u x = *(const u *)a, y = *(const u *)b; return x < y ? -1 : x > y; }
static int cw(const void *a, const void *b) { const int i = *(const int *)a, j = *(const int *)b; return W[i].w < W[j].w ? 1 : W[i].w > W[j].w ? -1 : i - j; }
int main(int ac, char **av) {
    const double tau = ac > 1 ? atof(av[1]) : 8000, eps = 0.01;
    const u N = in();
    u M = N;                                                /* + one free word per shared one */
    W = calloc(2 * (size_t)N + 1, sizeof *W); P = malloc(PN * sizeof *P); ls = malloc(4 * N);
    for (int i = 0; i < PN; i++) P[i] = 1 - exp(-i / tau);
    for (u i = 0; i < N; i++) { W[i].at = in(); W[i].lo = in(); W[i].hi = in(); W[i].cl = in(); W[i].id = in(); W[i].to = i; ls[i] = W[i].at >> 5; }
    const u E = in(); u *ev = malloc(8 * (size_t)E + 1);
    if (fread(ev, 8, E, stdin) != E) return 2;
    for (u i = 0; i < E; i++) W[ev[2 * i + 1]].n++;
    for (u i = 0; i < N; i++) if (W[i].n) { W[i].t = malloc(4 * W[i].n); W[i].n = 0; }
    for (u i = 0; i < E; i++) { word *w = &W[ev[2 * i + 1]]; w->t[w->n++] = ev[2 * i]; }
    qsort(ls, N, 4, cu);
    for (u i = 0; i < N; i++) if (!i || ls[i] != ls[L - 1]) ls[L++] = ls[i];
    mem = malloc(L * sizeof *mem); memset(mem, 255, L * sizeof *mem); lc = malloc(L * sizeof *lc);
    for (u i = 0; i < N; i++) mem[find(W[i].at >> 5)][W[i].at >> 2 & 7] = i;
    double sum = 0, was;
    for (int i = 0; i < L; i++) sum += lc[i] = cost(mem[i], 8, -1, -1);
    was = sum;
    int *o = malloc(N * sizeof *o), no = 0;
    for (u i = 0; i < N; i++) if (W[i].n) { W[i].w = cost(0, 0, -1, i); o[no++] = i; }
    qsort(o, no, sizeof *o, cw);
    u shared = 0, moved = 0;
    for (int pass = 0; pass < 4; pass++) {
        u ch = 0;
        for (int z = 0; z < no; z++) {
            const int x = o[z]; word *w = &W[x];
            if (w->cl != 1 || w->to != (u)x || !w->n) continue;
            const int a = find(w->at >> 5), xs = w->at >> 2 & 7;
            double best = eps, less = lc[a] - cost(mem[a], 8, x, -1); int bl = -1, bs = 0, share = 0;
            if (less <= eps) continue;                      /* its line is needed as often without it */
            for (int l = find(w->lo >> 5); l < L && ls[l] <= w->hi >> 5; l++) {
                if (l == a ? !w->id : lc[l] <= 0) continue;
                double more = -1;                           /* line l with x's events too */
                for (int s = 0; s < 8; s++) {
                    const int y = mem[l][s]; const u ad = ls[l] * 32 + 4 * s;
                    if (y < 0 || y == x || ad < w->lo || ad > w->hi) continue;
                    if (w->id && W[y].id == w->id && W[y].cl != 2) {   /* the same value: read that one */
                        if (l == a) continue;
                        if (more < 0) more = cost(mem[l], 8, -1, x) - lc[l];
                        if (less - more > best) { best = less - more; bl = l; bs = s; share = 1; }
                    } else if (l != a && W[y].cl && w->at >= W[y].lo && w->at <= W[y].hi) {
                        int A[8], B[8]; double g;
                        if (!W[y].n) { if (more < 0) more = cost(mem[l], 8, -1, x) - lc[l]; g = less - more; }
                        else { memcpy(A, mem[a], sizeof A); memcpy(B, mem[l], sizeof B); A[xs] = y; B[s] = x; g = lc[a] + lc[l] - cost(A, 8, -1, -1) - cost(B, 8, -1, -1); }
                        if (g > best) { best = g; bl = l; bs = s; share = 0; }
                    }
                }
            }
            if (bl < 0) continue;
            word *y = &W[mem[bl][bs]]; ch++;
            if (share) {
                u *t = malloc(4 * (w->n + y->n)), i = 0, j = 0, k = 0;
                while (i < w->n || j < y->n) t[k++] = j >= y->n || (i < w->n && w->t[i] <= y->t[j]) ? w->t[i++] : y->t[j++];
                y->t = t; y->n = k; w->to = y - W; w->n = 0; shared++;
                if (w->lo > y->lo) y->lo = w->lo;
                if (w->hi < y->hi) y->hi = w->hi;
                W[M] = (word){ .at = w->at, .hi = ~0u, .cl = 2, .to = M };   /* the word x lay in is free */
                mem[a][xs] = M++;
            } else {
                const u p = w->at; w->at = y->at; y->at = p; mem[a][xs] = y - W; mem[bl][bs] = x; moved++;
            }
            sum -= lc[a] + lc[bl]; lc[a] = cost(mem[a], 8, -1, -1); lc[bl] = cost(mem[bl], 8, -1, -1); sum += lc[a] + lc[bl];
        }
        if (!ch) break;
    }
    fprintf(stderr, "litopt: %u words, %u events, lines missed %.0f -> %.0f (%.1f %%): %u words moved, %u loads' words shared\n", N, E, was, sum, 100 * (was - sum) / (was ? was : 1), moved, shared);
    for (u i = 0; i < N; i++) { u k = i; while (W[k].to != k) k = W[k].to; fwrite(&W[k].at, 4, 1, stdout); }
    return 0;
}
