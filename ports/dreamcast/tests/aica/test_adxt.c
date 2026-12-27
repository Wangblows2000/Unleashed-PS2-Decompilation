/* ADXT/AIXP shim test (src/aica/cri_adxt_dc.c): drives the wrappers the way the game's ADXPlayer / AIXPlayer do,
 * against stand-ins for the original CRI functions (__real_*: field stores at the disassembled offsets, a start
 * counter) and an in-memory ADXF (build-time AST1 files + one original ADX for the fallback path).
 * Serial "ADXT-T:" lines: every GetStat / IsReadyPlayStart change with its time (SH-4 ms), every API call.
 * build-aica/run_adxt/audio.wav + serial.txt are checked by tests/aica/analyze_adxt.py. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "aica/aica_ast.h"
#include "platform/cri_adxf_dc.h"

typedef uint32_t U;
#define SIG U a0, U a1, U a2, U a3, U t0, U t1, U t2, U t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define W(fn, x0, x1, x2) fn((U)(x0), (U)(x1), (U)(x2), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
U __wrap_func_006AE8C8(SIG); U __wrap_func_006AE668(SIG); U __wrap_func_006AB8B8(SIG); U __wrap_func_006AB9A8(SIG);
U __wrap_func_006AD6E8(SIG); U __wrap_func_006AD750(SIG); U __wrap_func_006AC710(SIG); U __wrap_func_006AB278(SIG);
U __wrap_func_006B1360(SIG); U __wrap_func_006B13D0(SIG); U __wrap_func_006B16B8(SIG); U __wrap_func_006B17A0(SIG);
U __wrap_func_006B1E90(SIG); U __wrap_func_006B2CD0(SIG); U __wrap_func_006B2E70(SIG); U __wrap_func_006B0F48(SIG);
U __wrap_func_006A4168(SIG); U __wrap_func_006B09C0(SIG);
extern volatile int32_t *adxt_dc_mono_flag, *adxt_dc_adxt_init, *adxt_dc_aixp_init;
extern int adxt_dc_slot_of(U h);
extern void adxt_dc_stats_print(const char *tag);

/* ---- stand-ins for the original objects / functions (fields as disassembled, docs/AICA.md) ---- */
static uint8_t adxt_obj[2][0xC8] __attribute__((aligned(8)));
static uint8_t aixp_obj[0x27C] __attribute__((aligned(8)));
static volatile int32_t mono_flag;
static int real_starts, real_stops;
#define F8(h, o)  (*(volatile int8_t *)((h) + (o)))
#define F16(h, o) (*(volatile int16_t *)((h) + (o)))
#define F32(h, o) (*(volatile int32_t *)((h) + (o)))
static uint64_t ms(void) { return timer_ms_gettime64(); }
U __real_func_006AE8C8(SIG) { real_starts++; F8(a0, 1) = 1; printf("ADXT-T: t=%llu real ADXT_StartFname(%s)\n", ms(), (char *)a1); return 0; }
U __real_func_006AE668(SIG) { real_starts++; F8(a0, 1) = 1; printf("ADXT-T: t=%llu real ADXT_StartAfs(%lu,%lu)\n", ms(), a1, a2); return 0; }
U __real_func_006AB8B8(SIG) { real_stops++; F8(a0, 1) = 0; F8(a0, 0x71) = 0; return 0; }
U __real_func_006AB9A8(SIG) { return (U)(int32_t)F8(a0, 1); }
U __real_func_006AD6E8(SIG) { return (U)(int32_t)F8(a0, 0x71); }
U __real_func_006AD750(SIG) { F8(a0, 0x72) = (int8_t)a1; return 0; }
U __real_func_006AC710(SIG) { F16(a0, 0x40) = (int16_t)a1; return 0; }
U __real_func_006AB278(SIG) { printf("ADXT-T: t=%llu real ADXT_Destroy: native slot %d\n", ms(), adxt_dc_slot_of(a0)); memset((void *)a0, 0, 0xC8); return 0; }
U __real_func_006B1360(SIG) { real_starts++; F8(a0, 1) = 1; return 0; }
U __real_func_006B13D0(SIG) { real_starts++; F8(a0, 1) = 1; return 0; }
U __real_func_006B16B8(SIG) { real_stops++; F8(a0, 1) = 0; return 0; }
U __real_func_006B17A0(SIG) { return (U)(int32_t)F8(a0, 1); }
U __real_func_006B1E90(SIG) { F32(a0, 0x1AC) = (int32_t)a1; return 0; }
U __real_func_006B2CD0(SIG) { F32(a0, 0x1EC) = (int32_t)a1; return 0; }
U __real_func_006B2E70(SIG) { F32(a0, 0x1F0 + 4 * a1) = (int32_t)a2; return 0; }
U __real_func_006B0F48(SIG) { memset((void *)a0, 0, 0x27C); return 0; }
/* Init counts: ADXT initialised by the game and by AIXP_Init (0x6B0910 -> ADXT_Init), AIXP by the game */
static volatile int32_t adxt_init = 2, aixp_init = 1;
U __real_func_006A4168(SIG) {                    /* ADXT_Finish: the last one destroys every ADXT internally */
    if (adxt_init > 0 && --adxt_init == 0) {
        printf("ADXT-T: t=%llu real ADXT_Finish destroys all: native slots A %d B %d\n", ms(), adxt_dc_slot_of((U)adxt_obj[0]), adxt_dc_slot_of((U)adxt_obj[1]));
        memset(adxt_obj, 0, sizeof adxt_obj);
    }
    return 0;
}
U __real_func_006B09C0(SIG) {                    /* AIXP_Finish: destroys every AIXP internally, then ADXT_Finish (0x6B0A60) */
    if (aixp_init > 0 && --aixp_init == 0) {
        printf("ADXT-T: t=%llu real AIXP_Finish destroys all: native slot X %d\n", ms(), adxt_dc_slot_of((U)aixp_obj));
        memset(aixp_obj, 0, sizeof aixp_obj);
        __wrap_func_006A4168(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);   /* the jal is redirected by --wrap */
    }
    return 0;
}

