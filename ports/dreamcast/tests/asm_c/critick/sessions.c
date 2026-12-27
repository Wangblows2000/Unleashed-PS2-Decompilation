/* sessions: the same calls at the same points (vblanks inside calls too), tick always (mode 0) or only with work (mode 1): one log each: every call's
 * result, every call to the sound side, stream states and a sum of the CRI memory each frame.
 * sessions MODE SEED FRAMES LOG [ORIGINAL]: ORIGINAL 1 also starts streams the original decoder plays (from memory, from
 * disc with read errors, missing files) */
#include "sim.c"
static u32 seed; static u32 rnd(u32 n) { seed = seed * 1103515245u + 12345; return (seed >> 12) % n; }
static int stackw(u32 a) { for (int i = 2; i <= nth; i++) if (a >= th[i].stk && a < th[i].stk + th[i].ssz) return 1; return 0; }
static uint8_t ign[0x140000 / 4];
#define M0 0x780000u
static void mkign(void) {
    for (u32 a = M0; a < 0x8BF000; a += 4) if (stackw(a) || (a >= 0x784D50 && a < 0x784D68) || (a >= 0x7A2328 && a < 0x7A2348) || a == 0x790648 || a == 0x78C610 || a == 0x78C614 || a == 0x7A2324 || (a >= 0x7B0000 && a < 0x8B9000)) ign[(a - M0) / 4] = 1;
    for (int i = 0; i < 16; i++) { u32 h = 0x790650 + 0x44 * i; if (*(uint8_t *)P(h)) { ign[(h + 8 - M0) / 4] = ign[(h + 0x40 - M0) / 4] = 1; ign[(((*(u32 *)P(h + 0x14) + 0x3C) & 0x1fffffff) - M0) / 4] = 1; } }
}
static u32 msum(void) { u32 h = 2166136261u; const u32 *m = P(M0); for (u32 i = 0; i < 0x13F000 / 4; i++) if (!ign[i]) h = (h ^ m[i]) * 16777619u; return h; }
static FILE *lg; static void flushlog(void) { tr[trn] = 0; fputs(tr, lg); trn = 0; }
static void frame(void) { waitvs(); flushlog(); fprintf(lg, "%ld mem %08x\n", fields, msum()); }
static u32 api(const char *n, u32 f, u32 a, u32 b, u32 c, u32 d) {
    inj_at = rnd(4) ? -1 : (long)rnd(6000); u32 r = call(f, a, b, c, d); inj_at = -1; flushlog(); fprintf(lg, "%ld %s(%x,%x,%x) = %x\n", fields, n, a, b, c, r); return r;
}
enum { NA = 5 }; static u32 A_[NA], X_; static u32 memlen[2];
static void mkobjs(void) { static const int nc[NA] = { 2, 2, 2, 2, 1 }; for (int i = 0; i < NA; i++) { A_[i] = api("create", 0x6aade0, nc[i], 0x1000000 + i * 0x60000, 0x581e4, 0); if (i == 1) X_ = api("aixcreate", 0x6b0ab0, 2, 2, 0x1200000, 0xb0388); } }
static const char *nm(void) { static const char *l[] = { "ADX\\SYS/TITLE.ADX", "ADX\\STG/CHN.ADX", "ADX\\VO/TALK01.ADX", "ORIG.ADX", "NOFILE.ADX" }; u32 k = rnd(20); return l[k < 18 ? k % 3 : k - 15]; }
static int origs = 1;
static void op(void) {
    static u32 sb = 0x1400000; u32 h = A_[rnd(NA)]; sb = 0x1400000 + rnd(16) * 64;
    switch (rnd(24)) {
    case 0: case 1: { const char *n = nm(); if (!origs) n = "ADX\\STG/CHN.ADX"; strcpy(P(sb), n); g_ast_len = rnd(3) ? 60 + rnd(300) : 3000; if (rnd(2)) api("pause", 0x6ad750, h, 1, 0, 0); api("vol", 0x6ac710, h, (u32)-(int)rnd(960), 0, 0); api("startfname", 0x6ae8c8, h, sb, 0, 0); break; }
    case 2: api("startafs", 0x6ae668, h, 0, rnd(50), 0); break;
    case 3: case 4: if (origs) { int k = rnd(2); if (h == A_[4]) k = 1; api("startmem", 0x6ae980, h, 0x1500000 + k * 0x40000, memlen[k], 0); } break;
    case 5: case 6: api("stop", 0x6ab8b8, h, 0, 0, 0); break;
    case 7: case 8: api("pause", 0x6ad750, h, rnd(2), 0, 0); break;
    case 9: case 10: api("vol", 0x6ac710, h, (u32)-(int)rnd(960), 0, 0); break;
    case 11: { for (int k = 0; k < 30; k++) { api("fade", 0x6ac710, h, (u32)-(k * 30), 0, 0); frame(); } break; }
    case 12: strcpy(P(sb), origs && rnd(2) ? "ORIG.AIX" : "ADX\\STG_S/CHN.AIX"); api("aixvol", 0x6b2cd0, X_, 0, 0, 0); api("aixpause", 0x6b1e90, X_, 1, 0, 0); api("aixstart", 0x6b1360, X_, sb, 0, 0); break;
    case 13: api("aixpause", 0x6b1e90, X_, rnd(2), 0, 0); break;
    case 14: api("aixstop", 0x6b16b8, X_, 0, 0, 0); break;
    case 15: api("aixtrvol", 0x6b2e70, X_, rnd(2), (u32)-(int)rnd(960), 0); break;
    case 16: if (!rnd(3)) { int i = rnd(NA); api("destroy", 0x6ab278, A_[i], 0, 0, 0); if (rnd(2)) frame(); A_[i] = api("create", 0x6aade0, i < 4 ? 2 : 1, 0x1000000 + i * 0x60000, 0x581e4, 0); } break;
    case 17: api("pan", 0x6ac5a0, h, rnd(2), rnd(31) - 15, 0); break;
    case 18: if (!rnd(4)) { api("gotoborder", 0x6a4de8, *(u32 *)P(0x784D8C), rnd(2), 0, 0); } break;
    case 19: api("exec", 0x6a62f8, 0, 0, 0, 0); break;                         /* ADXM_ExecMain, as the loaders */
    case 20: if (!rnd(6)) { api("aixdestroy", 0x6b0f48, X_, 0, 0, 0); X_ = api("aixcreate", 0x6b0ab0, 2, 2, 0x1200000, 0xb0388); } break;
    case 21: for (int i = 0; i < NA; i++) api("pauseall", 0x6ad750, A_[i], 1, 0, 0); break;
    case 22: for (int i = 0; i < NA; i++) api("resumeall", 0x6ad750, A_[i], 0, 0, 0); break;
    default: break; }
}
static void status(void) { for (int i = 0; i < NA; i++) { u32 s = call(0x6ab9a8, A_[i], 0, 0, 0), r = call(0x6ad6e8, A_[i], 0, 0, 0); fprintf(lg, "%x/%x ", s, r); } fprintf(lg, "aix %x v %x\n", call(0x6b17a0, X_, 0, 0, 0), *(u32 *)P(0x784038)); }
/* seed 0: the calls behind the stream lines of two recorded runs (Dragon Road with pause and resume; new game: title, opening movie, town,
 * stage, Chip's voice line), starts paused and let go when ready as the game does */
