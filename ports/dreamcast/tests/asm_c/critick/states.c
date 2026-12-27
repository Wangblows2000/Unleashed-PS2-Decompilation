/* states CASES [STATE FILES]: a state cri_quiet() accepts must be one on which the original vblank tick does nothing more than the
 * skip: memory, threads, IOP side and calls out are equal after both. Start states: middleware just set up with the game's
 * objects, and memory images of real runs (files of {u32 address, 64 KiB}, pointers to game functions as PS2 addresses:
 * mkstate.py); then CASES random changes of their control bytes. With a mutants.py file every mutant must fail. */
#include "sim.c"
#include <sys/wait.h>
#define W0 0x780000u        /* CRI data; stores elsewhere (work areas, 0x8Bxxxx) are logged one by one */
#define W1_ 0x7B0000u
#define X0 0x8B9000u
#define X1 0x8CB000u
typedef struct { uint8_t *m, *x; __typeof__(th) t; __typeof__(rmt) r; __typeof__(obj) o; __typeof__(sjx) s; __typeof__(dtx) d; ee_t e; int cur; __typeof__(chn) c; uint32_t live; __typeof__(g_slot) sl; long f, cd; u32 rd, er; } snap_t;
static struct { u32 a, v; } ulog[1 << 16]; static int nu;
static void onst(u32 a, u32 n) { a &= 0x1fffffff; if ((a >= W0 && a < W1_) || (a >= X0 && a < X1)) return; for (u32 b = a & ~3u; b < a + n; b += 4) { if (nu == 1 << 16) { fprintf(stderr, "ulog\n"); exit(7); } ulog[nu].a = b; ulog[nu++].v = *(u32 *)P(b); } }
static void save(snap_t *s) { if (!s->x) s->x = malloc(X1 - X0); memcpy(s->x, P(X0), X1 - X0); if (!s->m) s->m = malloc(W1_ - W0); memcpy(s->m, P(W0), W1_ - W0); memcpy(s->t, th, sizeof th); memcpy(s->r, rmt, sizeof rmt); memcpy(s->o, obj, sizeof obj); memcpy(s->s, sjx, sizeof sjx); memcpy(s->d, dtx, sizeof dtx); memcpy(s->c, chn, sizeof chn); s->e = E; s->cur = cur; s->live = rmt_live; memcpy(s->sl, g_slot, sizeof g_slot); s->f = fields; s->cd = cdend; s->rd = cdrd; s->er = cderr; }
static void load(const snap_t *s) { making_stale = 1; obj_live = (1u << MAXOBJ) - 1; memcpy(P(X0), s->x, X1 - X0); memcpy(P(W0), s->m, W1_ - W0); memcpy(th, s->t, sizeof th); memcpy(rmt, s->r, sizeof rmt); memcpy(obj, s->o, sizeof obj); memcpy(sjx, s->s, sizeof sjx); memcpy(dtx, s->d, sizeof dtx); memcpy(chn, s->c, sizeof chn); E = s->e; cur = s->cur; rmt_live = s->live; memcpy(g_slot, s->sl, sizeof g_slot); fields = s->f; cdend = s->cd; cdrd = s->rd; cderr = s->er; }
static int stackw(u32 a) { for (int i = 2; i <= nth; i++) if (a >= th[i].stk && a < th[i].stk + th[i].ssz) return 1; return 0; }
/* words with no reader outside the skipped servers */
static int ignored(u32 a) {
    if (a >= 0x784D50 && a < 0x784D68) return 1;                    /* thread counters A, B, main-side */
    if (a >= 0x7A2328 && a < 0x7A2348) return 1;                    /* server counters */
    if (a == 0x790648 || a == 0x78C610 || a == 0x78C614) return 1;  /* DTX counter; saved priority / thread of the last lock */
    if (a == 0x7A2324) return 1;                                    /* last lock owner */
    for (int i = 0; i < 16; i++) { u32 h = 0x790650 + 0x44 * i; if (!*(uint8_t *)P(h)) continue; if (a == h + 8 || a == h + 0x40) return 1; if (a == ((*(u32 *)P(h + 0x14) + 0x3C) & 0x1fffffff)) return 1; }
    return stackw(a) || (a >= 0x8A5000 && a < 0x8A6000) || (a >= 0x82B640 && a < 0x82B680);   /* stacks; SIF library's DMA log */
}
static void tick(int m) { mode = m; ee_sethook(0x6A61B8, m ? hk_waker : 0); ee_sethook(0x6A6310, m ? hk_wakesrv : 0); noworker = 1; vblank(); noworker = 0; }
static u32 seed; static u32 rnd(u32 n) { seed = seed * 1103515245u + 12345; return (seed >> 12) % n; }
typedef struct { u32 base, stride, n; const char *nm; } tab_t;
static const tab_t tabs[] = { { 0x784040, 0xC8, 16, "adxt" }, { 0x78C648, 0xB4, 16, "sjd" }, { 0x79AD40, 0x64, 16, "rna" }, { 0x78FE30, 0x40, 32, "dtr" }, { 0x790650, 0x44, 16, "dtx" }, { 0x7A17C0, 0x14, 32, "sjx" },
    { 0x78E6A0, 0x27C, 4, "aixp" }, { 0x78F0A8, 0x32C, 4, "aixt" }, { 0x78D1B0, 0x68, 40, "stm" }, { 0x7912E0, 0x48, 40, "cdv" }, { 0x781620, 0x34, 16, "adxf" }, { 0x78FD98, 0x80, 1, "drive" }, { 0x784D00, 0x110, 1, "glob" }, { 0x784CC0, 0x40, 1, "glob2" }, { 0x7988D8, 0x18, 1, "rnag" }, { 0x790638, 8, 1, "dtxg" }, { 0x7A2320, 0x40, 1, "sjg" } };
