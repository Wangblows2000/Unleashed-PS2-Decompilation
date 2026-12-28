/* dc_nnmesh_call == dc_vu1_call(0) and then dc_nnmesh_run: VU state, the walk's block (dc_vu1_glue), the kept old constants, the PRMODE writes, every call of the strips with its arguments and
 * the state they see; and where it answers 0 nothing is changed.  Random states around the common one.  TEST ONLY, host: tests/vu1/call_eq.sh */
#ifndef VU1_C
#define VU1_C "../../src/platform/dc_vu1.c"
#endif
#include VU1_C
#undef pm
#undef pm_n
#undef ng
#undef vif
const dc_vu1_prog_t dc_vu1_progs[DC_VU1_MAXPROG]; const unsigned dc_vu1_nprogs = 8;
static uint32_t rs = 1; static uint32_t rn(void) { rs = rs * 1664525u + 1013904223u; return rs >> 8; }
static uint32_t H, seed, pr_ok, plains, runs_; static void hw(const void *p, size_t n) { const uint8_t *b = p; while (n--) H = (H ^ *b++) * 16777619u; }
static void state(void) { hw(&dc_vu1, sizeof dc_vu1); hw(&dc_vu1_glue, sizeof dc_vu1_glue); }
static uint32_t took(uint32_t n) { H = (H ^ n) * 16777619u; const uint32_t r = (seed = seed * 69069u + 1) >> 9; return r % 3 ? n : r / 3 % (n + 1); }
int gs_pvr_prmode(uint32_t v) { H = (H ^ v) * 16777619u; return pr_ok; }
uint32_t dc_strip_plain(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t **p, const uint32_t t[2]) {
    plains++; state(); hw(&f, 4); hw(&h, 8); hw(p, 8); hw(t, 8); const uint32_t c = took(h->nb); *p += 7 * c; if (c) { v->tops = t[(c - 1) & 1]; v->tpc = 99; } return c; }
uint32_t dc_strip_run(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const struct dc_nnmesh_pk *b, uint32_t n, const uint32_t **p, const uint32_t t[2]) {
    runs_++; state(); hw(&f, 4); hw(&h, 8); hw(&b, 8); hw(p, 8); hw(t, 8); const uint32_t c = took(n); *p += 5 * c; if (c) { v->tops = t[(c - 1) & 1]; v->tpc = 98; } return c; }
static uint32_t recs, lits;
uint32_t dc_strip_lit(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t t[2]) {   /* all of it or nothing */
    lits++; state(); hw(&f, 4); hw(&h, 8); hw(t, 8); const uint32_t c = took(h->nb) & 1 ? h->nb : 0; if (c) { v->tops = t[(c - 1) & 1]; v->tpc = 96; } return c; }
uint32_t dc_strip_rec(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t **p, const uint32_t t[2]) {
    recs++; state(); hw(&f, 4); hw(&h, 8); hw(p, 8); hw(t, 8); const uint32_t c = took(h->nb); *p += 3 * c; if (c) { v->tops = t[(c - 1) & 1]; v->tpc = 97; } return c; }