/* ---- in-memory ADXF: the disc as the build leaves it (AST1 at the original paths) + one original ADX ---- */
extern const uint8_t ast_menu[], ast_menu_end[], ast_voice[], ast_voice_end[], ast_aix[], ast_aix_end[], adx_raw[], adx_raw_end[];
static const struct { const char *name; const uint8_t *b, *e; } disc[] = {
    { "ADX\\SYS\\MENU.ADX", ast_menu, ast_menu_end }, { "ADX\\VOICE.ADX", ast_voice, ast_voice_end },
    { "ADX\\STG_S\\PTR.AIX", ast_aix, ast_aix_end }, { "ADX\\RAW.ADX", adx_raw, adx_raw_end },
};
struct ADXF_OBJ { int used, file; int32_t pos; };
static struct ADXF_OBJ fobj[8];
static int reads, read_sct;
static uint64_t sleep_us;                         /* simulated disc wait (excluded from SH-4 time) */
static ADXF fopen_idx(int i) {
    for (int k = 0; k < 8; k++) if (!fobj[k].used) { fobj[k].used = 1; fobj[k].file = i; fobj[k].pos = 0; return &fobj[k]; }
    return NULL;
}
static int path_eq(const char *a, const char *b) {   /* '\\' == '/', case-insensitive: as cri_adxf_dc.c open_path */
    for (;; a++, b++) {
        int x = *a == '\\' ? '/' : *a, y = *b == '\\' ? '/' : *b;
        if (x >= 'a' && x <= 'z') x -= 32;
        if (y >= 'a' && y <= 'z') y -= 32;
        if (x != y) return 0;
        if (!x) return 1;
    }
}
ADXF ADXF_Open(const char *fname, void *atr) {
    for (int i = 0; i < (int)(sizeof disc / sizeof disc[0]); i++) if (path_eq(fname, disc[i].name)) return fopen_idx(i);
    return NULL;
}
ADXF ADXF_OpenAfs(int32_t ptid, int32_t flid) { return ptid == 0 && flid >= 0 && flid < 4 ? fopen_idx(flid) : NULL; }
void ADXF_Close(ADXF f) { if (f) f->used = 0; }
ADXF ADXF_DcOpenAfsSoft(int32_t ptid, int32_t flid) { return ADXF_OpenAfs(ptid, flid); }
int32_t ADXF_DcReadTry(ADXF f, int32_t n, void *buf, int k) { (void)k; return ADXF_DcReadSync(f, n, buf); }
static int32_t nsct(ADXF f) { return (int32_t)((disc[f->file].e - disc[f->file].b + 2047) / 2048); }
int32_t ADXF_Seek(ADXF f, int32_t pos, int32_t type) { if (pos > nsct(f)) pos = nsct(f); f->pos = pos; return pos; }
int32_t ADXF_DcReadSync(ADXF f, int32_t n, void *buf) {     /* + 4 ms per read: GD-ROM-like latency, worker blocks */
    int32_t avail = nsct(f) - f->pos;
    if (n > avail) n = avail;
    if (n <= 0) return 0;
    uint32_t off = (uint32_t)f->pos * 2048, len = (uint32_t)n * 2048, sz = (uint32_t)(disc[f->file].e - disc[f->file].b);
    memset(buf, 0, len);
    memcpy(buf, disc[f->file].b + off, off + len > sz ? sz - off : len);
    f->pos += n; reads++; read_sct += n;
    uint64_t a = timer_us_gettime64();
    thd_sleep(4);
    sleep_us += timer_us_gettime64() - a;
    return n;
}