#define NT (sizeof tabs / sizeof *tabs)
static const u32 cbs[] = { 0x784E00, 0x78E22C, 0x78E234, 0x78E23C, 0x78E244, 0x78C634, 0x78C63C, 0x78E68C, 0x78E694, 0x78F094, 0x78F09C, 0x784000, 0x784008, 0x8B9B40 };
static const u32 locks[] = { 0x784D28, 0x784D30, 0x784CE8, 0x784D24, 0x784E04, 0x784DB8, 0x784DBC, 0x784DC8, 0x784DCC, 0x784D20, 0x7A2320, 0x7A2350, 0x7A2358, 0x784DFC, 0x78E250, 0x78E684, 0x78FDD4, 0x78D19C, 0x783FF8, 0x791270, 0x78FE10 };
static char mdesc[300];
static int isptr(u32 v) { v &= 0x1fffffff; return v >= 0xD0000 && v < 0x4000000; }
/* the bytes cri_quiet reads */
static const struct { u32 base; uint8_t n; uint16_t off[16]; } hot[] = { { 0x784040, 2, { 1, 2 } }, { 0x78C648, 3, { 1, 0xA8, 0xAC } }, { 0x79AD40, 14, { 0x50, 0x51, 0x52, 0x53, 0x54, 0x56, 0x58, 0x5A, 0x5B, 0x30, 0x38, 0x40, 0x44, 0x5C } }, { 0x78FE30, 1, { 1 } }, { 0x790650, 2, { 1, 2 } },
    { 0x7A17C0, 1, { 0xC } }, { 0x78E6A0, 1, { 1 } }, { 0x78F0A8, 3, { 1, 3, 0x320 } }, { 0x78D1B0, 6, { 1, 2, 0x49, 0x4A, 0x4B, 0x4C } }, { 0x7912E0, 1, { 0x1C } }, { 0x78FD98, 3, { 1, 2, 4 } } };
