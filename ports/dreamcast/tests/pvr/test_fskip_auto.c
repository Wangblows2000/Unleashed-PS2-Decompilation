/* Host test, see test_fskip_auto.sh. An update works for its time, then the game's wait holds it until `need` fields have been counted. */
#include <stdint.h>
#include <stdio.h>
static uint64_t now = 1000000;
static uint64_t dc_perf_clock(void) { return now; }
static uint32_t dc_perf_skip;
static uint32_t upd_us;
static void dc_perf_update(uint32_t us) { upd_us = us; }
#include "fs.inc"
#ifndef FS_CLEAR
#define FS_CLEAR (fs_ln[0] = fs_ln[1] = 0)
#endif
#define FIELD 16683u
static uint64_t last; static unsigned need; static int hidden;
void __real_func_00500E10(uint32_t self) {
    (void)self;
    uint64_t f = now / FIELD;
    if (f < last + need) { f = last + need; now = f * FIELD + 50; }
    last = f;
}
/* 400 updates; pictures drawn of the last 80 */
static int keep;                            /* the next run goes on from the last one */
static int run(unsigned fields, uint32_t drawn, uint32_t skipped, int hide) {
    if (!keep) { fs_td = fs_ts = fs_calls = fs_phase = 0; fs_n = 1; fs_now = fs_pend = 0; fs_t0 = 0; fs_held = 0; FS_CLEAR; }
    need = fields; hidden = hide; last = now / FIELD;
    int pics = 0;
    for (int i = 0; i < 400; i++) {
        fs_calls = 1;                       /* the displayer calls of this update; its window runs the last one's packets (fs_pend) */
        now += fs_pend ? skipped : drawn;
        if (hidden) __real_func_00500E10(0); else __wrap_func_00500E10(0);
        if (!dc_fskip_flip(1) && i >= 320) pics++;
    }
    return pics;
}
/* one update of `stall` us among steady ones (a disc read, a page-in), in a drawn or a skipped update: how long N stays above the steady one, ms.
 * every: another one each so many updates (0: just one), then the share of updates with a raised N, in % */
static int stalled(uint32_t drawn, uint32_t skipped, uint32_t stall, int in_drawn, int every) {
    run(2, drawn, skipped, 0);
    const uint32_t n0 = fs_n; uint64_t t0 = 0, t1 = 0; int left = 1, up = 0;
    for (int i = 0; i < 600; i++) {
        fs_calls = 1;
        uint32_t w = fs_pend ? skipped : drawn;
        if (every ? i % every == 0 : left && fs_pend == !in_drawn) { w = stall; left = 0; if (!t0) t0 = now + stall; }
        now += w;
        __wrap_func_00500E10(0);
        dc_fskip_flip(1);
        if (fs_n > n0) { t1 = now; up++; }
    }
    return every ? up * 100 / 600 : t1 > t0 ? (int)((t1 - t0) / 1000) : 0;
}
static int bad;
static void ckt(const char *what, int got, int hi, const char *unit) {
    printf("%-58s %5d %s: %s\n", what, got, unit, got <= hi ? "ok" : "FAIL"); bad |= got > hi;
}
static void ck(const char *what, int got, int lo, int hi) {
    const int ok = got >= lo && got <= hi;
    printf("%-58s %2d of 80 pictures: %s\n", what, got, ok ? "ok" : "FAIL"); bad |= !ok;
}
int main(void) {
    ck("play, 25 ms drawn, 10 ms skipped", run(2, 25000, 10000, 0), 80, 80);
    ck("play, 32 ms drawn, 12 ms skipped", run(2, 32000, 12000, 0), 80, 80);
    ck("play, 45 ms drawn, 15 ms skipped", run(2, 45000, 15000, 0), 40, 40);
    ck("play, 80 ms drawn, 20 ms skipped", run(2, 80000, 20000, 0), 40, 40);
    ck("tutorial: 60 ms drawn, 35 ms skipped", run(2, 60000, 35000, 0), 40, 40);
    ck("tutorial: 120 ms drawn, 60 ms skipped", run(2, 120000, 60000, 0), 40, 40);
    ck("skipping saves little: 50 ms drawn, 45 ms skipped", run(2, 50000, 45000, 0), 79, 80);
    ck("title, 12 ms drawn, one field", run(1, 12000, 6000, 0), 80, 80);
    ck("control, the wait counted as work: 25 ms drawn", run(2, 25000, 10000, 1), 40, 80);
    ck("control, the wait counted as work: 45 ms drawn", run(2, 45000, 15000, 1), 40, 40);
    ckt("45 / 15 ms, one 200 ms stall in a drawn update: N up for", stalled(45000, 15000, 200000, 1, 0), 0, "ms");
    ckt("45 / 15 ms, one 1 s stall in a drawn update: N up for", stalled(45000, 15000, 1000000, 1, 0), 0, "ms");
    ckt("45 / 15 ms, one 1 s stall in a skipped update: N up for", stalled(45000, 15000, 1000000, 0, 0), 0, "ms");
    ckt("30 / 12 ms, one 1 s stall: N up for", stalled(30000, 12000, 1000000, 1, 0), 0, "ms");
    ckt("45 / 15 ms, a 300 ms stall every 7th update: N up in", stalled(45000, 15000, 300000, 1, 7), 0, "% of the updates");
    run(2, 45000, 15000, 0); keep = 1; ck("the load turns heavy (45 -> 80 ms drawn): still every second one", run(2, 80000, 20000, 0), 40, 40);
    ck("and light again", run(2, 45000, 15000, 0), 40, 40); keep = 0;
    puts(bad ? "FAIL" : "PASS");
    return bad;
}
