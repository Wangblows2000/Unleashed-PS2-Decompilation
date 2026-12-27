// looporder.py's search: annealing over the order and the round of each instruction
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <chrono>
#include <random>
#include <vector>
#include <algorithm>
struct In { int unit, lat, lock, st, last, ir, is, ar, ad, add; std::vector<int> s, d; int ptr0 = 0; std::vector<int> want; };
enum { FE, LS, EX, MT, BR, CO };
static int n, step_[16]; static bool fr_[54]; static std::vector<In> I;
struct El { int i, s; };		// instruction (-1: DT, -2: the branch), rounds behind the newest vertex
typedef std::vector<El> Ord;
// what each source must hold: the writer (instruction) in one vertex's own order
static void wants()
{
	int w[54]; for (int& x : w) x = -1;
	int off[16] = { 0 };
	for (int k = 0; k < n; k++) {
		In& x = I[k]; x.want.clear();
		for (int r : x.s) x.want.push_back(w[r]);
		if (x.ar >= 0) x.ptr0 = off[x.ar] + x.ad;
		if (x.ir >= 0) off[x.ir] += x.is;
		for (int r : x.d) w[r] = k;
	}
	for (int r = 0; r < 16; r++) if (step_[r] != -9999 && off[r] != step_[r]) { printf("pointer r%d moves %d a vertex, not %d\n", r, off[r], step_[r]); exit(1); }
}
static int deep;
static bool valid(const Ord& o)
{
	int mx = 0; for (auto& e : o) mx = std::max(mx, e.s);
	if (mx > deep) return false;
	for (auto& e : o) if (e.i >= 0 && I[e.i].last && e.s != mx) return false;
	struct V { int w, v; } reg[54]; for (auto& r : reg) r = { -1, -99 };
	long p[16] = { 0 };
	const int R = 2 * mx + 3;
	for (int r = 0; r < R; r++) for (auto& e : o) {
		if (e.i == -2) { if (reg[48].w != -5) return false; continue; }
		if (e.i == -1) { reg[48] = { -5, r }; continue; }
		const int v = r - e.s; if (v < 0) continue;		// (left out in the rounds before the loop)
		const In& x = I[e.i];
		if (x.ar >= 0 && step_[x.ar] != -9999 && p[x.ar] + x.ad != (long)v * step_[x.ar] + x.ptr0) return false;
		for (size_t k = 0; k < x.s.size(); k++) {
			const int q = x.s[k]; if (fr_[q]) continue;
			if (x.want[k] < 0) { if (reg[q].w >= 0 || reg[q].w == -5) return false; }	// a constant: never written
			else if (reg[q].w != x.want[k] || reg[q].v != v) return false;
		}
		if (x.ir >= 0) p[x.ir] += x.is;
		for (int q : x.d) reg[q] = { e.i, v };
	}
	return true;
}
static int cost(const Ord& o)		// cycles of 2 rounds in the steady state
{
	long rdy[54] = { 0 }, fe = 0, now = 0, li = 0, brT = 0, mark = 0; int lu = CO; bool br = false;
	for (int r = 0; r < 6; r++) {
		if (r == 4) mark = now;
		for (size_t k = 0; k < o.size(); k++) {
			const int i = o[k].i; int unit, lat = 1, lock = 0, st = 0; const std::vector<int> *s, *d; static const std::vector<int> T{ 48 }, C{ 53 }, N{};
			int inc = -1, ar = -1;
			if (i == -1) { unit = EX; s = &C; d = &T; static const std::vector<int> both{ 48, 53 }; d = &both; }
			else if (i == -2) { unit = BR; s = &T; d = &N; }
			else { const In& x = I[i]; unit = x.unit; lat = x.lat; lock = x.lock; st = x.st; s = &x.s; d = &x.d; inc = x.ir; ar = x.ar; }
			const bool pair = !(lu == CO || unit == CO || (lu == unit && lu != MT));
			long need = 0, l = 0; int c = 0;
			for (int q : *s) { long a = rdy[q]; if (st && q >= 16 && q < 48 && a) a--; need = std::max(need, a); }
			if (ar >= 0) need = std::max(need, rdy[ar]);
			if (i >= 0 && I[i].add) need = std::max(need, rdy[inc]);
			if (unit == FE && fe > need) need = fe;
			if (br && k == 0) { if (brT + 2 > now) l = brT + 2 - now; br = false; }
			if (pair && !l && need <= li) lu = CO;
			else { if (!pair) c = 1; else l += 1; lu = unit; long at = now + l - (pair ? 1 : 0); if (need > at) l += need - at; li = std::max(at, need); }
			if (i == -2) { br = true; brT = li; }
			for (int q : *d) rdy[q] = li + lat;
			if (inc >= 0) rdy[inc] = li + 1;
			if (lock) fe = li + lock;
			now += c + l;
		}
	}
	return (int)(now - mark);
}
int main()
{
	int seed, ms; if (scanf("%d %d %d", &n, &seed, &ms) != 3) return 1;
	for (int& x : step_) if (scanf("%d", &x) != 1) return 1;
	for (bool& x : fr_) { int v; if (scanf("%d", &v) != 1) return 1; x = v; }
	I.resize(n);
	for (auto& x : I) { int k; if (scanf("%d %d %d %d %d %d %d %d %d %d %d", &x.unit, &x.lat, &x.lock, &x.st, &x.last, &x.ir, &x.is, &x.ar, &x.ad, &x.add, &k) != 11) return 1;
		x.s.resize(k); for (int& q : x.s) if (scanf("%d", &q) != 1) return 1; if (scanf("%d", &k) != 1) return 1; x.d.resize(k); for (int& q : x.d) if (scanf("%d", &q) != 1) return 1; }
	wants();
	Ord o; for (int i = 0; i < n; i++) { if (i == n - 1) { o.push_back({ -1, 0 }); o.push_back({ -2, 0 }); } o.push_back({ i, 0 }); }
	deep = 0; if (!valid(o)) { printf("not valid in its own order\n"); return 1; }
	deep = getenv("DEEP") ? atoi(getenv("DEEP")) : 3;
	if (FILE* f = getenv("ORDER") ? fopen(getenv("ORDER"), "r") : NULL) {	// an order to start from: `instruction round` a line, as printed
		Ord h; El e; while (fscanf(f, "%d %d", &e.i, &e.s) == 2) h.push_back(e);
		fclose(f); if ((int)h.size() != (int)o.size() || !valid(h)) { printf("ORDER is not valid\n"); return 1; }
		o = h;
	}
	std::mt19937 g(seed); auto t0 = std::chrono::steady_clock::now();
	auto score = [](const Ord& q) { int m = 0; for (auto& e : q) m = std::max(m, e.s); return cost(q) * 1.0 + m * 0.3; };
	Ord best = o; double cur = score(o), bs = cur; const int first = cost(o); double fr = 0; long tr = 0;
	const int runs = 6;
	for (int run = 0; run < runs; run++) {
		Ord a = run & 1 ? best : o; cur = score(a);
		for (;;) {
			if (!(++tr & 255)) { fr = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / ms * runs - run; if (fr >= 1) break; }
			const double T = 5.0 * std::pow(0.03, fr < 0 ? 0 : fr);
			Ord b = a; const int m = (int)b.size(), x = g() % m;
			if (b[x].i == -2) continue;			// the branch stays before the last one
			const int dist = 1 + (int)(g() % (g() & 1 ? 3 : m)), dir = g() & 1 ? 1 : -1;
			int k = x; bool okv = true;
			for (int t = 0; t < dist; t++) {
				int y = k + dir;
				if (y < 0 || y >= m) {				// over the end: another round
					if (b[k].i < 0) { okv = false; break; }
					El e = b[k]; b.erase(b.begin() + k);
					if (y < 0) { e.s--; b.push_back(e); k = m - 1; } else { e.s++; b.insert(b.begin(), e); k = 0; }
				} else { std::swap(b[k], b[y]); k = y; }
			}
			if (!okv) continue;
			size_t q = 0; while (b[q].i != -2) q++;		// the branch back to its place
			El e = b[q]; b.erase(b.begin() + q); b.insert(b.end() - 1, e);
			int lo = 99; for (auto& z : b) if (z.i >= 0) lo = std::min(lo, z.s);
			if (lo) for (auto& z : b) if (z.i >= 0) z.s -= lo;
			if (!valid(b)) continue;
			const double c = score(b);
			if (c <= cur || std::exp((cur - c) / T) > (g() & 0xFFFFFF) / 16777216.0) { a = b; cur = c; if (c < bs) { bs = c; best = b; } }
		}
	}
	int cnt = 0; for (auto& e : best) cnt += e.i != 99;
	printf("%ld tried, ", tr); printf("%d instructions, %.2f cycles a round (as written %.2f)\n", cnt, cost(best) / 2.0, first / 2.0);
	for (auto& e : best) printf("%d %d\n", e.i, e.s);
}