static void mutate(void) {
    making_stale = 1;
    int k = rnd(20);
    if (k == 0) { u32 c = cbs[rnd(sizeof cbs / 4)]; *(u32 *)P(c) = 0x6c4ad8; if (c != 0x784E00) *(u32 *)P(c + 4) = 0x784d00; sprintf(mdesc + strlen(mdesc), " cb %x", c); return; }
    if (k == 1 || k == 6) { u32 c = locks[rnd(sizeof locks / 4)]; *(u32 *)P(c) = 1; sprintf(mdesc + strlen(mdesc), " lock %x", c); return; }
    if (k == 2) { u32 t = rnd(8), s = rnd(6), a = 0x8BC640 + 72 * t + 12 * s; if (t != 2 && t != 4 && t != 6) return; *(u32 *)P(a) = rnd(5) ? 0x6c4ad8 : 0; *(u32 *)P(a + 4) = 0x784d00; sprintf(mdesc + strlen(mdesc), " svm %d %d", t, s); return; }
    if (k == 3) { u32 i = rnd(32), d = *(u32 *)P(0x8B9EB0 + 16 * i); if (!d) { d = 0x8BF000; *(u32 *)P(0x8B9EB0 + 16 * i) = d; } *(u32 *)P(d) = 0x6c4ad8; sprintf(mdesc + strlen(mdesc), " dev %d", i); return; }
    if (k == 4) {                /* a chunk on some SJ line */
        u32 i = rnd(32), h = 0x7A17C0 + 0x14 * i; if (*(uint8_t *)P(h) != 1) return; u32 sj = *(u32 *)P(h + 4), l = rnd(4), fr = *(u32 *)P(sj + 0x14);
        if (fr) { *(u32 *)P(sj + 0x14) = *(u32 *)P(fr); *(u32 *)P(fr) = *(u32 *)P(sj + 0x18 + 4 * l); *(u32 *)P(fr + 8) = 0x1000000; *(u32 *)P(fr + 12) = 64; *(u32 *)P(sj + 0x18 + 4 * l) = fr; sprintf(mdesc + strlen(mdesc), " sj %d line %d", i, l); } return; }
    if (k == 5) { int i = rnd(MAXOBJ), j = rnd(4); if (!obj[i].used) return; if (j == 0) { obj[i].flush = 1; } if (j == 1) { obj[i].flush = 1; rmt[obj[i].rmt[0]].idle = 0; } if (j == 2) { obj[i].flush = rnd(2); rmt_push(&rmt[obj[i].rmt[0]], 0, 64); } if (j == 3) { obj[i].playing = 1; obj[i].chn[0] = 48; chn[48].on = 2; chn[48].rate = 48000; rmt_push(&rmt[obj[i].rmt[0]], 0, 64); } sprintf(mdesc + strlen(mdesc), " rna-iop %d %d", i, j); return; }
    const tab_t *t = &tabs[rnd(NT)]; u32 i = 0;
    if (t->n > 1) { u32 l[64], c = 0; for (u32 j = 0; j < t->n; j++) if (*(uint8_t *)P(t->base + j * t->stride) == 1) l[c++] = j; if (c) i = l[rnd(c)]; else { if (t->base == 0x78D1B0 || t->base == 0x7912E0) return; } }
    u32 h = t->base + i * t->stride; u32 off = rnd(3) || t->n == 1 ? rnd(t->stride) : rnd(16), a, w; if (rnd(3)) for (u32 q = 0; q < sizeof hot / sizeof *hot; q++) if (hot[q].base == t->base) off = hot[q].off[rnd(hot[q].n)]; a = h + off; w = *(u32 *)P(a & ~3u);
    if (t->base == 0x790650 && ((off >= 0x10 && off < 0x20) || (off >= 0x30 && off < 0x40))) return;    /* the buffers' addresses, sizes and the DMA descriptor made of them */
    if (t->n > 1 && off == 0 && t->base != 0x781620) return;
    if (t->base == 0x784D00 && ((off & ~3u) >= 0x78 && (off & ~3u) < 0x94)) return;      /* thread ids */
    if (t->base == 0x784CC0 && off >= 0x30) return;      /* thread priorities, set once */
    if (t->base == 0x784CC0 && off < 0x10) { *(u32 *)P(a & ~7u) = 0x6c4ad8; sprintf(mdesc + strlen(mdesc), " %s+%x cb", t->nm, off); return; }
    if (t->base == 0x784D00 && off >= 0x100 && off < 0x104) return;
    if (isptr(w)) { if (t->base == 0x784040 && (off & ~3u) == 8 && isptr(w)) { static const uint8_t so[] = { 1, 1, 1, 2, 0x49, 0x4a, 0x4b, 0x4c }; u32 o = so[rnd(8)]; uint8_t v = rnd(6); *(uint8_t *)P(w + o) = v; sprintf(mdesc + strlen(mdesc), " %s%d->stm+%x=%x", t->nm, i, o, v); }
        else if (t->base == 0x784040 && (off & ~3u) == 0x94) { uint8_t v = rnd(6); *(uint8_t *)P(w + 1) = v; sprintf(mdesc + strlen(mdesc), " adxt%d->94+1=%x", i, v); }
        else if (t->base == 0x790650 && (off & ~3u) == 0xC) { *(u32 *)P(w) = 0; }
        return; }
    static const uint8_t vs[] = { 0, 1, 2, 3, 4, 5, 6, 1, 1, 2, 0xff, 0x80, 0x40, 1, 2, 3 }; uint8_t v = vs[rnd(16)]; *(uint8_t *)P(a) = v;
    if (isptr(*(u32 *)P(a & ~3u))) *(u32 *)P(a & ~3u) = w;
    sprintf(mdesc + strlen(mdesc), " %s%d+%x=%x", t->nm, i, off, v);
}
static long ncase, nq, nbad; static int maxbad = 5;
static snap_t S, A1, A2, G;
static int check(const char *st) {
    static char t1[65536]; trn = 0; tr[0] = 0; save(&S); nu = 0; ee_onstore = onst; ee_limit = ee_steps + 3000000; long f0 = fields;
    if (!cri_quiet()) { ee_onstore = 0; return 0; }
    long ne = ndma - nempty; tick(0); int full = ndma - nempty != ne; save(&A1); int n1 = nu; static u32 v1[1 << 16]; for (int i = 0; i < nu; i++) v1[i] = *(u32 *)P(ulog[i].a);
    tr[trn] = 0; snprintf(t1, sizeof t1, "%s", tr); trn = 0; tr[0] = 0; for (int i = nu; i-- > 0;) *(u32 *)P(ulog[i].a) = ulog[i].v; load(&S); fields = f0; long q0 = nquiet; tick(1); tr[trn] = 0; save(&A2); ee_onstore = 0; for (int i = nu; i-- > n1;) *(u32 *)P(ulog[i].a) = ulog[i].v; load(&S); mode = 0; ee_sethook(0x6A61B8, 0); ee_sethook(0x6A6310, 0);
    int bad = 0; char why[200] = "";
    if (nquiet == q0) bad = 2, strcpy(why, "not skipped");
    if (strcmp(t1, tr)) bad = 1, snprintf(why, sizeof why, "calls differ: %.60s | %.60s", t1, tr);
    if (full) bad = 1, strcpy(why, "a packet with entries");
    for (u32 a = W0; a < W1_ && !bad; a += 4) if (*(u32 *)(A1.m + a - W0) != *(u32 *)(A2.m + a - W0) && !ignored(a)) { bad = 1; sprintf(why, "%x: %x -> original %x, skip %x", a, *(u32 *)(S.m + a - W0), *(u32 *)(A1.m + a - W0), *(u32 *)(A2.m + a - W0)); }
    for (u32 a = X0; a < X1 && !bad; a += 4) if (*(u32 *)(A1.x + a - X0) != *(u32 *)(A2.x + a - X0)) { bad = 1; sprintf(why, "%x: original %x, skip %x", a, *(u32 *)(A1.x + a - X0), *(u32 *)(A2.x + a - X0)); }
    for (int i = 0; i < n1 && !bad; i++) if (v1[i] != ulog[i].v && !stackw(ulog[i].a) && ulog[i].a < 0x3E00000 && !(ulog[i].a >= 0x8A5000 && ulog[i].a < 0x8A6000)) { bad = 1; sprintf(why, "heap %x: %x -> %x", ulog[i].a, ulog[i].v, v1[i]); }
    for (int i = 1; i <= nth && !bad; i++) if ((A1.t[i].st == S_READY ? S_RUN : A1.t[i].st) != (A2.t[i].st == S_READY ? S_RUN : A2.t[i].st) || A1.t[i].wake != A2.t[i].wake || A1.t[i].prio != A2.t[i].prio) { bad = 1; sprintf(why, "thread %d: %x/%d, skip %x/%d", i, A1.t[i].st, A1.t[i].wake, A2.t[i].st, A2.t[i].wake); }
    if (!bad && (memcmp(A1.r, A2.r, sizeof rmt) || memcmp(A1.o, A2.o, sizeof obj))) bad = 1, strcpy(why, "sound side state");
    if (bad == 2) bad = 0;
    if (bad && nbad++ < maxbad) printf("  BAD %s:%s: %s\n", st, mdesc, why);
    return 1;
}
#ifdef NMUT
static struct { int cur; uint8_t dead[NMUT]; } *sh; static int every = 7;
static void mutants(const char *nm) { save(&G); int r = cri_quiet(); for (MUT = 1; MUT < NMUT; MUT++) if (!sh->dead[MUT] && (r ? !(ncase & every) : cri_quiet())) { load(&G); sh->cur = MUT; int b0 = nbad; maxbad = -1; check(nm); if (nbad != b0) { sh->dead[MUT] = 1; printf("KILLED %s\n", mutname[MUT]); nbad = b0; } load(&G); sh->cur = 0; } MUT = 0; }
#endif
/* a state as it comes, between any two calls and frames of streams the original decoder plays */
static void at(const char *nm) {
    int s1 = th[1].st; ncase++;
#ifdef NMUT
    every = 31; mutants(nm);
#else
    nq += check(nm);
#endif
    if (rnd(4) == 0) { static snap_t K; save(&K); mdesc[0] = 0; mutate();
#ifdef NMUT
        mutants(nm);
#else
        nq += check(nm);
#endif
        load(&K); mdesc[0] = 0; }
    th[1].st = s1;
}
static void frames(const char *nm, int n) { while (n-- > 0) { at(nm); if (rnd(8)) waitvs(); else vblank(); } }
static u32 A_[2], X_;
static void c1(u32 f, u32 a, u32 b, u32 c, u32 d) { call(f, a, b, c, d); at("play"); }
static void play(int rounds) {
    u32 l2 = mkadx(0x1500000, 2, 12000, 0), l1 = mkadx(0x1540000, 1, 6000, 0);
    for (int i = 0; i < rounds; i++) {
        int k = rnd(2), how = rnd(4); u32 h = how == 3 ? X_ : A_[k]; int x = how == 3; cderr_every = rnd(4) ? 0 : 5;
        if (rnd(2)) c1(x ? 0x6b1e90 : 0x6ad750, h, 1, 0, 0);
        strcpy(P(0x1400000), x ? rnd(4) ? "ORIG.AIX" : "NOFILE.AIX" : rnd(4) ? "ORIG.ADX" : "NOFILE.ADX");
        if (how < 2) c1(0x6ae980, h, k ? 0x1540000 : 0x1500000, k ? l1 : l2, 0); else c1(x ? 0x6b1360 : 0x6ae8c8, h, 0x1400000, 0, 0);
        frames("play", rnd(12)); c1(x ? 0x6b1e90 : 0x6ad750, h, 0, 0, 0); frames("play", rnd(30));
        if (rnd(3) == 0) { c1(x ? 0x6b1e90 : 0x6ad750, h, 1, 0, 0); frames("play", rnd(6)); c1(x ? 0x6b1e90 : 0x6ad750, h, 0, 0, 0); }
        if (!x && rnd(2)) c1(0x6ac710, h, (u32)-(int)rnd(900), 0, 0); if (!x && rnd(3) == 0) c1(0x6ac5a0, h, k ? 0 : rnd(2), rnd(20) - 10, 0);
        frames("play", rnd(3) ? rnd(20) : 60); if (rnd(3)) c1(x ? 0x6b16b8 : 0x6ab8b8, h, 0, 0, 0); frames("play", rnd(4));
        if (rnd(6) == 0 && !x) { c1(0x6ab278, h, 0, 0, 0); A_[k] = call(0x6aade0, k ? 1 : 2, 0x1000000 + (k ? 4 : 0) * 0x60000, 0x581e4, 0); }
    }
}
static void loadst(const char *f) {
    FILE *x = fopen(f, "rb"); if (!x) { perror(f); exit(2); } u32 iop[16]; for (int i = 0; i < 16; i++) iop[i] = *(u32 *)P(0x790650 + 0x44 * i + 0x18); static uint8_t b[65536]; u32 va;
    while (fread(&va, 4, 1, x) == 1 && fread(b, 65536, 1, x) == 1) for (u32 i = 0; i < 65536; i += 4) if (va + i >= 0x780000 && !(va + i < 0x900000 && (stackw(va + i) || (va + i >= 0x8A5000 && va + i < 0x8A6000)))) *(u32 *)P(va + i) = *(u32 *)(b + i);
    fclose(x); for (int i = 0; i < 16; i++) *(u32 *)P(0x790650 + 0x44 * i + 0x18) = *(u32 *)P(0x790650 + 0x44 * i + 0x34) = iop[i];
}
/* the frame wait's side: func_006A6310, then the main thread sleeps, the lower threads run, and the next vblank comes (it suspends
 * the thread again). Servers of type 6, the border
 * callback, end flags, lock counts and the thread's own state in every mix; no server or callback may lose its call */
