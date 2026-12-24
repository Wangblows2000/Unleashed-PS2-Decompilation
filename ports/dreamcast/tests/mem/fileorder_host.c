/* tests/mem/fileorder_host.sh: src/mem/dc_fileorder.c with the list of one run against the misses of another. */
#include "../../src/mem/dc_fileorder.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails;
#define FAIL(...) do { if (fails++ < 10) { printf("FAIL " __VA_ARGS__); printf("\n"); } } while (0)
uint32_t dc_adxf_entry_lba(uint32_t part, uint32_t idx) { return part ? 0 : idx == 4000 ? 0 : 1000 + idx * 10; }
#define SA(p) (1000 + (p) * 10)
#define READ_S 0.175                                     /* a page: seek, about 2 commands (GDLAT runs) */
#define DUTY 0.3                                         /* .. in play the drive is ours for this share of the time */
static struct { double t; int pg, ms; } ev[128];
static int nev;
/* the misses in time order; slots: VRAM slots for pages not asked for yet. Returns the ms of waits spared, *all: of all waits in play */
static double play(uint32_t id, int slots, double *all) {
    double t = nev ? ev[0].t : 0, spared = 0;
    uint8_t held[8192] = { 0 };
    int nheld = 0;
    dc_fo_stage(id);
    for (int e = 0; e < nev; e++) {
        while (nheld < slots) {                          /* until this miss */
            uint32_t sa, off; int i = -1;
            for (uint32_t k = 0; (i = dc_fo_next(k, &sa, &off)) >= 0 && held[(sa - 1000) / 10]; k++) ;
            if (i < 0) break;
            const double c = t < 0 ? READ_S : READ_S / DUTY;
            if (t + c > ev[e].t) break;
            t += c; held[(sa - 1000) / 10] = 1; nheld++;
        }
        if (t < ev[e].t) t = ev[e].t;                    /* nothing to do, or the page is read by the game itself */
        const int p = ev[e].pg, h = held[p];
        if (ev[e].t >= 0 && ev[e].ms > 40) { *all += ev[e].ms; spared += h ? ev[e].ms : 0; }
        if (h) { held[p] = 0; nheld--; } else t += ev[e].ms / 1000.0;
        dc_fo_asked(SA(p), 0);
    }
    return spared;
}
static void order(void) {                                /* the cursor: after the page asked for last, then the start; asked for and hopeless ones left out */
    uint32_t sa, off, a[FO_MAX], n;
    const uint32_t id = fo_first[1][0];
    dc_fo_stage(0x7777); if (dc_fo_n() || dc_fo_next(0, &sa, &off) >= 0 || dc_fo_find(SA(256), 0) >= 0) FAIL("a stage without a list has one");
    dc_fo_asked(SA(256), 0); dc_fo_tried(0, 0);
    dc_fo_stage(id); n = dc_fo_n();
    if (n != (uint32_t)(fo_first[2][1] - fo_first[1][1]) || n < 4) { FAIL("stage 0x%x: %u pages", (unsigned)id, (unsigned)n); return; }
    for (uint32_t i = 0; i < n; i++) { if (dc_fo_next(i, &a[i], &off) != (int)i) FAIL("place %u", (unsigned)i); }
    if (dc_fo_next(n, &sa, &off) >= 0) FAIL("past the end");
    if (dc_fo_find(a[2], 32767) != 2 || dc_fo_find(a[2], 0u - 32767u) != 2 || dc_fo_find(a[2], 32768) >= 0 || dc_fo_find(a[2] + 1, 0) >= 0) FAIL("half a page");
    dc_fo_asked(a[1], 64);
    if (dc_fo_next(0, &sa, &off) != 2 || dc_fo_next(n - 2, &sa, &off) != 0 || dc_fo_next(n - 1, &sa, &off) >= 0 || !dc_fo_was(1) || dc_fo_was(2)) FAIL("after an ask");
    for (int k = 0; k < 4; k++) { if (dc_fo_next(0, &sa, &off) != 2) FAIL("try %d", k); dc_fo_tried(2, 0); }
    if (dc_fo_next(0, &sa, &off) != 3) FAIL("a hopeless page");
    dc_fo_stage(id); if (dc_fo_next(0, &sa, &off) != 0 || dc_fo_was(1)) FAIL("a new play");
}
int main(int argc, char **argv) {
    static const int S[] = { 4, 8, 16 };
    static char l[4096];
    double sp[3] = { 0 }, all[3] = { 0 };
    FILE *f = fopen("tests/mem/fileorder_runs.txt", "r");
    if (argc < 2 || !f) return 2;
    order();
    while (fgets(l, sizeof l, f)) {
        char *w = strtok(l, " \n"); if (!w || w[0] != '0') continue;
        const uint32_t id = (uint32_t)strtoul(w, 0, 0); w = strtok(0, " \n");
        if (!w || strcmp(w, argv[1])) continue;
        for (nev = 0; (w = strtok(0, " \n")) && nev < 128; nev++) if (sscanf(w, "%lf:%d:%d", &ev[nev].t, &ev[nev].pg, &ev[nev].ms) != 3) return 2;
        for (int k = 0; k < 3; k++) sp[k] += play(id, S[k], &all[k]);
    }
    for (int k = 0; k < 3; k++) printf("fileorder_host: misses of bench%sw, %d slots: %.0f of %.0f ms spared (%.0f %%)\n", argv[1], S[k], sp[k], all[k], 100 * sp[k] / all[k]);
    if (sp[1] * 3 < all[1]) FAIL("under a third with 8 slots");
    printf("fileorder_host: %d failures\n", fails);
    return fails != 0;
}
