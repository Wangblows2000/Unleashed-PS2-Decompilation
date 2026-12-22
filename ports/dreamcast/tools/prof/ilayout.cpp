// ilayout: placement search for the SH7750's direct-mapped caches (instruction 8 KiB, operand 16 KiB, 32-byte lines)
// over cache simulator traces. Host tool of tools/prof/order_text.py.
//
// usage: ilayout UNITS SECONDS SEED TRC DTR [TRC DTR ...]  > "group name address" lines in the order found
//   UNITS lines: "old_start size new_start name group slack" (hex hex hex string int, free lines behind it): the movable functions and .bss objects;
//   every other address stays where it is. new_start = start placement (contiguous per group, 32-byte aligned).
// Only one bus line size and direct mapping matter, so each cache set is independent: a set's cost is the number of
// times the referenced line changes in the time-ordered references of the lines mapped to it (+ WB per dirty victim).
// A move swaps two segments of whole units of equal length within a group, so nothing else shifts, and only the sets the
// two segments cover are merged and counted again. Simulated annealing.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
typedef uint64_t u64; typedef uint32_t u32;
static const double WB = 0.5;
struct Unit { u32 old, size, line, n; string name; int grp; vector<pair<u32, int>> ib, db; };   // line = placed line address
struct Block { int unit; u32 off; vector<u64> ref; };                  // ref = time << 32 | id << 1 | write
struct Cache { u32 sets; vector<Block> b; vector<vector<u64>> st; vector<double> cost; };
static vector<Unit> U; static Cache C[2];
static int find(u32 a) { int l = 0, h = (int)U.size() - 1, r = -1; while (l <= h) { int m = (l + h) / 2; if (U[m].old <= a) { r = m; l = m + 1; } else h = m - 1; } return r >= 0 && a < U[r].old + U[r].size ? r : -1; }
static double count(const vector<u64>& s) {
    double c = 0; u32 cur = ~0u; bool dirty = false;
    for (u64 e : s) { u32 id = (u32)e >> 1; if (id != cur) { c += 1 + (dirty ? WB : 0); cur = id; dirty = false; } dirty |= e & 1; }
    return c; }
static u64 now_t;
static unordered_map<u64, int> ids[2];
static void ref(int k, u32 a, bool w) {
    static u32 last[2] = { ~0u, ~0u }; static int lastu[2];
    int u = (a >> 5) == (last[k] >> 5) ? (lastu[k] >= 0 && a >= U[lastu[k]].old && a < U[lastu[k]].old + U[lastu[k]].size ? lastu[k] : find(a)) : find(a);
    last[k] = a; lastu[k] = u;
    u32 off = u >= 0 ? (a - U[u].old) >> 5 : a >> 5;
    auto r = ids[k].emplace((u64)(u + 1) << 32 | off, (int)C[k].b.size());
    if (r.second) { C[k].b.push_back({ u, off, {} }); if (u >= 0) (k ? U[u].db : U[u].ib).push_back({ off, r.first->second }); }
    int id = r.first->second; auto& v = C[k].b[id].ref;
    static int prev[2] = { -1, -1 };
    if (prev[k] == id && !v.empty()) { v.back() |= w; return; }
    prev[k] = id; v.push_back(now_t++ << 32 | (u32)id << 1 | w); }