static void fr(int n) { while (n-- > 0) { frame(); status(); } }
static void play(u32 h, const char *n, int len, int others) {
    strcpy(P(0x1400000), n); g_ast_len = len; api("vol", 0x6ac710, h, 0, 0, 0); api("pause", 0x6ad750, h, 1, 0, 0); api("startfname", 0x6ae8c8, h, 0x1400000, 0, 0);
    for (int i = 0; i < 60 && !api("ready", 0x6ad6e8, h, 0, 0, 0); i++) fr(1); if (!others) api("pause", 0x6ad750, h, 0, 0, 0);
}
static void playx(const char *n) {
    strcpy(P(0x1400000), n); g_ast_len = 100000; api("aixvol", 0x6b2cd0, X_, (u32)-960, 0, 0); api("aixpause", 0x6b1cf8, X_, 1, 1, 0); api("aixloop", 0x6b1b40, X_, 1, 0, 0); api("aixstart", 0x6b1360, X_, 0x1400000, 0, 0);
    for (int i = 0; i < 40; i++) fr(1); for (int v = -960; v <= 0; v += 96) { api("aixvol", 0x6b2cd0, X_, v, 0, 0); fr(1); }
}
static void recorded(void) {
    fr(100); play(A_[0], "ADX\\SYS/TITLE.ADX", 100000, 1); play(A_[1], "ADX\\SYS/TITLE_FX.ADX", 330, 1); fr(190); api("pause", 0x6ad750, A_[0], 0, 0, 0); api("pause", 0x6ad750, A_[1], 0, 0, 0); fr(400);
    for (int v = 0; v >= -960; v -= 32) { api("fade", 0x6ac710, A_[0], v, 0, 0); fr(1); } api("stop", 0x6ab8b8, A_[0], 0, 0, 0); api("stop", 0x6ab8b8, A_[1], 0, 0, 0); fr(300);     /* movie: no CRI call */
    play(A_[0], "ADX\\TWN/MYK_DAY.ADX", 100000, 0); fr(500); api("stop", 0x6ab8b8, A_[0], 0, 0, 0); for (int i = 0; i < 40; i++) { api("exec", 0x6a62f8, 0, 0, 0, 0); if (!(i % 5)) fr(1); }      /* stage change */
    playx("ADX\\STG_S/MYK.AIX"); fr(300); play(A_[4], "ADX\\VOICE/ENG/C_TALK/01/V_014.ADX", 150, 0); for (int i = 0; i < 20; i++) { api("aixtrvol", 0x6b2e70, X_, i & 1, (u32)-(i * 20), 0); fr(1); } fr(200); api("stop", 0x6ab8b8, A_[4], 0, 0, 0); fr(200);
    api("aixstop", 0x6b16b8, X_, 0, 0, 0); fr(60); playx("ADX\\STG_S/CHN.AIX"); fr(500); for (int p = 0; p < 3; p++) { api("aixpause", 0x6b1e90, X_, 1, 0, 0); for (int i = 0; i < 5; i++) api("pauseall", 0x6ad750, A_[i], 1, 0, 0); fr(60 + 100 * p); api("aixpause", 0x6b1e90, X_, 0, 0, 0); for (int i = 0; i < 5; i++) api("resumeall", 0x6ad750, A_[i], 0, 0, 0); fr(120); }
    api("aixstop", 0x6b16b8, X_, 0, 0, 0); play(A_[2], "ADX\\SYS/RESULT.ADX", 200, 0); fr(300); for (int i = 0; i < 5; i++) api("destroy", 0x6ab278, A_[i], 0, 0, 0); api("aixdestroy", 0x6b0f48, X_, 0, 0, 0); fr(20); mkobjs(); fr(20);
}
int main(int c, char **v) {
#ifdef NMUT
    MUT = getenv("MUT") ? atoi(getenv("MUT")) : 0;
#endif
    mode = atoi(v[1]); seed = atoi(v[2]) * 2654435761u + 1; int nf = atoi(v[3]); lg = fopen(v[4], "w"); if (c > 5) origs = atoi(v[5]); ee_limit = 1L << 60;
    boot(); mkign(); memlen[0] = mkadx(0x1500000, 2, 24000, 0); memlen[1] = mkadx(0x1540000, 1, 9000, 0); mkobjs();
    cderr_every = seed % 3 ? 0 : 7;
    long s0 = ee_steps; if (atoi(v[2]) == 0) recorded(); else for (int f = 0; f < nf; f++) { while (!rnd(3)) op(); if (!rnd(40)) for (int k = rnd(4); k > 0; k--) vblank(); frame(); status(); }
    /* one stream more than ever before, after quiet ticks: a slot no look has seen (all others are taken before the first tick and used again) */
    for (int f = 0; f < 20; f++) frame();
    { const u32 h = api("create", 0x6aade0, 1, 0x1300000, 0x581e4, 0); if (origs) { frame(); api("startmem", 0x6ae980, h, 0x1540000, memlen[1], 0); } for (int f = 0; f < 60; f++) { frame(); status(); } }
    if (mode) { fprintf(stderr, "slots taken inside create functions:"); for (int i = 0; i < T_N; i++) fprintf(stderr, " %ld", ntook[i]); fprintf(stderr, "\n"); }
    fprintf(lg, "end\n"); fclose(lg); printf("mode %d seed %s: fields %ld, quiet %ld of %ld ticks, main-side %ld of %ld, steps a field %ld, packets %ld with entries of %ld\n", mode, v[2], fields, nquiet, nticks, nskipsrv, nsrv, (ee_steps - s0) / fields, ndma - nempty, ndma);
}
