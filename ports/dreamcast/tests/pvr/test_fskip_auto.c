/* Host test, see test_fskip_auto.sh. An update works for its time, then the game's wait holds it until `need` fields have been counted. */
#include <stdint.h>
#include <stdio.h>
static uint64_t now = 1000000;
static uint64_t dc_perf_clock(void) { return now; }
static uint32_t upd_us;
static void dc_perf_update(uint32_t us) { upd_us = us; }
#include "fs.inc"
#define FIELD 16683u
static uint64_t last; static unsigned need; static int hidden;
void __real_func_00500E10(uint32_t self) {
    (void)self;
    uint64_t f = now / FIELD;
    if (f < last + need) { f = last + need; now = f * FIELD + 50; }
    last = f;
}
/* 400 updates; pictures drawn of the last 80 */
static int run(unsigned fields, uint32_t drawn, uint32_t skipped, int hide) {
    fs_td = fs_ts = fs_calls = fs_phase = 0; fs_n = 1; fs_now = fs_pend = 0; fs_t0 = 0; fs_held = 0;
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
static int bad;
static void ck(const char *what, int got, int lo, int hi) {
    const int ok = got >= lo && got <= hi;
    printf("%-58s %2d of 80 pictures: %s\n", what, got, ok ? "ok" : "FAIL"); bad |= !ok;
}
int main(void) {
    ck("play, 25 ms drawn, 10 ms skipped", run(2, 25000, 10000, 0), 80, 80);
    ck("play, 32 ms drawn, 12 ms skipped", run(2, 32000, 12000, 0), 80, 80);
    ck("play, 45 ms drawn, 15 ms skipped", run(2, 45000, 15000, 0), 40, 40);
    ck("play, 80 ms drawn, 20 ms skipped", run(2, 80000, 20000, 0), 16, 16);
    ck("title, 12 ms drawn, one field", run(1, 12000, 6000, 0), 80, 80);
    ck("control, the wait counted as work: 25 ms drawn", run(2, 25000, 10000, 1), 10, 10);
    ck("control, the wait counted as work: 45 ms drawn", run(2, 45000, 15000, 1), 10, 10);
    puts(bad ? "FAIL" : "PASS");
    return bad;
}
