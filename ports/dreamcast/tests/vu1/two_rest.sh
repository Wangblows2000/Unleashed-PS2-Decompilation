#!/bin/bash
# tests/vu1/two_rest.sh [dc_strip.c]: host test of the blocks of skin_two and skin_run that write the other batches in one go (text cut out of the source): random batches and strips, the
# layers in chunks of 128 entries that begin anywhere, the first layer without pixels in one of five.  Every entry of both layers, the ends of the strips, ta_less of both (against less() a
# batch), the counts and the record pointer must be those of a plain loop; nothing else may be written.  Two of three meshes are drawn from one side (dc_strip.c row() leaves out what is turned away):
# there every triangle that the culling does not take must be there, once, in order and wound as before, and ta_less must be that of the strips written.
# Controls (must FAIL): BREAK=end, uv, grow, less, pool; of row(): side (the other side), odd (a strip cut before an odd triangle), last (its last triangle not looked at), turn (the sign not turned from
# triangle to triangle), mirror (the sign from the matrix and not from the screen: wrong for a mirrored bone).
set -e
cd "$(dirname "$0")/../.."
S=${1:-src/platform/dc_strip.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define AI static inline
#define UW 6
#define PVR_CULLING_SMALL 1
#define PVR_CULLING_CCW 2
#define PVR_CULLING_CW 3
#define TA_CHUNK 128u
#define ROOM_CHK(f) ((void)0)
#define ST(x) ((void)0)
#define EOL 0xF0000000u
typedef struct { uint16_t o; int16_t uv[2]; } dc_nm1_ev_t; typedef float f32a;
static struct { uint32_t cull; } RW_; static struct { __typeof__(RW_) *r; } S = { &RW_ };
typedef struct { uint32_t *d, *dend, *less, vs; } lay_t;
enum { CH = 128, CHUNKS = 8 };
static uint32_t pool[2][8 * CH * CHUNKS], ref[2][8 * CH * CHUNKS], used[2], U[UW * 131]; static uint32_t bad, gone, two_[4], part;
static uint32_t fu(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
/* chunk c of a layer: from the pool's far end, so that a write past a chunk's end lands in another one's place */
static dc_nm1_ev_t RREC[41 * 26];
static uint32_t *chunk(int l, uint32_t c) { return pool[l] + 8 * CH * (CHUNKS - 1 - c); }
static lay_t K_, A;
static void grow(int l, lay_t *k) { bad += k->d != k->dend; k->d = chunk(l, ++used[l]); k->dend = k->d + 8 * CH; if (used[l] >= CHUNKS) { puts("too many chunks"); exit(1); } }
#define gs_pvr_vu_grow(k) (grow(1, k), (k)->d)
#define gs_pvr_vu_two_grow(a) grow(0, a)
static void put(const dc_nm1_ev_t *r, uint32_t *d, uint32_t n, uint32_t l) { for (uint32_t i = 0; i < n; i++, d += 8) { d[0] = 0xE0000000u; d[1] = U[r[i].o / 4 + 1]; d[2] = U[r[i].o / 4 + 2]; for (uint32_t j = 3; j < 8; j++) d[j] = ((uint32_t)r[i].uv[0] * 16 + j + l) * 2654435761u; } }
#define U_ENV(r, u, d, n) put(r, d, n, 8)
#define U_ENV2(r, u, d, d2, n, uv) (put(r, d, n, 0), put(r, d2, n, 8))
#define U_ENV2P(r, u, d1, d2, n, uv) dc_skin_e13p(r, u, d1, d2, n, uv, 0)
#define dc_skin_e3(r, u, d, n, m) put(r, d, n, 8)
#define dc_skin_e13(r, u, d1, d2, n, uv, m) (put(r, d1, n, 0), put(r, d2, n, 8))
#define dc_skin_e13p(r, u, d1, d2, n, uv, m) (dc_skin_e13(r, u, d1, d2, n, uv, m), uv_pack(d1, n), uv_pack(d2, n))
#define dc_skin_e(r, u, d, n, uv) put(r, d, n, 0)
#define dc_skin_e1(r, u, d, n, uv) put(r, d, n, 0)
C
grep -m1 '^AI uint32_t top1(' $S
echo 'static uint32_t p1, p2;   /* the layers with 16-bit u v: each of their entries is packed, and once */'
sed -n '/^AI void uv_pack(/,/^}/p' $S
sed -n '/^AI uint32_t less(/,/^}/p; /^enum { ROW_MOST/p; /^static struct .* RO;/p; /^static .* void row(/,/^}/p; /^AI uint32_t row_ends(/,/^}/p' $S | sed 's/, optimize("O2")//'
echo 'static uint32_t ends_of(const uint32_t n) { return (n & 0x3FFFFFFu) | 1u << (n >> 26); }'
cat <<'C'
/* what is free in the pool: known only when asked (skin_run) */
static uint32_t limit, asked, dc_vu1_ta_sopen;
static uint32_t dc_vu1n_run_room(const uint32_t *t) { (void)t; asked++; const uint32_t n = limit - used[1]; return n > 5 ? 5 * CH : n * CH; }
/* skin_run's block after batch 0; returns how many are done */
#undef dc_skin_e
#define dc_skin_e(r, u, d, n, uv) put(r, d, n, 8)
static uint32_t run1(const uint32_t *ns, const uint32_t nb, const uint32_t env, lay_t *const k, uint32_t *const pne, uint32_t *const pnt) {
    enum { ROOM = 78 };
    const uint32_t chk = 0, ask = 0, col = 0, uvs = p2, *const rt = NULL, uv = 0; (void)uv;
    uint32_t *d = k->d, *dend = k->dend, i = 0, ne = 0, nt = 0, again = 0; int32_t fr = 0; int st = 1; const dc_nm1_ev_t *r = RREC + (ns[0] >> 26);
    (void)st; (void)again;
    for (; i < nb; i++) {
        if (i) {                                                  /* a batch the slow way */
            const uint32_t n = ns[i] >> 26; uint32_t m = ends_of(ns[i]);
            *k->less += less(m, n, k->vs);
            for (uint32_t j = 0; j < n; j++) {
                if (d == dend) { k->d = d; gs_pvr_vu_grow(k); d = k->d; dend = k->dend; fr -= 128; if (fr < 0) { bad++; } }
                put(r + j, d, 1, 8); if (uvs) uv_pack(d, 1); if (m >> (j + 1) & 1) d[0] = EOL;
                d += 8;
            }
            r += n; ne += n; nt += n - 2;
        }
C
sed -n '/^        for (uint32_t go = !(chk | ask | col);; go = 0) {/,/^next:/p' $S | sed 's/^next:/full:/'
cat <<'C'
    k->d = d; *pne = ne; *pnt = nt;
    return i;
}
#undef dc_skin_e
#define dc_skin_e(r, u, d, n, uv) put(r, d, n, 0)
/* what is seen of a layer: the triangles of its entries [p, e) that the culling leaves, a word each that says which three vertices, from the first on in their winding; *w: ta_less of its strips */
static uint32_t seen(const uint32_t *const b, uint32_t p, const uint32_t e, const uint32_t vs, uint32_t *const o, uint32_t *const w) {
    uint32_t n = 0, j = 0, wt = 0; const uint32_t *q[3] = { 0, 0, 0 };
    for (; p < e; p++) {
        const uint32_t *const d = b + 8 * CH * (CHUNKS - 1 - p / CH) + 8 * (p % CH); q[0] = q[1]; q[1] = q[2]; q[2] = d; j++;
        if (d[0] != EOL && d[0] != 0xE0000000u) return ~0u;
        if (j > 2) {
            const uint32_t t = !(j & 1); float x[3], y[3]; for (int i = 0; i < 3; i++) { memcpy(x + i, q[i] + 1, 4); memcpy(y + i, q[i] + 2, 4); }   /* t: an odd one */
            double c = ((double)x[1] - x[0]) * ((double)y[2] - y[0]) - ((double)y[1] - y[0]) * ((double)x[2] - x[0]); if (t) c = -c;
            if (RW_.cull == PVR_CULLING_SMALL || !(RW_.cull == PVR_CULLING_CW ? c > 0.0 : c < 0.0)) o[n++] = (q[0][4] * 31 + q[1][4]) * 31 + q[2][4] + t * 77;
        }
        if (d[0] == EOL) { const uint32_t u = (j + 3) / 6; if (j < 3) return ~0u; wt += 40 * j - (vs * (j - 2 + 2 * u) + 12 * u); j = 0; }
    }
    *w = wt; return j ? ~0u : n;
}
static uint32_t T1[4096], T2[4096];
/* a layer drawn from one side against the plain one */
static uint32_t other(const int l, const uint32_t at, const uint32_t m, const uint32_t ne, const uint32_t vs, const uint32_t less_) {
    uint32_t w, w0; const uint32_t a = seen(pool[l], at, at + ne, vs, T1, &w), b = seen(ref[l], at, at + m, vs, T2, &w0), end = at + ne; gone += m - ne;
    uint32_t f = a == ~0u || a != b || memcmp(T1, T2, 4 * b) || w != less_;
    for (uint32_t p = end; p < CH * CHUNKS && !f; p++) for (uint32_t j = 0; j < 8; j++) f |= pool[l][8 * CH * (CHUNKS - 1 - p / CH) + 8 * (p % CH) + j] != 0xDEADBEEFu;
    return f;
}
int main(void) {
    static uint32_t ns[41]; dc_nm1_ev_t *const rec = RREC; const uint32_t m2 = 0, uv1 = 0; (void)m2; (void)uv1; (void)two_;
    srand(1);
    for (uint32_t i = 0; i < 41 * 26; i++) rec[i].uv[0] = (int16_t)(i + 1);
    for (int t = 0; t < 3000; t++) {
        const uint32_t nb = 1 + (uint32_t)rand() % 20, env = (uint32_t)rand() & 1, chk = 0; const int s1 = rand() % 5 ? 1 : -1;
        uint32_t tot = 0, nl_ = 0, l1 = 0, l2 = 0; ns[nb] = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < nb; i++) {
            const uint32_t n = 3 + (uint32_t)rand() % 24; uint32_t s = 0;
            for (uint32_t v = 0; v + 6 <= n;) { v += 3 + (uint32_t)rand() % (n - v - 5); if (v + 3 > n) break; if (rand() & 1) s |= 1u << v; else if (rand() & 1) break; }
            ns[i] = n << 26 | s;
        }
        /* the vertices: strips over a wavy sheet, so that neighbours mostly face alike, a quarter of them anywhere, some flat */
        RW_.cull = 1 + (uint32_t)rand() % 3;
        for (uint32_t i = 0; i < 41 * 26; i++) rec[i].o = (uint16_t)(24 * (i % 130));
        for (uint32_t i = 0; i < 130; i++) {
            const float x = rand() % 4 ? (float)(i >> 1) * 7.0f : (float)(rand() % 6400) / 10.0f, y = rand() % 4 ? (i & 1 ? 40.0f * (float)((int)(i / 26) % 3 - 1) : 0.0f) + 200.0f : (float)(rand() % 4800) / 10.0f;
            memcpy(U + UW * i + 1, &x, 4); memcpy(U + UW * i + 2, &y, 4);
        }
        lay_t *const k = &K_, k1 = { 0, 0, &l1, 32u + 4u * ((uint32_t)rand() % 5) };
        K_ = (lay_t){ 0, 0, &l2, 32u + 4u * ((uint32_t)rand() % 5) }; A = k1;
        uint32_t at[2]; p1 = (uint32_t)rand() >> 7 & 1; p2 = (uint32_t)rand() >> 7 & 1;
        for (int l = 0; l < 2; l++) { used[l] = 0; at[l] = (uint32_t)rand() % (CH + 1); for (uint32_t i = 0; i < 8 * CH * CHUNKS; i++) pool[l][i] = ref[l][i] = 0xDEADBEEFu; }
        A.d = chunk(0, 0) + 8 * at[0]; A.dend = chunk(0, 0) + 8 * CH; k->d = chunk(1, 0) + 8 * at[1]; k->dend = chunk(1, 0) + 8 * CH;
        /* as it must be: a batch at a time (batch 0 is not this block's) */
        uint32_t w1 = 0, w2 = 0;
        for (int l = s1 > 0 ? 0 : 1; l < 2; l++) {
            uint32_t p = at[l]; const dc_nm1_ev_t *q = rec + (ns[0] >> 26);
            for (uint32_t i = 1; i < nb; i++) for (uint32_t j = 0, n = ns[i] >> 26, s = (ns[i] & 0x3FFFFFFu) | 1u << n; j < n; j++, p++, q++) {
                uint32_t *const d = ref[l] + 8 * CH * (CHUNKS - 1 - p / CH) + 8 * (p % CH);
                put(q, d, 1, l ? 8 : 0); if (l ? p2 : p1) d[4] = ((d[4] + 0x8000u) & 0xFFFF0000u) | (d[5] + 0x8000u) >> 16; if (s >> (j + 1) & 1) d[0] = EOL;
            }
        }
        for (uint32_t i = 1; i < nb; i++) { const uint32_t n = ns[i] >> 26, s = (ns[i] & 0x3FFFFFFu) | 1u << n; tot += n; nl_ += n - 2; w1 += less(s, n, k1.vs); w2 += less(s, n, k->vs); }
        if (t % 3 == 0) {                                         /* one layer; the pool ends somewhere */
            uint32_t i, ne, nt; limit = 1 + (uint32_t)rand() % (CHUNKS - 1);
            i = run1(ns, nb, env, k, &ne, &nt); const uint32_t f = bad;
            uint32_t q = at[1], m = 0, wt = 0, w = 0; for (uint32_t j = 1; j < i; j++) { m += ns[j] >> 26; wt += (ns[j] >> 26) - 2; w += less(ends_of(ns[j]), ns[j] >> 26, k->vs); }
            const uint32_t m0 = m;
            if (RW_.cull == PVR_CULLING_SMALL) for (uint32_t j = q + m; j < CH * CHUNKS; j++) memset(ref[1] + 8 * CH * (CHUNKS - 1 - j / CH) + 8 * (j % CH), 0, 32), memset(pool[1] + 8 * CH * (CHUNKS - 1 - j / CH) + 8 * (j % CH), (int)(pool[1][8 * CH * (CHUNKS - 1 - j / CH) + 8 * (j % CH)] != 0xDEADBEEFu), 32);
            if (RW_.cull != PVR_CULLING_SMALL) { bad += i > nb || used[1] > limit; if (i <= nb) bad += other(1, at[1], m0, ne, k->vs, l2); part += i < nb; continue; }
            bad += ne != m || (m && nt > wt) || l2 != w || used[1] > limit || (i < nb && (limit - used[1]) * CH >= 78) || i > nb || memcmp(pool[1], ref[1], sizeof ref[1]) != 0;
            if (bad != f && f < 4) printf("one layer, case %d: nb %u i %u ne %u/%u less %u/%u chunks %u of %u memory %d\n", t, nb, i, ne, m, l2, w, used[1], limit, memcmp(pool[1], ref[1], sizeof ref[1]) != 0);
            part += i < nb; continue;
        }
        uint32_t i = 0, ne = 0, nt = 0; const dc_nm1_ev_t *r = rec + (ns[0] >> 26);
        for (; i < nb; i++) {
C
sed -n '/^        if (chk || i + 1 == nb) continue;/,/^        break;/p' $S
cat <<'C'
        }
        const uint32_t f = bad;
        if (RW_.cull != PVR_CULLING_SMALL) {
            bad += i != nb || r != rec + (ns[0] >> 26) + tot || (s1 > 0 && other(0, at[0], tot, ne, k1.vs, l1)) || other(1, at[1], tot, ne, k->vs, l2); if (bad != f && f < 4) printf("case %d: one side, ne %u of %u\n", t, ne, tot); continue;
        }
        bad += i != nb || ne != tot || nt + 2 * (RO.ne - (nb - 1)) * (nb > 1) != nl_ || l2 != w2 || l1 != (s1 > 0 ? w1 : 0) || r != rec + (ns[0] >> 26) + tot || memcmp(pool, ref, sizeof pool) != 0;
        if (bad != f && f < 4) printf("case %d: nb %u i %u ne %u/%u nt %u/%u less %u/%u %u/%u memory %d %d\n", t, nb, i, ne, tot, nt, nl_, l1, w1, l2, w2, memcmp(pool[0], ref[0], sizeof ref[0]) != 0, memcmp(pool[1], ref[1], sizeof ref[1]) != 0);
    }
    printf("TWO_REST: 3000 slices, %u ended by the pool, %u entries turned away, %u differ: %s\n", part, gone, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
C
} > $T/t.c
case "$BREAK" in
end) sed -i 's/(y = RO.e\[e\] - p) <= c/(y = RO.e[e] - p) < c/' $T/t.c ;;
uv) sed -i 's/if ((p1 != 0) & (both ^ 1)) uv_pack(d1, c);//' $T/t.c ;;
grow) sed -i 's/if (c > w1) c = w1;//' $T/t.c ;;
pool) sed -i 's/((uint32_t)fr \& ~(TA_CHUNK - 1))/3 * TA_CHUNK/' $T/t.c ;;
less) sed -i 's/(n + 3) \* 43/(n + 4) * 43/' $T/t.c ;;
side) sed -i 's/cull == PVR_CULLING_CW ? 1.0f : -1.0f, eps/cull == PVR_CULLING_CW ? -1.0f : 1.0f, eps/' $T/t.c ;;
odd) sed -i 's/j = (n - 2 - j) \& ~1u;/j = n - 2 - j;/' $T/t.c ;;
last) sed -i 's/uint32_t j = n - 2;/uint32_t j = n - 2 - (n > 3);/' $T/t.c ;;
turn) sed -i 's/ s = -s;//' $T/t.c ;;
mirror) sed -i 's/dy = y2 - y1, s = side;/dy = y2 - y1, s = q->uv[0] \& 64 ? -side : side;/' $T/t.c ;;
esac
${CC:-gcc} -O1 -g -fsanitize=address,undefined -Wall -Wno-unused-function -o $T/t $T/t.c && $T/t
