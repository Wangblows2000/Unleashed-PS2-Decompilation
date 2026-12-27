/* rd_piece / rd_adxf of src/aica/cri_adxt_dc.c (cut out by host_rdpiece.sh) over a disc with bad places: a piece that stays bad is silence,
 * the stream goes on, the tries take a bounded time and end at a Stop. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define ADXF_SCT_SIZE 2048
#define ADXF_SEEK_SET 0
#define SCT 300
typedef struct { int pos; } *ADXF; static struct { int pos; } F;
typedef struct { ADXF f; uint8_t *cache; uint32_t c_off, c_len, c_max; int bad; uint32_t gen, wgen; char name[8]; } slot_t;
static uint64_t now, stop_at; static int tries, sleeps, bad_lo, bad_hi, heal; 
#define NSLOT 6
static slot_t g_slot[NSLOT]; static int who;
#define S g_slot[0]
static uint8_t cache[65536];
static uint64_t timer_ms_gettime64(void) { return now; }
static void thd_sleep(unsigned ms) { now += ms; sleeps++; if (stop_at && now >= stop_at) g_slot[who].gen++, stop_at = 0; }
static int32_t ADXF_Seek(ADXF f, int32_t p, int t) { (void)t; if (p > SCT) p = SCT; f->pos = p; return p; }
static int32_t ADXF_GetFsizeSct(ADXF f) { (void)f; return SCT; }
static uint8_t byte(uint32_t o) { return (uint8_t)(o * 2654435761u >> 24); }
static int32_t ADXF_DcReadTry(ADXF f, int32_t n, void *b, int k) {
    (void)k; if (n > SCT - f->pos) n = SCT - f->pos;
    tries++; now += 80;
    if (f->pos < bad_hi && f->pos + n > bad_lo && heal-- > 0) { memset(b, 0x55, (size_t)n * 1024); return -1; }
    for (int32_t i = 0; i < n * 2048; i++) ((uint8_t *)b)[i] = byte((uint32_t)f->pos * 2048u + (uint32_t)i);
    return n;
}
#include "rd.inc"
static int bad;
#define CK(c, ...) do { if (!(c)) { bad++; printf("  BAD: " __VA_ARGS__); printf("\n"); } } while (0)
static void whole(const char *nm, int lo, int hi, int h, uint64_t stop, int want_sil, int want_tries, uint64_t max_ms) {
    static uint8_t d[4096]; int sil = 0, end = 0; uint32_t o;
    memset(g_slot, 0, sizeof g_slot); S.f = (ADXF)&F; S.cache = cache; S.c_max = sizeof cache; F.pos = 0; bad_lo = lo; bad_hi = hi; heal = h; tries = sleeps = 0; now = 1000; stop_at = stop;
    for (o = 0; o < SCT * 2048u; o += 4096) {
        memset(d, 0xEE, sizeof d);
        if (rd_adxf(&S, o, d, 4096) != 4096) { end = 1; break; }
        int s = 1, g = 1; for (uint32_t i = 0; i < 4096; i++) { if (d[i] != 0x80) s = 0; if (d[i] != byte(o + i)) g = 0; }
        CK(s || g, "%s: neither the data nor silence at %u", nm, o); sil += s;
    }
    CK(sil * 2 == want_sil, "%s: %d sectors silent, want %d", nm, sil * 2, want_sil); CK(tries == want_tries, "%s: %d tries, want %d", nm, tries, want_tries);
    CK(now - 1000 <= max_ms, "%s: %u ms", nm, (unsigned)(now - 1000)); CK(end == (lo == 0 && h > 6), "%s: ends at %u", nm, o);
    printf("%-28s tries %d, %u ms, silent sectors %d\n", nm, tries, (unsigned)(now - 1000), sil * 2);
}
int main(void) {
    whole("all good", 0, 0, 0, 0, 0, 10, 800);
    whole("bad three times", 100, 101, 3, 0, 0, 13, 1600);
    whole("one piece bad for good", 100, 101, 1 << 30, 0, 32, 15, 4800);
    whole("bad to the end", 100, 300, 1 << 30, 0, 204, 3 + 6 + 6 * 2, 5800);
    whole("no first piece", 0, 1, 1 << 30, 0, 0, 6, 4200);
    whole("stopped while it pauses", 100, 101, 1 << 30, 3000, 32, 14, 2900);
    who = 3;
    whole("another stream stops", 100, 101, 1 << 30, 3000, 32, 14, 2900);
    whole("the same, first piece", 0, 1, 1 << 30, 2000, 0, 4, 1500); CK(S.bad == 2, "first piece: bad %d", S.bad);
    printf(bad ? "rdpiece: FAIL (%d)\n" : "rdpiece: PASS\n", bad);
    return bad != 0;
}
