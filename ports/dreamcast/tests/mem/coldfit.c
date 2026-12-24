/* Which 64 KiB page each function of .cold lies on, so that every stage's updates touch few pages (tests/mem/coldfit.py).
 * coldfit IN OUT SECONDS SEED: IN = "nf np ns keep", then per function "size page s0 .. s(ns-1)" (share of the stage's windows that run it, 0-255), then
 * per stage "base weight" (pages it needs anyway, 1/256; weight). OUT = one page per function.
 * A stage needs a page as often as the page's most frequent function; cost = pages needed beyond KEEP, and a little for every page. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define PG 65536
static int nf, np, ns, keep, *size, *page, *fill, *base, *weight; static unsigned char *sh; static int *mx, *sum;   /* mx[p][s]: page p's highest share */
static int *list, *cnt, *at;                                     /* functions of each page, place in its list */
static int cap;
static double exc(int s, int w) { double x = w / 256.0 - keep; return weight[s] / 256.0 * ((x > 0 ? x + 0.05 * x * x : 0) + 0.02 * w / 256.0); }
static unsigned long long r = 88172645463325252ull; static unsigned rnd(void) { r ^= r << 13; r ^= r >> 7; r ^= r << 17; return (unsigned)(r >> 16); }
static void top(int p, int out, int in, int *t) {                /* the page's highest shares without `out`, with `in` */
    memset(t, 0, sizeof *t * ns);
    for (int k = 0; k < cnt[p]; k++) { int f = list[p * cap + k]; if (f == out) continue; const unsigned char *q = sh + (size_t)f * ns; for (int s = 0; s < ns; s++) if (q[s] > t[s]) t[s] = q[s]; }
    if (in >= 0) { const unsigned char *q = sh + (size_t)in * ns; for (int s = 0; s < ns; s++) if (q[s] > t[s]) t[s] = q[s]; }
}
static void put(int f, int p) { at[f] = cnt[p]; list[p * cap + cnt[p]++] = f; page[f] = p; fill[p] += size[f]; }
static void take(int f) { int p = page[f], l = list[p * cap + --cnt[p]]; list[p * cap + at[f]] = l; at[l] = at[f]; fill[p] -= size[f]; }
int main(int c, char **v) {
    FILE *i = fopen(v[1], "r"); if (c < 5 || !i || fscanf(i, "%d %d %d %d", &nf, &np, &ns, &keep) != 4) return 1;
    double secs = atof(v[3]); r += 7919ull * atoi(v[4]); cap = nf;
    size = calloc(nf, 4); page = calloc(nf, 4); at = calloc(nf, 4); sh = calloc(nf, ns); base = calloc(ns, 4); weight = calloc(ns, 4); fill = calloc(np, 4); cnt = calloc(np, 4);
    list = malloc((size_t)np * cap * 4); mx = calloc(np * ns, 4); sum = calloc(ns, 4);
    for (int f = 0; f < nf; f++) { int p; if (fscanf(i, "%d %d", &size[f], &p) != 2) return 1; for (int s = 0; s < ns; s++) { int x; if (fscanf(i, "%d", &x) != 1) return 1; sh[(size_t)f * ns + s] = (unsigned char)x; } put(f, p); }
    for (int s = 0; s < ns; s++) if (fscanf(i, "%d %d", &base[s], &weight[s]) != 2) return 1;
    double cost = 0;
    for (int p = 0; p < np; p++) { top(p, -1, -1, mx + p * ns); for (int s = 0; s < ns; s++) sum[s] += mx[p * ns + s]; if (fill[p] > PG) return printf("page %d holds %d bytes\n", p, fill[p]), 1; }
    for (int s = 0; s < ns; s++) { sum[s] += base[s]; cost += exc(s, sum[s]); }
    printf("start %.3f\n", cost);
    int *a = malloc(ns * 4), *b = malloc(ns * 4), *best = malloc(nf * 4); double low = cost, T0 = 0.004, T = T0; memcpy(best, page, nf * 4);
    time_t t0 = time(0); long n = 0, ok = 0;
    for (;; n++) {
        if (!(n & 1023)) { double x = difftime(time(0), t0) / secs; if (x >= 1) break; T = T0 * pow(0.002, x); }
        int f = rnd() % nf, p = page[f], q, g = -1;
        if (rnd() & 1) { int s = rnd() % ns, h; for (int k = 0; k < 20 && !sh[(size_t)f * ns + s]; k++) f = rnd() % nf; p = page[f]; h = f; for (int k = 0; k < 40; k++) { h = rnd() % nf; if (page[h] != p && sh[(size_t)h * ns + s] > 200) break; } q = page[h]; }
        else q = rnd() % np;
        if (q == p) continue;
        if (fill[q] + size[f] > PG) {
            for (int k = 0; k < 12; k++) { if (!cnt[q]) break; int h = list[q * cap + rnd() % cnt[q]]; if (fill[q] + size[f] - size[h] <= PG && fill[p] + size[h] - size[f] <= PG) { g = h; break; } }
            if (g < 0) continue;
        }
        top(p, f, g, a); top(q, g, f, b);
        double nc = 0; for (int s = 0; s < ns; s++) nc += exc(s, sum[s] - mx[p * ns + s] - mx[q * ns + s] + a[s] + b[s]);
        if (nc > cost && exp((cost - nc) / T) * 4294967296.0 < rnd()) continue;
        for (int s = 0; s < ns; s++) sum[s] += a[s] + b[s] - mx[p * ns + s] - mx[q * ns + s];
        memcpy(mx + p * ns, a, ns * 4); memcpy(mx + q * ns, b, ns * 4);
        take(f); if (g >= 0) { take(g); put(g, p); } put(f, q); cost = nc; ok++;
        if (cost < low - 1e-9) { low = cost; memcpy(best, page, nf * 4); }
    }
    printf("end %.3f, %ld moves tried, %ld taken\n", low, n, ok);
    FILE *o = fopen(v[2], "w"); for (int f = 0; f < nf; f++) fprintf(o, "%d\n", best[f]); return fclose(o);
}