/* ---- game-side driver ---- */
#define HA ((U)adxt_obj[0])
#define HB ((U)adxt_obj[1])
#define HX ((U)aixp_obj)
static int last_stat[3] = { -9, -9, -9 }, last_ready[3] = { -9, -9, -9 };
static void poll(void) {                       /* what the players do every frame */
    U hs[3] = { HA, HB, HX };
    for (int i = 0; i < 3; i++) {
        int st = (int)(i == 2 ? W(__wrap_func_006B17A0, hs[i], 0, 0) : W(__wrap_func_006AB9A8, hs[i], 0, 0));
        int rd = i == 2 ? -1 : (int)W(__wrap_func_006AD6E8, hs[i], 0, 0);
        if (st != last_stat[i] || rd != last_ready[i]) {
            printf("ADXT-T: t=%llu %c stat %d ready %d\n", ms(), "ABX"[i], st, rd);
            last_stat[i] = st; last_ready[i] = rd;
        }
    }
}
static void frames(int n) { while (n-- > 0) { poll(); thd_sleep(16); } }
static int wait_stat(int i, int want, int max_frames) {
    for (int f = 0; f < max_frames; f++) { poll(); if (last_stat[i] == want) return f; thd_sleep(16); }
    printf("ADXT-T: t=%llu TIMEOUT waiting for %c stat %d\n", ms(), "ABX"[i], want);
    return -1;
}
#define EV(...) do { printf("ADXT-T: t=%llu ", ms()); printf(__VA_ARGS__); printf("\n"); } while (0)