static void hk_cbk(void) { T("cb %x\n", A(0)); ret(0); }
static void side(int m, snap_t *o) {
    ee_limit = ee_steps + 3000000; trn = 0; tr[0] = 0; ee_sethook(0x6A6310, m ? hk_wakesrv : 0); call(0x6a6310, 0, 0, 0, 0); th[1].st = S_WAIT; resched(); T("e08 %x\n", *(u32 *)P(0x784E08)); noworker = 1; vblank(); noworker = 0; th[1].st = S_RUN; ee_sethook(0x6A6310, 0); tr[trn] = 0; save(o);
}
static int mainside(void) {   /* 1: different */
    static char t1[65536]; int bad = 0; save(&S); side(0, &A1); snprintf(t1, sizeof t1, "%s", tr); load(&S); side(1, &A2);
    if (strcmp(t1, tr)) bad = 1;
    for (u32 a = W0; a < W1_ && !bad; a += 4) if (*(u32 *)(A1.m + a - W0) != *(u32 *)(A2.m + a - W0) && !ignored(a)) bad = 1;
    for (int i = 1; i <= nth && !bad; i++) if (A1.t[i].st != A2.t[i].st || A1.t[i].wake != A2.t[i].wake) bad = 1;
    load(&S); return bad;
}
static int sidetest(int n) {
    static const u32 w[] = { 0x784D24, 0x784CE8, 0x784DD8, 0x784DDC }; snap_t base = { 0 }; int bad = 0;
    th[1].st = S_RUN; seed = 5; ee_sethook(0x6A62F8, hk_cbk); save(&base);
    for (int i = 0; i < n; i++) { load(&base); *(u32 *)P(0x784E08) = rnd(2);
        for (int j = rnd(3); j-- > 0;) switch (rnd(4)) {
            case 0: *(u32 *)P(w[rnd(4)]) = 1; break;
            case 1: *(u32 *)P(0x8B9B40) = 0x6A62F8; break;
            case 2: { u32 a = SVM(6, rnd(6)); *(u32 *)P(a) = 0x6A62F8; *(u32 *)P(a + 4) = i; break; }
            case 3: { static const int st[] = { S_WAIT, S_WSUSP, S_WSUSP }; th[5].st = st[rnd(3)]; } }
#ifdef NMUT
        for (MUT = 1; MUT < NMUT; MUT++) if (!sh->dead[MUT] && !strncmp(mutname[MUT], "m: ", 3)) { sh->cur = MUT; if (mainside()) { sh->dead[MUT] = 1; printf("KILLED %s\n", mutname[MUT]); } sh->cur = 0; } MUT = 0;
#else
        bad += mainside();
#endif
    }
    printf("%-24s %d mixes, bad %d\n", "frame wait side", n, bad); fflush(stdout); return bad;
}
int main(int c, char **v) {
    ee_ctx = mdesc; int n = atoi(v[1]); setvbuf(stdout, 0, _IOLBF, 0); boot(); for (int i = 0; i < 5; i++) waitvs();
    u32 h[6]; for (int i = 0; i < 5; i++) { h[i] = call(0x6aade0, i < 4 ? 2 : 1, 0x1000000 + i * 0x60000, 0x581e4, 0); if (i == 1) X_ = call(0x6b0ab0, 2, 2, 0x1200000, 0xb0388); }
    A_[0] = h[0]; A_[1] = h[4]; for (int i = 0; i < 5; i++) waitvs();
#ifdef NMUT
    sh = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); int rt = 0;
