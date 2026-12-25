/* coldreplay.py's Replay (load, play with --storm, --passes) in C for the searches of coldrepack.py: about 100 times as fast, same counts (coldrepack.py
 * compares both on the order it starts from and stops if they differ). Names as there. */
#include <string.h>
enum { N = 25, SPARE = 6, HEAD = 22, PG = 65536, MP = 4096, NONE = -1, PS0 = 16, PS1 = 2, PS2 = 8, PS3 = 4 };
static int fr[N], pin[N], ref[N], ld[N], hand, gen, where[MP], vic[256], nv, slots, l2, disc, win[MP], used[MP], born[MP], lost[MP], flip, vu0, vu1;
static int invic(int p) { for (int k = 0; k < nv; k++) if (vic[k] == p) return k; return -1; }
static void touch(int pg) {
    int i = where[pg], k;
    if (i >= 0) { if (ld[i] != gen) ld[i] = gen, ref[i] = 1; return; }
    for (k = 0; k < 4 * N; k++) {
        i = hand; hand = (i + 1) % N;
        if (pin[i]) continue;
        if (fr[i] == NONE) break;
        if (ref[i]) { ref[i] = 0; continue; }
        if (ld[i] == gen && k < 2 * N) continue;
        break;
    }
    int o = fr[i];
    if (o != NONE) {
        where[o] = -1; if (ld[i] == gen) gen++;
        if (o >= HEAD) {
            k = invic(o); if (k >= 0) { memmove(vic + k, vic + k + 1, sizeof *vic * (nv - k - 1)); nv--; }
            vic[nv++] = o; if (nv > slots) memmove(vic, vic + 1, sizeof *vic * --nv);
        }
    }
    if (pg < HEAD || invic(pg) >= 0) l2++; else disc++;
    win[pg]++; fr[i] = pg; where[pg] = i; ref[i] = 1; ld[i] = gen;
}
static int trade(int hot, const int *cand, int n) {
    int i = -1; for (int k = 0; k < n; k++) if (flip - born[fr[cand[k]]] >= 8) { i = cand[k]; break; }
    if (i < 0) return 0;
    if (where[hot] < 0) touch(hot);
    if (pin[i] && fr[i] != hot) { pin[i] = 0; lost[fr[i]] = flip; }
    pin[where[hot]] = 1; born[hot] = flip; return 1;
}
static int top(int least, int *h, int *cnt) {                    /* the six pages with the most page-ins, ties: the higher page first */
    int n = 0;
    for (int p = MP - 1; p >= 0; p--) if (win[p] >= least) {
        int k = n < 6 ? n++ : 6; while (k && cnt[k - 1] < win[p]) { if (k < 6) h[k] = h[k - 1], cnt[k] = cnt[k - 1]; k--; }
        if (k < 6) h[k] = p, cnt[k] = win[p];
    }
    return n;
}
static int pageof(int u, const int *page) { return u < 0 ? 255 - u : page[u]; }
/* at: play day night pt menu vu1_play vu1_play_end next rare; off: load and play of each stretch; out: copies, disc of each load and play */
void replay(int plays, const int *night, const int *off, const int *ms, const int *u, const int *page, const int *at, int nslots, int passes, int *out) {
    for (int i = 0; i < N; i++) fr[i] = NONE, pin[i] = ref[i] = 0, ld[i] = -1;
    memset(where, -1, sizeof where); hand = gen = nv = 0; slots = nslots; vu0 = at[5] / PG; vu1 = (at[6] - 1) / PG;
    for (int s = 0; s < plays; s++) {
        int a = off[2 * s], b = off[2 * s + 1], c = off[2 * s + 2], last = -1;
        memset(win, 0, sizeof win); memset(pin, 0, sizeof pin);
        for (int p = at[7] / PG > HEAD ? at[7] / PG : HEAD; p <= (at[8] - 1) / PG; p++) if (where[p] < 0 && invic(p) < 0) touch(p);
        l2 = disc = 0;
        for (int k = a; k < b; k++) { int p = pageof(u[k], page); if (p != last) touch(p); last = p; }
        out[4 * s] = l2; out[4 * s + 1] = disc;
        int want[64], nw = 0, lo = MP, hi = MP; char in[MP] = {0};
        for (int k = b; k < c; k++) { int p = pageof(u[k], page); if (p >= 256 && p < 288 && p < lo) lo = p; if (p >= 288 && p < hi) hi = p; }
        if (lo < MP) want[nw++] = lo; if (hi < MP) want[nw++] = hi;
        for (int p = vu0; p <= vu1 && p < vu0 + 3; p++) want[nw++] = p;
        for (int k = 0; k < nw; k++) in[want[k]] = 1;
        int r[3][2] = {{at[0], at[1]}, {night[s] ? at[2] : at[1], night[s] ? at[3] : at[2]}, {at[3], at[4]}};
        for (int g = 0; g < 3; g++) for (int p = r[g][0] / PG; p < (r[g][1] + PG - 1) / PG && nw < 64; p++) if (!in[p]) in[p] = 1, want[nw++] = p;
        int np = 0; for (int k = 0; k < nw && np + SPARE < N; k++) { touch(want[k]); pin[where[want[k]]] = 1; np = 0; for (int i = 0; i < N; i++) np += pin[i]; }
        l2 = disc = 0; memset(win, 0, sizeof win); memset(used, 0, sizeof used); int swaps = 0, ps_n = 0, ps_gen = gen, fg0 = gen, fg1 = gen, t0 = b < c ? ms[b] : 0, t = -1; flip = 0; last = -1;
        for (int k = 0; k < MP; k++) born[k] = lost[k] = -99;
        for (int k = b; k < c; k++) {
            static int st[1 << 16]; int n0 = 0, e = k, p;                     /* the pages of a step, without the repeats of one page in a row */
            for (; e < c && ms[e] == ms[k]; e++) { p = pageof(u[e], page); if (p != last && n0 < 1 << 16) st[n0++] = p; last = p; }
            if (n0) {
                t = ms[k]; flip++;
                if (flip % PS3 == 0) { if (gen == fg0) gen++; fg1 = fg0; fg0 = gen; }
                if (flip % PS2 == 0) ps_n = 0, ps_gen = gen;
                if (t - t0 >= 2000) {
                    int h[7], cn[7], n = top(4, h, cn);
                    for (int j = 0; j < n && swaps < 12; j++) {
                        if (h[j] >= 320 || (where[h[j]] >= 0 && pin[where[h[j]]]) || flip - lost[h[j]] < 8) continue;
                        if (where[h[j]] < 0) touch(h[j]);
                        int cool = -1, cu = 99;
                        for (int i = 0; i < N; i++) if (pin[i] && (fr[i] < HEAD || (fr[i] >= vu0 && fr[i] <= vu1 && !used[fr[i]]))) { int x = __builtin_popcount(used[fr[i]]); if (x < cu) cu = x, cool = i; }
                        if (cool < 0 || cu > (cn[j] >= 48 ? 2 : cn[j] >= 12) || !trade(h[j], &cool, 1)) break;
                        swaps++;
                    }
                    memset(win, 0, sizeof win); memset(used, 0, sizeof used); t0 = t; ps_n = 0; ps_gen = gen;
                }
            }
            k = e - 1;
            for (int z = 0; z < n0 * passes; z++) {
            p = st[z % n0]; used[p] |= 1 << (t - t0) / 250; int x = l2 + disc; touch(p); ps_n += l2 + disc - x;
            if (ps_n < PS0) continue;
            int old = ps_gen < fg1 ? ps_gen : fg1, h[7], cn[7], n = top(PS1, h, cn);
            for (int j = 0; j < n; j++) {
                if ((where[h[j]] >= 0 && pin[where[h[j]]]) || flip - lost[h[j]] < 8) continue;
                int cand[N], m = 0;
                for (int i = 0; i < N; i++) if (pin[i] && ld[i] < old) { int q = m++; while (q && ld[cand[q - 1]] > ld[i]) cand[q] = cand[q - 1], q--; cand[q] = i; }
                if (!trade(h[j], cand, m)) break;
                swaps++; win[h[j]] = 0;
            }
            ps_n = 0; ps_gen = gen;
            }
        }
        out[4 * s + 2] = l2; out[4 * s + 3] = disc;
    }
}