static u32 setOf(int k, const Block& b) { return ((b.unit < 0 ? b.off : U[b.unit].line + b.off)) & (C[k].sets - 1); }
int main(int c, char **v) {
    FILE *f = fopen(v[1], "r"); char ln[400], nm[300]; u32 a, z, nw; int g, slack;
    while (fgets(ln, sizeof ln, f)) if (sscanf(ln, "%x %x %x %299s %d %d", &a, &z, &nw, nm, &g, &slack) == 6) U.push_back({ a, z, nw >> 5, ((z + 31) >> 5) + slack, nm, g, {}, {} });
    fclose(f); sort(U.begin(), U.end(), [](const Unit& x, const Unit& y) { return x.old < y.old; });
    const int K = getenv("ILAYOUT_SAMPLE") ? atoi(getenv("ILAYOUT_SAMPLE")) : 1;   // search on every K-th slice of the traces
    C[0].sets = 256; C[1].sets = 512; u64 ninstr = 0;
    for (int i = 4; i + 1 < c; i += 2) {
        u32 p[2]; f = fopen(v[i], "rb");
        long n = 0; while (fread(p, 4, 2, f) == 2) { if (!p[1] || (n++ / 20000) % K) continue; ninstr += p[1] / 2; for (u32 x = p[0]; x < p[0] + p[1]; x += 4) ref(0, x, false); ref(0, p[0] + p[1] - 2, false); }
        fclose(f); if ((f = fopen(v[i + 1], "rb"))) { n = 0; while (fread(p, 4, 1, f) == 1) if (!((n++ / 50000) % K)) ref(1, p[0] & ~3u, p[0] & 1); fclose(f); } }
    auto rebuild = [&]() { double tot[2] = { 0, 0 }; for (int k = 0; k < 2; k++) { C[k].st.assign(C[k].sets, {}); C[k].cost.assign(C[k].sets, 0);
        for (auto& b : C[k].b) { auto& s = C[k].st[setOf(k, b)]; s.insert(s.end(), b.ref.begin(), b.ref.end()); }
        for (u32 s = 0; s < C[k].sets; s++) { sort(C[k].st[s].begin(), C[k].st[s].end()); tot[k] += C[k].cost[s] = count(C[k].st[s]); } } return pair<double, double>(tot[0], tot[1]); };
    // the ELF's own layout, exact: lines of the old addresses
    { double o[2]; for (int k = 0; k < 2; k++) { vector<vector<u64>> st(C[k].sets); unordered_map<u32, u32> lid;   // two units can share an old line: same id
        for (auto& b : C[k].b) { u32 l0 = b.unit < 0 ? b.off : (U[b.unit].old + (b.off << 5)) >> 5; u32 id = lid.emplace(l0, (u32)lid.size()).first->second; for (u64 e : b.ref) st[l0 & (C[k].sets - 1)].push_back((e & ~0xffffffffull) | id << 1 | (e & 1)); }
        o[k] = 0; for (auto& s : st) { sort(s.begin(), s.end()); o[k] += count(s); } }
      auto t = rebuild(); fprintf(stderr, "ilayout: %llu instructions, %zu units; I misses %.0f in the ELF -> %.0f at the start order; D cost (misses + %.1f write-backs) %.0f -> %.0f\n",
        (unsigned long long)ninstr, U.size(), o[0], t.first, WB, o[1], t.second); }
    int secs = atoi(v[2]); srand48(atoi(v[3])); int ng = 0; for (auto& u : U) ng = max(ng, u.grp + 1);
    vector<vector<int>> ord(ng); for (int i = 0; i < (int)U.size(); i++) ord[U[i].grp].push_back(i);
    for (auto& o : ord) sort(o.begin(), o.end(), [](int x, int y) { return U[x].line < U[y].line; });
    double cost = 0; for (int k = 0; k < 2; k++) for (double x : C[k].cost) cost += x;
    double start = cost, T0 = cost / 4000, T = T0; time_t t0 = time(0); long it = 0, acc = 0; vector<vector<int>> bestOrd = ord; double best = cost;
    vector<char> mark[2]; for (int k = 0; k < 2; k++) mark[k].assign(C[k].b.size(), 0);
    struct Sv { int k; u32 s; vector<u64> st; double cost; }; vector<Sv> sv; 
    double frac = 0;
    vector<double> cum; double cs = 0; for (auto& u : U) { double w = 0; for (auto& p : u.ib) w += C[0].b[p.second].ref.size(); for (auto& p : u.db) w += C[1].b[p.second].ref.size(); cum.push_back(cs += sqrt(w) + 1); }   // busy units move more often
    vector<int> at(U.size()); auto index = [&](int g) { for (int k = 0; k < (int)ord[g].size(); k++) at[ord[g][k]] = k; }; for (int g2 = 0; g2 < ng; g2++) index(g2);
    while (true) { if (!(it++ & 63)) { frac = double(time(0) - t0) / max(secs, 1); if (frac >= 1) break; T = T0 * pow(0.002, frac); }
        int pu = (int)(lower_bound(cum.begin(), cum.end(), drand48() * cum.back()) - cum.begin()), gi = U[pu].grp; auto& o = ord[gi]; int n = (int)o.size(), r = at[pu]; if (n < 2) continue;
        // segment X = [i, i2), Y = [j, j2), equal lengths in lines, disjoint
        int i = r, i2 = i + 1; u32 lx = U[o[i]].n; int kx = lrand48() % 3; while (kx-- && i2 < n) lx += U[o[i2++]].n;
        int j = lrand48() % n, j2 = j; u32 ly = 0; if (j >= i && j < i2) continue;
        while (ly < lx && j2 < n && !(j2 >= i && j2 < i2)) ly += U[o[j2++]].n;
        bool adj = false;
        if (ly != lx) { if (lrand48() % 3) continue; if (i + 1 >= n) continue; i2 = i + 1; j = i2; j2 = j + 1; adj = true; if (U[o[i]].n + U[o[j]].n > 300) continue; }  // neighbours swap: the pair's range only
        if (!adj && j < i) { swap(i, j); swap(i2, j2); }
        vector<int> mv; vector<u32> nl; u32 bx = U[o[i]].line, by = U[o[j]].line, x;
        if (adj) { mv = { o[i], o[j] }; nl = { bx + U[o[j]].n, bx }; }
        else { x = by; for (int k = i; k < i2; k++) mv.push_back(o[k]), nl.push_back(x), x += U[o[k]].n; x = bx; for (int k = j; k < j2; k++) mv.push_back(o[k]), nl.push_back(x), x += U[o[k]].n; }
        double d = 0; sv.clear(); vector<u32> ol; for (int u : mv) ol.push_back(U[u].line);
        for (int k = 0; k < 2; k++) {
            vector<vector<int>> add(0); unordered_map<u32, vector<int>> ad; unordered_map<u32, char> touch;
            for (size_t q = 0; q < mv.size(); q++) for (auto& p : k ? U[mv[q]].db : U[mv[q]].ib) { u32 so = (ol[q] + p.first) & (C[k].sets - 1), sn = (nl[q] + p.first) & (C[k].sets - 1); if (so == sn) continue; mark[k][p.second] = 1; touch[so] = 1; touch[sn] = 1; ad[sn].push_back(p.second); }
            for (auto& t : touch) { u32 s = t.first; vector<u64> in, out; auto q = ad.find(s); if (q != ad.end()) { for (int b : q->second) in.insert(in.end(), C[k].b[b].ref.begin(), C[k].b[b].ref.end()); if (q->second.size() > 1) sort(in.begin(), in.end()); }
                auto& st = C[k].st[s]; out.reserve(st.size() + in.size()); size_t w = 0;
                for (u64 e : st) { if (mark[k][(u32)e >> 1]) continue; while (w < in.size() && in[w] < e) out.push_back(in[w++]); out.push_back(e); }
                while (w < in.size()) out.push_back(in[w++]);
                double nc = count(out); d += nc - C[k].cost[s]; sv.push_back({ k, s, move(st), C[k].cost[s] }); st = move(out); C[k].cost[s] = nc; }
            for (size_t q = 0; q < mv.size(); q++) for (auto& p : k ? U[mv[q]].db : U[mv[q]].ib) mark[k][p.second] = 0; }
        if (d <= 0 || drand48() < exp(-d / T)) {
            for (size_t q = 0; q < mv.size(); q++) U[mv[q]].line = nl[q];
            if (adj) swap(o[i], o[j]); else { vector<int> t(o.begin() + j, o.begin() + j2); t.insert(t.end(), o.begin() + i2, o.begin() + j); t.insert(t.end(), o.begin() + i, o.begin() + i2); copy(t.begin(), t.end(), o.begin() + i); }
            // unequal counts of units in X and Y: the middle keeps its lines (equal lengths), only the index order moves
            index(gi); cost += d; acc++; if (cost < best) { best = cost; bestOrd = ord; } }
        else for (auto& s : sv) { C[s.k].st[s.s] = move(s.st); C[s.k].cost[s.s] = s.cost; } }
    for (auto& o : bestOrd) { if (o.empty()) continue; u32 x = ~0u; for (int u : o) x = min(x, U[u].line); for (int u : o) U[u].line = x, x += U[u].n; }
    auto t = rebuild(); fprintf(stderr, "ilayout: seed %s: %ld moves, %ld taken; cost %.0f -> %.0f; I misses %.0f (%.2f%% of instructions), D cost %.0f\n", v[3], it, acc, start, t.first + t.second, t.first, 100.0 * t.first / ninstr, t.second);
    for (int k = 0; k < ng; k++) for (int u : bestOrd[k]) printf("%d %s %x\n", k, U[u].name.c_str(), U[u].line << 5);
    return 0; }