#endif
    int fail = 0, noq = 0;
    { fflush(stdout); pid_t p = fork(); if (!p) _exit(sidetest(2000) != 0); int st; waitpid(p, &st, 0); if (st) { fail++; printf("frame wait side: status %x\n", st); } }
    for (int k = 0; k < c; k++) {
        fflush(stdout); pid_t p = fork();
        if (!p && k == 0) { th[1].st = S_RUN; seed = 77;
#ifdef NMUT
            seed += rt * 104729;
#endif
            play(n / 60 + 1); printf("%-24s %ld points, quiet %ld, bad %ld\n", "play", ncase, nq, nbad); fflush(stdout); _exit(nbad != 0); }
        if (!p) {
            const char *nm = k == 1 ? "boot" : v[k]; if (k > 1) loadst(v[k]); th[1].st = S_WAIT; th[3].st = th[4].st = S_WAIT; mdesc[0] = 0;
            snap_t base = { 0 }; int q = check(nm); save(&base); seed = k * 7919;
#ifdef NMUT
            seed += rt * 104729;
#endif

            for (int i = 0; i < n; i++) { load(&base); u32 s0 = seed; mdesc[0] = 0; int m = 1 + rnd(3); for (int j = 0; j < m; j++) mutate(); th[1].st = rnd(3) ? S_WAIT : S_READY; if (th[1].st == S_READY) sprintf(mdesc + strlen(mdesc), " main-runs"); if (rnd(2)) { *(u32 *)P(0x784D3C) = 1; } if (rnd(2)) th[*(u32 *)P(0x784D8C)].st = S_WAIT; if (rnd(16) == 0) th[3 + rnd(2)].st = S_WSUSP; ncase++;
#ifdef NMUT
                mutants(nm);
#else
                nq += check(nm);
#endif
            }
            printf("%-24s quiet %d, mutated %ld, still quiet %ld, bad %ld\n", nm, q, ncase, nq, nbad); fflush(stdout); _exit(nbad ? 1 : q ? 0 : 9);
        }
        int st; waitpid(p, &st, 0);
#ifdef NMUT
        if (sh->cur) { printf("KILLED %s (stops)\n", mutname[sh->cur]); sh->dead[sh->cur] = 1; sh->cur = 0; rt++; k--; continue; }
#endif
 if (st) { if (WIFEXITED(st) && WEXITSTATUS(st) == 9) noq++; else fail++; if (!WIFEXITED(st)) printf("%s: signal %d\n", v[k], WTERMSIG(st)); }
    }
#ifdef NMUT
    for (int i = 1; i < NMUT; i++) if (!sh->dead[i]) printf("ALIVE %d %s\n", i, mutname[i]);
#endif
    printf("states %d, failing %d, not quiet %d\n", c - 1, fail, noq); return fail != 0;
}