static struct { dc_vu1_t v; struct dc_vu1_glue g; uint32_t H, cl, wl, vc[128], ub, mb; dc_nnmesh_stats_t ns; uint32_t calls[DC_VU1_MAXPROG]; } A, B, C;
static uint32_t cl, wl, vc[128], ub, mb;
#define GET(X) do { X.v = dc_vu1; X.g = dc_vu1_glue; X.H = H; X.cl = cl; X.wl = wl; memcpy(X.vc, vc, sizeof vc); X.ub = ub; X.mb = mb; X.ns = dc_nnmesh_stats; for (int i_ = 0; i_ < DC_VU1_MAXPROG; i_++) X.calls[i_] = dc_vu1_prog_calls[i_]; } while (0)
#define PUT(X) do { dc_vu1 = X.v; dc_vu1_glue = X.g; H = X.H; cl = X.cl; wl = X.wl; memcpy(vc, X.vc, sizeof vc); ub = X.ub; mb = X.mb; dc_nnmesh_stats = X.ns; for (int i_ = 0; i_ < DC_VU1_MAXPROG; i_++) dc_vu1_prog_calls[i_] = X.calls[i_]; } while (0)
static void tail_(dc_vu1_t *v) { (void)v; }
int main(void) {
    static uint32_t w[256] __attribute__((aligned(16))); uint32_t bad = 0, yes = 0, no = 0, rest = 0;
    for (uint32_t c = 0; c < CASES; c++) {
        const uint32_t odd = rn() % 3 == 0, what = odd ? rn() % 16 : 99;
        memset(&A, 0, sizeof A);
        for (uint32_t i = 200; i < 230; i++) for (int j = 0; j < 4; j++) A.v.mem[i].u[j] = rn();
        const uint32_t k = rn() % 5, s = 1 + rn() % 6, lit = rn() & 1, n16 = lit & rn();
        A.v.mem[504].u[0] = 0x8001u | rn() << 16; A.v.mem[504].u[1] = 0x10000000u; A.v.mem[504].u[2] = 0xE; A.v.mem[505].u[0] = rn(); A.v.mem[505].u[2] = 0x1B;
        A.v.tpc = rn() & 63; A.v.tops = rn() & 1023; A.v.itop = rn() & 1023;
        struct dc_vu1_glue *g = &A.g;
        g->v.itops = rn() & 1023; g->v.base = rn() & 1023; g->v.offset = rn() & 1023; g->v.dbf = rn() & 1; g->v.tops_cur = rn() & 1023; g->v.cl = rn() % 5; g->v.wl = rn() % 5; g->v.fast = rn() & 1; g->v.st = rn() % 3;
        g->kgen = rn() & 7; g->ng.gen = rn() & 7; g->ng.kind = rn() & 3; g->noted = rn() % 5; g->cnew = rn() & 1; g->undo_n = rn() % 9; g->native_on = 1; g->cur_prog = rn() & 7;
        g->ls = g->rs = s; g->lk = k + 2; g->lr = lit ? DC_STRIP_LIT | (n16 & 1 ? DC_STRIP_ITOF : 0) | (rn() & 1) | (rn() & 1 ? DC_STRIP_ENV : 0) | (rn() % 4 ? 0 : DC_STRIP_TWO) : rn() & 1 ? DC_STRIP_CLIP : DC_STRIP_NC;
        g->pm_n = 2; g->pm[0].a = 0; g->pm[0].n = 200; g->pm[0].idx = s; g->pm[1].a = 300; g->pm[1].n = 50; g->pm[1].idx = 7;
        for (int i = 0; i < DC_VU1_MAXPROG; i++) { note_k[i] = 1 + i % 7; sd_rn[i] = 0; A.calls[i] = 1 + i; }
        note_k[s] = g->lk; sd_rn[s] = g->lr; pr_ok = 1;
        const uint32_t nb = 1 + rn() % 5; dc_nm1_t *h = (dc_nm1_t *)w; memset(w, 0, sizeof w);
        w[0] = DC_NM1_MAGIC; w[1] = 200; h->nb = nb; h->fmt = lit ? DC_NM1_LIT | (n16 & 1 ? DC_SD_N16 : 0) : DC_NM1_TA;
        switch (what) {
        case 0: g->native_on = 0; break; case 1: g->ls = 0; note_k[0] = 0; break; case 2: g->rs = 7; break; case 3: g->lk = note_k[s] = rn() & 1; break; case 4: g->lk = note_k[s] = 7; break;
        case 5: g->v.mode = 1; break; case 6: g->v.mask = 5; break; case 7: A.v.mem[504].u[rn() % 3] ^= 1u << (rn() & 14); break; case 8: A.v.mem[505].u[2] ^= 1; break; case 9: pr_ok = 0; break;
        case 10: h->fmt ^= DC_NM1_LIT | DC_NM1_TA; break; case 11: g->lr = sd_rn[s] = 0; break; case 12: g->pm[0].a = 2; break; case 13: g->pm[0].idx = (s + 1) & 7; break; case 14: h->fmt = 0; break; case 15: g->tail = tail_; break; }
        A.H = 2166136261u; A.cl = rn() % 5; A.wl = rn() % 5;
        const uint32_t rec = rn() & 4;                           /* GP_CALL_NEXTM: then dc_nnmesh_next is asked behind the call */
        PUT(A); seed = c; const uint32_t r = dc_nnmesh_call(w, 200, vc, &ub, &mb, &cl, &wl, rec); GET(B);
        if (!r) { no++; B.H = A.H; if (memcmp(&A, &B, sizeof A)) { if (bad++ < 5) printf("case %u (%u): answered 0 and changed something\n", c, what); } continue; }
        yes++; if (what < 16 && what != 10 && what != 7) { if (bad++ < 5) printf("case %u: %u taken\n", c, what); }
        PUT(A); seed = c; rest_n = 0; dc_vu1_call(0); if (!rec || !dc_nnmesh_next(w, 200, vc, &ub, &mb, &cl, &wl)) dc_nnmesh_run(w, 200, vc, &ub, &mb, &cl, &wl); rest += rest_n; GET(C);
        if (memcmp(&B, &C, sizeof B)) { if (bad++ < 5) { const uint32_t *x = (void *)&B, *y = (void *)&C; for (uint32_t i = 0; i < sizeof B / 4; i++) if (x[i] != y[i]) { printf("case %u kind %u: word %u: %x, %x\n", c, k, i, x[i], y[i]); break; } } }
    }
    printf("call_eq: %u cases, taken %u (rest %u), refused %u, plain %u, runs %u, marked %u, lit %u, bad %u\n", CASES, yes, rest, no, plains, runs_, recs, lits, bad);
    return bad || yes < CASES / 3 || !rest || no < CASES / 20 || recs < CASES / 4 || lits < CASES / 8;
}
