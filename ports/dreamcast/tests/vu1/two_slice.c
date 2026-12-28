/* Rigid two-layer meshes (dc_strip.c strip_two) with slice() as it was (193 vertices at most) and as it is: of each layer the same triangles in the same order, with the same words in every vertex, under that
 * layer's header; no cut of the pool between the two layers of a triangle; no chunk taken that is not there.  Random meshes, the pool nearly empty to nearly full.  TEST ONLY, SH-4 interpreter:
 * tests/vu1/two_slice.sh makes STRIP_C (both slice() and the faults Z(1) .. Z(8), the new side only).  The pool here counts chunks as pvr_ta.c and gs_pvr.c do (gs_pvr_vu_run, _room, _run_open, ta_grow). */
#include <kos.h>
#include <stdio.h>
#include <string.h>
static int use_new, flt;
#define Z(i) ((use_new != 0) & (flt == (i)))
#include STRIP_C
#undef STRIP_C
#define STRIP_C "two_slice_nil.h"
#define main far_main
#define gs_pvr_vu_run far_a
#define gs_pvr_vu_state far_b
#define gs_pvr_vu_room far_c
#define gs_pvr_vu_shut far_d
#define gs_pvr_vu_grow far_e
#define gs_pvr_vu_cull far_f
#define gs_pvr_vu_fuse_done far_g
#define dc_vu1n_run_room far_h
#define dc_vu1n_run_open far_i
#define gs_pvr_vu_run_open far_j
#define gs_pvr_vu_depth far_k
#define dc_vu1n_xgkick far_l
#define gs_pvr_vu_window far_m
#include "far_eq.c"
#undef main
#undef gs_pvr_vu_run
#undef gs_pvr_vu_state
#undef gs_pvr_vu_room
#undef gs_pvr_vu_shut
#undef gs_pvr_vu_grow
#undef gs_pvr_vu_cull
#undef gs_pvr_vu_fuse_done
#undef dc_vu1n_run_room
#undef dc_vu1n_run_open
#undef gs_pvr_vu_run_open
#undef gs_pvr_vu_depth
#undef dc_vu1n_xgkick
#undef gs_pvr_vu_window
#define MAXE 12000
typedef struct { uint32_t e[8]; } ent_t;
typedef struct { ent_t v[MAXE]; uint16_t scn[MAXE]; uint32_t n; } lay_t;                 /* what a layer's headers got, in order; the scene it went to */
static struct { lay_t l[2]; uint32_t cuts, faults, heads, done, recs, tpc, tops, last[12]; float vf28[4]; } LOG[2], *O;
static ent_t chunk[32][CH] __attribute__((aligned(32)));
static uint32_t lay, hl, li, scene, lim2[8], same, refuse, tight; static int cur_l;        /* lay: the state's layer, hl: the open header's; same: both layers in one list */
static uint32_t *grow(int l) {
    if (ta_used >= ta_lim) { O->faults++; ta_lim = ta_used + 1; }                          /* (the real one gives NULL, which nobody asks) */
    uint32_t *const d = chunk[ta_used++ & 31]->e; ta_wp[l] = d; ta_we[l] = d + 8 * CH; return d;
}
static void commit2(const uint32_t *d) {
    const uint32_t *p = ta_wp[cur_l]; lay_t *const L = &O->l[hl];
    for (; p < d; p += 8) if (L->n < MAXE) { memcpy(L->v[L->n].e, p, 32); L->scn[L->n++] = (uint16_t)scene; } else O->faults++;
    ta_cnt[cur_l] += (uint32_t)(d - ta_wp[cur_l]) >> 3; ta_wp[cur_l] = (uint32_t *)d;
}
static void shut(void) { if (dc_vu1_ta_sopen) { commit2(dc_vu1n_fb_k.d); dc_vu1_ta_sopen = 0; } }
static void list_of_state(void) { cur_l = same ? 0 : (int)(2 * lay); }
void dc_vu1n_xgkick(dc_vu1_t *v, uint32_t a) { (void)v; shut(); lay = a == 222; }
int gs_pvr_vu_depth(void) { return 1; }
int gs_pvr_vu_window(const uint32_t *t, float *r) { (void)t; memcpy(r, win, 16); r[4] = kl; r[5] = kh; return 1; }
int gs_pvr_vu_run(uint32_t p, dc_strip_s_t *s, int need) {
    (void)p; shut(); list_of_state();
    const int fr = (int)(ta_lim - ta_used) * CH, g = ta_we[cur_l] - ta_wp[cur_l] < 7 * 8 ? CH : 0;
    if (fr - g < need + 16) return 0;
    memcpy(s->nw, win, 16); s->qlo = kl; s->qhi = kh; return fr - g;
}
int gs_pvr_vu_state(const uint32_t *t) { (void)t; shut(); list_of_state(); return 1; }
int gs_pvr_vu_room(uint32_t n) {
    if ((ta_lim > ta_used ? ta_lim - ta_used : 0) * CH >= n + 16 + CH) return 0;
    O->cuts++; scene++; ta_used = 0; ta_lim = lim2[scene & 7]; for (int l = 0; l < 3; l++) { ta_wp[l] = ta_we[l] = NULL; ta_cnt[l] = 0; ta_farn[l] = 0; } return 1;
}
void gs_pvr_vu_shut(void) { shut(); }
void gs_pvr_vu_cull(uint32_t c) { (void)c; }
int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) { return far_g(k, n); }
uint32_t dc_vu1n_run_room(const uint32_t *t) { (void)t; if (!dc_vu1_ta_sopen) return 0; commit2(dc_vu1n_fb_k.d); if (refuse) return 0; return (ta_lim > ta_used ? ta_lim - ta_used : 0) * CH; }
uint32_t gs_pvr_vu_more(dc_vu1_ta_t *k) { (void)k; return 0; }
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) { commit2(k->d); k->d = grow(cur_l); k->dend = ta_we[cur_l]; return k->d; }
static void open2(dc_vu1_ta_t *k) {
    const int l = cur_l; if (ta_wp[l] == ta_we[l]) grow(l);
    ta_wp[l] += 8; ta_cnt[l]++; O->heads++; hl = lay; if (ta_wp[l] == ta_we[l]) grow(l);
    k->d = ta_wp[l]; k->dend = ta_we[l]; k->less = &ta_less[l]; k->zf = step; k->kx = k->ky = 1.0f / 16; k->ofx = k->ofy = 0; k->ua = k->va = 1; k->ub = k->vb = 0; k->alut = al; k->c8 = c8; k->rgbor = lay ? 0 : 0x010101u; k->vs = 24; k->pre = 0; k->last = NULL;
    dc_vu1_ta_sopen = 1; dc_vu1n_fb_gen++;
}
int dc_vu1n_run_open(const uint32_t *t, int s) { (void)t; (void)s; open2(&dc_vu1n_fb_k); return 1; }
void gs_pvr_vu_run_open(dc_vu1_ta_t *k, dc_strip_s_t *s) { open2(k); s->av = 1; consts(k); s->u16 = 0; }
static uint32_t rl[90 * 6 * DC_NM1_VMAX + 64]; static dc_nnmesh_pk_t pb[80];
/* the next triangle of a layer that is not wholly beyond an edge of the drawn area: its three entries (by strip order) */
typedef struct { const lay_t *L; uint32_t at, s, odd, a[3]; } it_t;
static int next(it_t *t) {
    while (t->at < t->L->n) {
        const uint32_t i = t->at++, k = i - t->s; if (t->L->v[i].e[0] >> 28 & 1) t->s = i + 1;
        if (k < 2) continue;
        uint32_t o = 15; for (uint32_t j = i - 2; j <= i; j++) { const f32a *const v = (const f32a *)t->L->v[j].e; o &= (uint32_t)(v[1] < win[0] - 2) | (uint32_t)(v[1] > win[1] + 2) << 1 | (uint32_t)(v[2] < win[2] - 2) << 2 | (uint32_t)(v[2] > win[3] + 2) << 3; }
        if (o) continue;
        t->a[0] = i - 2 + (k & 1); t->a[1] = i - 1 - (k & 1); t->a[2] = i; return 1;
    }
    return 0;
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~3u) | 1u | 1u << 18);
    for (int i = 0; i < 256; i++) al[i] = c8[i] = (uint8_t)i;
    for (flt = 0; flt < 10; flt++) {
        uint32_t meshes = 0, big = 0, few = 0, midcut = 0, drawn = 0, tris = 0, bad = 0, sep[2] = { 0, 0 }, chk[2] = { 0, 0 }, heads[2] = { 0, 0 }, part = 0, odd = 0, nonpair = 0, first = 0, ncut[2] = { 0, 0 }, only = 0;
        sd = 0x1234567;
        for (int c = 0; c < (flt ? flt < 4 ? CASES / 5 : CASES / 15 : CASES); c++) {
            static dc_vu1_t v0, v; dc_nm1_t h; memset(&h, 0, sizeof h); memset(&v0, 0, sizeof v0); dc_vq_t *const m = v0.mem;
            const uint32_t env = rnd() & 1, fam = DC_STRIP_LIT | DC_STRIP_NC | DC_STRIP_TWO | (env ? DC_STRIP_ENV : 0) | (rnd() & 1 ? DC_STRIP_ITOF : 0);
            step = rnd() & 1 ? 1.0f : 1.0f + (float)(rnd() % 9) / 32768; same = rnd() & 1; refuse = (rnd() & 7) == 0;
            float R[3][3]; for (int i = 0; i < 3; i++) { float l = 0; for (int j = 0; j < 3; j++) { R[i][j] = rf(-1, 1); l += R[i][j] * R[i][j]; } l = 1 / __builtin_sqrtf(l + 1e-6f); for (int j = 0; j < 3; j++) R[i][j] *= l; }
            const uint32_t kind = rnd() & 3; const float T[3] = { rf(-2, 2), rf(-2, 2), kind == 0 ? rf(2, 9) : kind == 1 ? rf(12, 30) : rf(6, 14) };   /* across the near end, whole, across edges */
            for (int j = 0; j < 4; j++) { m[508 + j].f[0] = j < 3 ? R[0][j] : T[0]; m[508 + j].f[1] = j < 3 ? R[1][j] : T[1]; m[508 + j].f[3] = j < 3 ? R[2][j] : T[2]; m[508 + j].f[2] = m[508 + j].f[3] * 0.5f; }
            m[730].f[0] = rf(200, 700); m[730].f[1] = rf(200, 700); m[730].f[2] = 1000; m[730].f[3] = 1; m[731].f[0] = m[731].f[1] = 2048; m[731].f[2] = 0;
            m[218].f[3] = 120; m[219].f[3] = -1; m[220].u[0] = 0xFFFF; m[221].u[0] = 0xFFFF;
            for (int i = 0; i < 4; i++) { m[496].f[i] = rf(0.5f, 1); m[500].f[i] = rf(0.5f, 1); m[497].f[i] = m[501].f[i] = 1; } m[499].f[1] = m[503].f[1] = 255; m[499].f[2] = 128; m[503].f[2] = 100;
            for (int i = 0; i < 12; i++) m[1016 + i / 4].f[i % 4] = i % 4 < 3 ? rf(-1, 1) : 0;
            m[1019].f[3] = 1; for (int i = 0; i < 16; i++) m[1020 + i / 4].f[i % 4] = i % 4 < 3 ? rf(0, 60) : i < 12 ? 0 : 128;
            for (int i = 0; i < 16; i++) { m[1012 + i / 4].f[i % 4] = m[1008 + i / 4].f[i % 4] = i % 4 < 2 ? rf(-1, 1) : 0; } m[1015].f[2] = m[1011].f[2] = 1;
            m[504].u[0] = 0x8001; m[504].u[2] = 0xE; m[505].u[0] = (rnd() & 1) << 6; m[505].u[1] = 1 << 6; m[505].u[2] = 0x1B;
            win[0] = 1728; win[1] = 2368; win[2] = 1824; win[3] = 2272; const float k0 = rf(0.01f, 0.2f), k1 = rf(0.05f, 1.0f);
            h.grid[0] = h.grid[1] = h.grid[2] = -8; h.grid[3] = 16.0f / 65535; const float sp = rnd() & 1 ? 16000 : 4000;
            const uint32_t nt = rnd() % 8 ? 14 + rnd() % 50 : 1 + rnd() % 13; uint32_t *p = rl, rm = 0; float mm = 0;
            for (uint32_t i = 0; i < nt; i++) {
                const uint32_t n = 3 + rnd() % (DC_NM1_VMAX - 2), r = (uint32_t)(int32_t)rf(200, 6000); uint32_t s = rnd() & rnd() & rnd() & ((1u << n) - 1) & ~7u; float l = 0;
                for (uint32_t b = 3; b < n; b++) if (s >> b & 1) s &= ~(6u << b);
                s &= (1u << (n - 2)) - 1;
                h.nv += n; pb[i].ns = n << 26 | s; pb[i].r = pb[i].rs = (uint16_t)r; pb[i].z = 255;
                for (int j = 0; j < 3; j++) { pb[i].q[j] = (uint16_t)(32768 + (int)rf(-sp, sp)); const float x = (float)(int32_t)pb[i].q[j] - 32768; l += x * x; } l = __builtin_sqrtf(l) + (float)(int32_t)r; if (l > mm) mm = l; if (r > rm) rm = r;
                for (uint32_t q = 0; q < n; q++, p += 6) { p[0] = rnd(); p[4] = rnd(); p[5] = rnd(); float a[3], w = 0; for (int j = 0; j < 3; j++) { a[j] = rf(-1, 1); w += a[j] * a[j]; } w = w > 1 ? 1 / __builtin_sqrtf(w) : 1;
                    for (int j = 0; j < 3; j++) ((f32a *)p)[1 + j] = h.grid[j] + ((float)pb[i].q[j] + a[j] * w * (float)(int32_t)r * 0.999f) * h.grid[3]; }
            }
            h.nb = nt; H.h = h; H.all.am = 255; H.all.q[0] = H.all.q[1] = H.all.q[2] = 32768; if (rnd() & 1) { H.all.r2 = (uint16_t)(int32_t)(mm * 0.501f + 2); H.all.rsmin = 200; H.all.rmax = (uint16_t)rm; } else { H.all.r2 = H.all.rmax = 65535; H.all.rsmin = 0; }
            const uint32_t fr = rnd() & 1 ? rnd() % 11 : 11 + rnd() % 20, l0 = fr + 2 > 32 ? 32 : fr + 2 + rnd() % (31 - fr), f0 = rnd() % (CH + 1), f2 = rnd() % (CH + 1), top[2] = { rnd() & 1023, rnd() & 1023 }, g0 = (rnd() & 1);
            for (int i = 0; i < 8; i++) lim2[i] = 10 + rnd() % 23;                         /* (a new scene's budget: what 8 chunks a slice need, or more) */
            for (use_new = 0; use_new < 2; use_new++) {
                O = &LOG[use_new]; O->l[0].n = O->l[1].n = O->cuts = O->faults = O->heads = 0; scene = 0; lay = hl = 0; cur_l = 0; memset(&ta_hot, 0, sizeof ta_hot); memset(ta_farn, 0, sizeof ta_farn); memset(ta_farz, 0, sizeof ta_farz);
                ta_lim = l0; ta_used = l0 - fr; ta_wp[0] = chunk[0]->e + 8 * f0; ta_we[0] = chunk[0]->e + 8 * CH; ta_wp[2] = chunk[1]->e + 8 * f2; ta_we[2] = chunk[1]->e + 8 * CH;
                memset(&dc_vu1n_fb_k, 0, sizeof dc_vu1n_fb_k); dc_vu1_ta_sopen = 0; dc_vu1_ta_on = 1; S.nq = 0; S.grid = NULL; S.tgen = ~0u; S.at = NULL; S.mr = NULL; S.r->fam = 0; S.r->wok = 0; LK.base = NULL; LK.on = 0; memset(LK.key, 0, sizeof LK.key); again = 0; pair = 0; drew = 0; dc_vu1_noted = 1; dc_vu1_cnew = 0; kl = k0; kh = k1; dc_vu1n_fb_n = 0; memset(dc_vu1n_fb_last, 0, 48); NQ.r = NULL;
                v = v0; v.tpc = g0 ? 36 : env ? 191 : 187; if (fam & DC_STRIP_ITOF && !g0) v.tpc = 191; else if (!g0) v.tpc = 187;
                const uint32_t *pp = rl; O->done = strip_two(&v, fam, &H.h, pb, nt, &pp, Z(7) ? (const uint32_t[2]){ top[1], top[0] } : top); shut();
                O->recs = (uint32_t)(pp - rl); O->tpc = v.tpc; O->tops = v.tops; memcpy(O->last, dc_vu1n_fb_last, 48); memcpy(O->vf28, v.vf[28], 16);
            }
            if (flt == 9 && LOG[1].l[1].n > 60) for (uint32_t i = 30; i < 31; i++) { ent_t x = LOG[1].l[1].v[i]; LOG[1].l[1].v[i] = LOG[1].l[1].v[i + 1]; LOG[1].l[1].v[i + 1] = x; }   /* (the comparison itself: two vertices of the log changed over) */
            meshes++; big += h.nv > 193 && h.nv <= 713; few += fr <= 10; midcut += LOG[0].cuts && LOG[0].l[0].n > 0 && LOG[0].l[0].scn[0] != LOG[0].l[0].scn[LOG[0].l[0].n - 1]; drawn += LOG[0].l[0].n != 0; part += LOG[0].done && LOG[0].done < nt;
            uint32_t b = LOG[0].done != LOG[1].done || LOG[0].recs != LOG[1].recs || LOG[0].tpc != LOG[1].tpc || LOG[0].tops != LOG[1].tops || memcmp(LOG[0].last, LOG[1].last, 48) || memcmp(LOG[0].vf28, LOG[1].vf28, 16) ? 1 : 0;
            for (int l = 0; l < 2; l++) {
                it_t x = { &LOG[0].l[l], 0, 0, 0, { 0 } }, y = { &LOG[1].l[l], 0, 0, 0, { 0 } };
                for (;;) { const int i = next(&x), j = next(&y); if (i != j) { b |= 2u << l; break; } if (!i) break; tris++;
                    for (int q = 0; q < 3; q++) if (memcmp(x.L->v[x.a[q]].e + 1, y.L->v[y.a[q]].e + 1, 28)) b |= 8u << l; }
                odd += LOG[0].l[l].n != LOG[1].l[l].n;
            }
            uint32_t was[2]; for (int s = 0; s < 2; s++) {                                                  /* triangle i of layer 1 and of layer 2: the same place and depth, the same scene */
                it_t x = { &LOG[s].l[0], 0, 0, 0, { 0 } }, y = { &LOG[s].l[1], 0, 0, 0, { 0 } }; uint32_t cutb = 0;
                for (;;) { const int i = next(&x), j = next(&y); if (i != j) { nonpair++; break; } if (!i) break;
                    for (int q = 0; q < 3; q++) { cutb |= memcmp(x.L->v[x.a[q]].e + 1, y.L->v[y.a[q]].e + 1, 12) != 0; cutb |= x.L->scn[x.a[q]] != y.L->scn[y.a[q]]; } }
                was[s] = cutb; sep[s] += cutb != 0; chk[s] += LOG[s].faults; heads[s] += LOG[s].heads; ncut[s] += LOG[s].cuts;
            }
            only += was[1] && !was[0]; if (!flt && (was[0] | was[1])) printf("TWO_SLICE mesh %d, layers apart: before %lu, now %lu; %lu vertices, %lu chunks free of %lu, one list %lu, room refused %lu, cuts %lu %lu, chunks of the new scenes %lu %lu %lu\n", c, (unsigned long)was[0], (unsigned long)was[1], (unsigned long)h.nv, (unsigned long)fr, (unsigned long)l0, (unsigned long)same, (unsigned long)refuse, (unsigned long)LOG[0].cuts, (unsigned long)LOG[1].cuts, (unsigned long)lim2[1], (unsigned long)lim2[2], (unsigned long)lim2[3]);
            if (b && !bad) first = (uint32_t)c << 8 | b;
            bad += b != 0;
        }
        if (!flt) printf("TWO_SLICE %lu meshes (%lu of 194-713 vertices, %lu with 10 chunks free or fewer, %lu cut inside, %lu taken in part), %lu drew; %lu triangles compared; headers %lu before, %lu now; cuts of the pool %lu before, %lu now\nTWO_SLICE entries differ in number (triangles beyond an edge) %lu, layers of unlike length %lu\n",
            (unsigned long)meshes, (unsigned long)big, (unsigned long)few, (unsigned long)midcut, (unsigned long)part, (unsigned long)drawn, (unsigned long)tris, (unsigned long)heads[0], (unsigned long)heads[1], (unsigned long)ncut[0], (unsigned long)ncut[1], (unsigned long)odd, (unsigned long)nonpair);
        printf("TWO_SLICE fault %d: meshes not the same %lu (first %lu, bits %02lx); layers apart: before %lu, now %lu; chunks not there: before %lu, now %lu%s\n", flt, (unsigned long)bad, (unsigned long)(first >> 8), (unsigned long)(first & 255), (unsigned long)sep[0], (unsigned long)sep[1], (unsigned long)chk[0], (unsigned long)chk[1],
            flt ? (bad || only || chk[1] ? ": seen" : ": NOT SEEN") : bad || only || chk[1] ? ": FAIL" : ": same");
    }
    printf("TWO_SLICE DONE\n"); return 0;
}