int main(int argc, char **argv) {
    adxt_dc_mono_flag = &mono_flag; adxt_dc_adxt_init = &adxt_init; adxt_dc_aixp_init = &aixp_init;
    F8(HX, 3) = 2;                                    /* AIXP created with 2 tracks */
    F32(HX, 0x1BC) = 1; F32(HX, 0x1C8) = 0; F32(HX, 0x1CC) = 1;   /* AIXP_Create defaults (0x6B0EC8..) */
    thd_sleep(300);
    uint64_t t0 = timer_us_gettime64();
    frames(2);
    /* A: ADXPlayer pattern - SetOutVol, Pause(1), StartFname, poll IsReadyPlayStart, Pause(0); loop; pause; volume; Stop */
    EV("A SetOutVol 0"); W(__wrap_func_006AC710, HA, 0, 0);
    EV("A Pause 1"); W(__wrap_func_006AD750, HA, 1, 0);
    EV("A StartFname MENU"); W(__wrap_func_006AE8C8, HA, "ADX\\SYS/MENU.ADX", 0);   /* as built by 0x2C2E70: "%s%s" of "ADX\\" + table name */
    poll();
    for (int f = 0; f < 300 && last_ready[0] != 1; f++) { thd_sleep(16); poll(); }
    frames(30);                                       /* ready + paused: no output yet */
    EV("A Pause 0 (play)"); W(__wrap_func_006AD750, HA, 0, 0);
    frames(7 * 60);                                   /* crosses the loop seam at stream 6.0 s */
    EV("A Pause 1"); W(__wrap_func_006AD750, HA, 1, 0);
    frames(60);
    EV("A Pause 0"); W(__wrap_func_006AD750, HA, 0, 0);
    frames(60);
    EV("A SetOutVol -200"); W(__wrap_func_006AC710, HA, -200, 0);
    frames(60);
    EV("A SetOutVol 0"); W(__wrap_func_006AC710, HA, 0, 0);
    frames(30);
    EV("A Mono 1"); mono_flag = 1;                    /* ADXT_SetOutputMono(1) stores the global (0x6AE3CC) */
    frames(30);
    EV("A Mono 0"); mono_flag = 0;
    frames(10);
    EV("A Stop"); W(__wrap_func_006AB8B8, HA, 0, 0); W(__wrap_func_006AD750, HA, 0, 0);
    poll();
    frames(30);
    /* B: non-looping stream, started unpaused: DECINFO -> PREP -> PLAYING -> DECEND -> PLAYEND */
    EV("B StartFname VOICE"); W(__wrap_func_006AE8C8, HA, "ADX\\VOICE.ADX", 0);
    wait_stat(0, 5, 6 * 60);
    frames(20);
    EV("B Stop"); W(__wrap_func_006AB8B8, HA, 0, 0);
    frames(20);
    /* C: AIXPlayer pattern - SetOutVol, SetTrVol, SetLpRange(1,1), SetLpSw(1), SetStartPh(2), StartFname */
    EV("C SetOutVol -60, SetTrVol 0:0 1:-960, LpRange 1,1, LpSw 1, StartPh 2");
    W(__wrap_func_006B2CD0, HX, -60, 0); W(__wrap_func_006B2E70, HX, 0, 0); W(__wrap_func_006B2E70, HX, 1, -960);   /* -6 dB: 3 hot channels would clip */
    F32(HX, 0x1C8) = 1; F32(HX, 0x1CC) = 2; F8(HX, 0x1B4) = 1; F32(HX, 0x1BC) = 2;   /* 0x6B1D48, 0x6B1B80, 0x6B3588 */
    EV("C StartFname PTR"); W(__wrap_func_006B1360, HX, "ADX\\STG_S\\PTR.AIX", 0);
    frames(3 * 60);
    EV("C SetTrVol 1:0"); W(__wrap_func_006B2E70, HX, 1, 0);
    frames(4 * 60 + 30);                              /* loop seam at stream 6.0 s */
    EV("C SetLpSw 0"); F8(HX, 0x1B4) = 0;
    wait_stat(2, 3, 8 * 60);
    frames(20);
    EV("C Stop"); W(__wrap_func_006B16B8, HX, 0, 0);
    frames(10);
    /* D: an original (not converted) file: AICA MISS, the original start is issued from the game thread */
    EV("D StartFname RAW (original ADX)"); int rs = real_starts;
    W(__wrap_func_006AE8C8, HA, "ADX\\RAW.ADX", 0);
    frames(20);
    EV("D real starts %d slot %d", real_starts - rs, adxt_dc_slot_of(HA));
    EV("D Stop"); W(__wrap_func_006AB8B8, HA, 0, 0);
    frames(5);
    /* E: AFS start on the second handle, Destroy while playing */
    EV("E StartAfs 0/0 (MENU)"); W(__wrap_func_006AE668, HB, 0, 0);
    wait_stat(1, 3, 300);
    frames(60);
    EV("E Destroy"); W(__wrap_func_006AB278, HB, 0, 0);
    EV("E after Destroy slot %d", adxt_dc_slot_of(HB));
    frames(30);
    /* F: Stop right after Start (worker still opening): nothing may play */
    EV("F StartFname MENU + Stop"); W(__wrap_func_006AE8C8, HA, "ADX\\SYS\\MENU.ADX", 0); W(__wrap_func_006AB8B8, HA, 0, 0);
    poll();
    frames(60);
    EV("F slot %d", adxt_dc_slot_of(HA));
    /* G: ADXT_Finish / AIXP_Finish while streams play (the last Finish destroys objects without the wrapped Destroy) */
    F8(HX, 3) = 2; F32(HX, 0x1BC) = 1; F32(HX, 0x1C8) = 0; F32(HX, 0x1CC) = 1;   /* E destroyed nothing of X; re-create defaults */
    W(__wrap_func_006B2CD0, HX, -60, 0); W(__wrap_func_006B2E70, HX, 0, 0); W(__wrap_func_006B2E70, HX, 1, 0);
    EV("G StartFname MENU + PTR"); W(__wrap_func_006AE8C8, HA, "ADX\\SYS\\MENU.ADX", 0); W(__wrap_func_006B1360, HX, "ADX\\STG_S\\PTR.AIX", 0);
    wait_stat(0, 3, 300); wait_stat(2, 2, 300);
    frames(60);
    EV("G AIXP_Finish"); W(__wrap_func_006B09C0, 0, 0, 0);
    EV("G after AIXP_Finish slot X %d A %d", adxt_dc_slot_of(HX), adxt_dc_slot_of(HA));
    frames(30);
    EV("G ADXT_Finish"); W(__wrap_func_006A4168, 0, 0, 0);
    EV("G after ADXT_Finish slot A %d", adxt_dc_slot_of(HA));
    frames(30);
    /* H: a name that is not on the disc (ADXPlayer pattern): AICA MISS "not on disc", the original start runs */
    EV("H StartFname TITLE (not on this disc)"); rs = real_starts;
    W(__wrap_func_006AD750, HA, 1, 0); W(__wrap_func_006AE8C8, HA, "ADX\\SYS/TITLE.ADX", 0);
    frames(5);
    EV("H real starts %d slot %d", real_starts - rs, adxt_dc_slot_of(HA));
    W(__wrap_func_006AB8B8, HA, 0, 0); W(__wrap_func_006AD750, HA, 0, 0);
    EV("G end");
    uint64_t wall = timer_us_gettime64() - t0;
    extern struct { uint32_t starts, native, misses, errors, ends, fallbacks; uint64_t work_us; uint32_t nofile; } adxt_dc_stats;
    adxt_dc_stats_print("end");
    uint64_t busy = adxt_dc_stats.work_us - sleep_us;
    printf("ADXT-T: wall_us=%llu worker_us=%llu (disc wait %llu excluded) sh4_pct_x100=%llu reads=%d sct=%d refills=%lu dma=%lu loops=%lu pitch_sw=%lu real_starts=%d\n",
           (unsigned long long)wall, (unsigned long long)busy, (unsigned long long)sleep_us, (unsigned long long)(busy * 10000 / wall),
           reads, read_sct, (unsigned long)aica_ast_stats.refills, (unsigned long)aica_ast_stats.dma, (unsigned long)aica_ast_stats.loops,
           (unsigned long)aica_ast_stats.pitch_sw, real_starts);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
