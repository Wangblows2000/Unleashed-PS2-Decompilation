/* ADXT/AIXP shim: the game's ADX/AIX streams (converted at build time to AST1 by src/aica/tools/aica_convert.py,
 * same disc path) play on the AICA through aica_ast.c instead of the translated CRI decoder (ADX decode on the
 * SH-4 + PS2RNA PCM upload). The SH-4 only moves AICA ADPCM blocks into sound RAM.
 *
 * Linked with -Wl,--wrap=func_<addr> for the 18 entry points below (src/aica/integration.patch). Wraps, not
 * sdk_map aliases: ADXT_Create/Stop/... are shared with CRI-internal users (AIXP tracks 0x6B3030, Sofdec
 * 0x6E0ED0) that must keep the original code, so every wrapper falls through to __real_ for handles it does not
 * play itself. The original object stays the owner of all settings: setters always run the original code and the
 * worker reads the fields it needs from the object (offsets confirmed by disassembly, docs/AICA.md).
 *
 * Contract kept (disassembly of SLUS_218.46, docs/AICA.md "ADXT/AIXP shim"):
 *  ADXT  status 0 STOP, 1 DECINFO, 2 PREP, 3 PLAYING, 4 DECEND, 5 PLAYEND, 6 ERROR. Start* -> 1 at once
 *        (0x6AE8A4/0x6AE78C). The server enters PLAYING when enough data is buffered and sets the ready flag
 *        (+0x71, IsReadyPlayStart) whether or not the handle is paused; pause (+0x72) only gates the output
 *        (0x6AF904..0x6AF948). Pause is kept across Stop/Start (Stop 0x6AB8E8 does not touch +0x72).
 *  AIXP  status 0 STOP, 1 PREP, 2 PLAYING, 3 PLAYEND, 4 ERROR. Start* -> 1 (0x6B1338/0x6B14C8); PREP -> PLAYING
 *        once buffered, paused or not (0x6B2A50..0x6B2A70); PLAYEND when all tracks ended (0x6B2B48).
 *        Track volume = master (+0x1EC) + track volume (+0x1F0 + 4*tr) -> ADXT_SetOutVol of the track (0x6B2D20).
 *        Loop: switch +0x1B4, phrase range [+0x1C8, +0x1CC); AST loop = phrase 1 of the 2-phrase AIX files.
 *  Not native (falls through to the original code, exactly as before): NULL arguments (original error path),
 *  files that do not open, files that are not AST1 (logged "AICA MISS stream", the original decoder plays them:
 *  the start is reissued from the game thread at its next call on the handle), no free native slot.
 * The game calls no time query (complete game -> ADXT/AIXP call list in docs/AICA.md), so none is wrapped.
 *
 * Threads: wrappers run in game (PS2) threads; one KOS worker thread does all disc reads and AICA work. ADXF
 * handles are opened by the wrappers (ADXF handle allocation is serialised by the EE token) and read / closed by
 * the worker. Shared state is under g_mx; no disc I/O and no __real_ call is made while holding it. */
#include <kos.h>
#include "../platform/dc_hwwatch.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <limits.h>
#include "aica_ast.h"
#include "../platform/cri_adxf_dc.h"
#include "../platform/dc_stackguard.h"   /* dc_thd_create: guarded worker stack */

typedef uint32_t U;
#define SIG U a0, U a1, U a2, U a3, U t0, U t1, U t2, U t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define ARGS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define CALL(fn, x0, x1, x2) fn((U)(x0), (U)(x1), (U)(x2), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
/* originals: resolved to func_<addr> by -Wl,--wrap; weak so the object links (unused) without the wraps */

U __real_func_006AE8C8(SIG) __attribute__((weak));   /* ADXT_StartFname(adxt, fname) */
U __real_func_006AE668(SIG) __attribute__((weak));   /* ADXT_StartAfs(adxt, patid, fid) */
U __real_func_006AB8B8(SIG) __attribute__((weak));   /* ADXT_Stop(adxt) */
U __real_func_006AB9A8(SIG) __attribute__((weak));   /* ADXT_GetStat(adxt) */
U __real_func_006AD6E8(SIG) __attribute__((weak));   /* ADXT_IsReadyPlayStart(adxt) */
U __real_func_006AD750(SIG) __attribute__((weak));   /* ADXT_Pause(adxt, sw) */
U __real_func_006AC710(SIG) __attribute__((weak));   /* ADXT_SetOutVol(adxt, vol) */
U __real_func_006AB278(SIG) __attribute__((weak));   /* ADXT_Destroy(adxt) */
U __real_func_006B1360(SIG) __attribute__((weak));   /* AIXP_StartFname(aixp, fname, atr) */
U __real_func_006B13D0(SIG) __attribute__((weak));   /* AIXP_StartAfs(aixp, patid, fid) */
U __real_func_006B16B8(SIG) __attribute__((weak));   /* AIXP_Stop(aixp) */
U __real_func_006B17A0(SIG) __attribute__((weak));   /* AIXP_GetStat(aixp) */
U __real_func_006B1E90(SIG) __attribute__((weak));   /* AIXP_Pause(aixp, sw) */
U __real_func_006B2CD0(SIG) __attribute__((weak));   /* AIXP_SetOutVol(aixp, vol) */
U __real_func_006B2E70(SIG) __attribute__((weak));   /* AIXP_SetTrVol(aixp, trno, vol) */
U __real_func_006B0F48(SIG) __attribute__((weak));   /* AIXP_Destroy(aixp) */
U __real_func_006A4168(SIG) __attribute__((weak));   /* ADXT_Finish() */
U __real_func_006B09C0(SIG) __attribute__((weak));   /* AIXP_Finish() */

/* original object fields (PS2 addresses are directly addressable: dc_psmem maps the data window in place) */
#define B8(h, o)  (*(volatile int8_t *)(uintptr_t)((h) + (o)))
#define S16(h, o) (*(volatile int16_t *)(uintptr_t)((h) + (o)))
#define S32(h, o) (*(volatile int32_t *)(uintptr_t)((h) + (o)))
#define ADXT_VOL     0x40      /* int16, 0.1 dB: SetOutVol 0x6AC710 / GetOutVol 0x6AC7C0 */
#define ADXT_ERR     0x60      /* int16: GetErrCode 0x6AD360 (start error stores -1, 0x6AE754) */
#define ADXT_PAUSE   0x72      /* int8: Pause 0x6AD790 */
#define AIXP_NTR     0x03      /* int8 track count */
#define AIXP_PAUSE   0x1AC     /* int32: Pause 0x6B1EE0 */
#define AIXP_LPSW    0x1B4     /* int8: SetLpSw 0x6B1B80 */
#define AIXP_LPBEG   0x1C8     /* int32: SetLpRange 0x6B1D48 (start phrase) */
#define AIXP_LPEND   0x1CC     /* int32: start + count */
#define AIXP_VOL     0x1EC     /* int32: SetOutVol 0x6B2D20 */
#define AIXP_TRVOL   0x1F0     /* int32[trno]: SetTrVol 0x6B2ED0 (trno < 0x21) */
volatile int32_t *adxt_dc_mono_flag = (volatile int32_t *)0x00784030;   /* ADXT_SetOutputMono 0x6AE3B8 (global) */
int adxt_dc_native = 1;                                                  /* 0: everything takes the original path */
/* Init counts: the Finish that takes a count to 0 destroys every object through the internal destroy, bypassing the
 * wrapped Destroy (ADXT_Finish 0x6A41B0 -> 0x6AB480 -> 0x6AB4A8 -> 0x6AB2A8 per used ADXT; AIXP_Finish 0x6B09E8 ->
 * 0x6B0F78 per used AIXP, then ADXT_Finish 0x6B0A60) */
volatile int32_t *adxt_dc_adxt_init = (volatile int32_t *)0x00784020;
volatile int32_t *adxt_dc_aixp_init = (volatile int32_t *)0x0078E67C;

enum { ADXT_STOP, ADXT_DECINFO, ADXT_PREP, ADXT_PLAYING, ADXT_DECEND, ADXT_PLAYEND, ADXT_ERROR };
enum { AIXP_STOP, AIXP_PREP, AIXP_PLAYING, AIXP_PLAYEND, AIXP_ERROR };
enum { K_ADXT = 1, K_AIXP };
enum { PH_NONE, PH_OPEN, PH_READY, PH_PLAY };
#define NSLOT     6
#ifdef DC_EXPDISC
#define RCACHE    (64 * 1024)          /* experimental_disc: 32 sectors per stream read (half the drive commands) */
#else
#define RCACHE    (32 * 1024)          /* disc read granularity (bytes): 16 sectors, 2.7 .. 4 blocks of 2-3 ch */
#endif
#define RCACHE_BGM (64 * 1024)         /* one long stream at a time (AIXP stage music, or an ADXT of >= 512 KiB: the night stages'
                                        * music): half the drive commands. RCACHE when the heap has no 64 KiB block */
#define AST_PREP  3                    /* blocks in sound RAM before PLAYING (0.77 s at 32 kHz); a start kept paused
                                          * (ADXPlayer: Pause(1), Start, wait ready, Pause(0)) tops up to the whole ring */
#define POLL_MS   20

typedef struct {
    /* game threads, under g_mx */
    volatile U h; int kind;
    volatile int stat, ready;          /* reported to the game */
    uint32_t gen;                      /* bumped by Start / Stop / Destroy */
    int want, miss;                    /* gen asks for playback; worker: not AST1 -> original start */
    ADXF fnew;                         /* opened by the game thread for gen, taken by the worker */
    int afs; U a1, a2; char name[256]; /* request (fallback, log) */
    /* worker (p/f/ph also read under g_mx by the game threads) */
    uint32_t wgen; int ph;
    ADXF f; aica_ast_t *p;
    uint8_t *cache; uint32_t c_off, c_len, c_max;
    int bad;                           /* the last piece could not be read; 2: the first one, broken off for another stream */
    int vol, trvol[AST_MAXCH], pause, mono, loop;   /* last applied */
    uint64_t go_ms;                    /* key-on time, logged outside g_mx */
} slot_t;
static slot_t g_slot[NSLOT];
static mutex_t g_mx = MUTEX_INITIALIZER;
static condvar_t g_cv = COND_INITIALIZER;
static semaphore_t g_wake = SEM_INITIALIZER(0);
static kthread_t *g_thr;
typedef struct { uint32_t starts, native, misses, errors, ends, fallbacks; uint64_t work_us; uint32_t nofile; } adxt_dc_stats_t;
adxt_dc_stats_t adxt_dc_stats;

static const char *kname(int k) { return k == K_AIXP ? "AIXP" : "ADXT"; }
static slot_t *find(U h) { for (int i = 0; i < NSLOT; i++) if (g_slot[i].h == h) return &g_slot[i]; return NULL; }
/* lock-free pre-check: CRI-internal callers of the wrapped functions (AIXP tracks, Sofdec: GetStat every server
 * tick) never own a slot and go straight to the original without taking g_mx. Slots are bound to a handle only by
 * the game thread that starts it, so a handle with no slot cannot gain one concurrently. */
static int peek(U h) { if (!h) return 0; for (int i = 0; i < NSLOT; i++) if (g_slot[i].h == h) return 1; return 0; }

/* ---------------- worker ---------------- */
/* One piece from the disc. A bad one is tried up to six times within some seconds, twice if the piece before was given up. The pauses are made
 * here, not on the drive's thread: code pages and everybody else read meanwhile. A Start, Stop or Destroy ends them, of any stream: this thread
 * serves them all, and a Destroy waits for it (the piece then counts as given up; a stream's first one is read later, open_stream). */
static int slot_changed(void) { for (int i = 0; i < NSLOT; i++) if (*(volatile uint32_t *)&g_slot[i].gen != g_slot[i].wgen) return 1; return 0; }
static int32_t rd_piece(slot_t *s, int32_t sct) {
    static const uint16_t pause[5] = { 0, 100, 300, 1000, 2000 };   /* ms */
    const uint64_t t0 = timer_ms_gettime64();
    for (int k = 0;; k++) {
        if (ADXF_Seek(s->f, sct, ADXF_SEEK_SET) != sct) return 0;
        const int32_t r = ADXF_DcReadTry(s->f, (int32_t)(s->c_max / ADXF_SCT_SIZE), s->cache, k);
        if (r >= 0) { s->bad = 0; return r; }
        const uint64_t t = timer_ms_gettime64();
        if (k == 5 || (k && (s->bad || t - t0 > 8000))) break;
        do {
            if (slot_changed()) { s->bad = sct ? 1 : 2; return -1; }
            if (pause[k]) thd_sleep(20);
        } while (timer_ms_gettime64() - t < pause[k]);
    }
    s->bad = 1;
    return -1;
}
static int rd_adxf(void *ctx, uint32_t off, void *dst, uint32_t n) {   /* AST reads through a sector cache of c_max bytes */
    slot_t *s = ctx;
    uint8_t *d = dst;
    uint32_t done = 0;
    while (done < n) {
        uint32_t o = off + done;
        if (s->c_len && o >= s->c_off && o < s->c_off + s->c_len) {
            uint32_t k = s->c_off + s->c_len - o;
            if (k > n - done) k = n - done;
            memcpy(d + done, s->cache + (o - s->c_off), k);
            done += k;
            continue;
        }
        int32_t sct = (int32_t)(o / ADXF_SCT_SIZE);
        int32_t r = rd_piece(s, sct);
        if (r < 0 && sct > 0) {                        /* silence (+0/-0 codes) in its place, the stream goes on; without its first piece none starts */
            const int32_t left = ADXF_GetFsizeSct(s->f) - sct, max = (int32_t)(s->c_max / ADXF_SCT_SIZE);
            r = left < max ? left : max;
            memset(s->cache, 0x80, s->c_max);
            if (*(volatile uint32_t *)&s->gen == s->wgen) printf("AICA-ADXT: %s: sectors %ld+%ld not readable, silence\n", s->name, (long)sct, (long)r);
        }
        if (r <= 0) break;
        s->c_off = (uint32_t)sct * ADXF_SCT_SIZE; s->c_len = (uint32_t)r * ADXF_SCT_SIZE;
    }
    return (int)done;
}
typedef struct { aica_ast_t *p; ADXF f; uint8_t *cache; } res_t;
static res_t detach(slot_t *s) {                       /* g_mx held: take the slot's resources for closing */
    res_t r = { s->p, s->f, s->cache };
    s->p = NULL; s->f = NULL; s->cache = NULL; s->c_len = 0; s->ph = PH_NONE;
    return r;
}
static void release(res_t r) {                         /* g_mx not held */
    if (r.p) aica_ast_close(r.p);
    if (r.f) ADXF_Close(r.f);
    free(r.cache);
}
static void set_stat(slot_t *s, int adxt, int aixp) { s->stat = s->kind == K_AIXP ? aixp : adxt; }
static void apply(slot_t *s) {                         /* g_mx held, ph READY/PLAY: follow the original object */
    U h = s->h;
    aica_ast_t *p = s->p;
    int pause, vol, mono = adxt_dc_mono_flag && *adxt_dc_mono_flag != 0;
    if (s->kind == K_ADXT) { pause = B8(h, ADXT_PAUSE) != 0; vol = S16(h, ADXT_VOL); }
    else {
        pause = S32(h, AIXP_PAUSE) != 0; vol = S32(h, AIXP_VOL);
        int ntr = B8(h, AIXP_NTR);
        for (int t = 0; t < ntr && t < AST_MAXCH; t++) {
            int v = S32(h, AIXP_TRVOL + 4 * t);
            if (v != s->trvol[t]) { aica_ast_set_layer_db(p, t, v); s->trvol[t] = v; }
        }
        int lpsw = B8(h, AIXP_LPSW) != 0;
        if (lpsw != s->loop) {
            if (lpsw && (S32(h, AIXP_LPBEG) != 1 || S32(h, AIXP_LPEND) != 2))
                printf("AICA MISS aixp-loop %s: phrase range [%ld,%ld) (AST loops phrase 1)\n", s->name,
                       (long)S32(h, AIXP_LPBEG), (long)S32(h, AIXP_LPEND));
            aica_ast_set_loop(p, lpsw); s->loop = lpsw;
        }
    }
    if (vol != s->vol) { aica_ast_set_db(p, vol); s->vol = vol; }
    if (mono != s->mono) { aica_ast_set_mono(p, mono); s->mono = mono; }
    if (s->ph == PH_READY) {
        if (!pause) { aica_ast_go(p); s->ph = PH_PLAY; s->pause = 0; s->go_ms = timer_ms_gettime64(); }   /* first output: sample-exact start */
    } else if (pause != s->pause) { aica_ast_pause(p, pause); s->pause = pause; }
}
static void open_stream(slot_t *s, uint32_t g) {       /* g_mx not held; s->f is owned by the worker */
    char magic[4] = { 0 };
    aica_ast_t *p = NULL;
    int miss = 0;
    int big = s->kind == K_AIXP || ADXF_GetFsizeSct(s->f) >= 256;
    for (int i = 0; i < NSLOT; i++) if (g_slot[i].cache && g_slot[i].c_max == RCACHE_BGM) big = 0;   /* (this thread owns the caches) */
    s->c_max = big ? RCACHE_BGM : RCACHE; s->c_len = 0; s->bad = 0;
    s->cache = memalign(32, s->c_max);
    if (!s->cache && s->c_max > RCACHE) s->cache = memalign(32, s->c_max = RCACHE);
    if (!s->cache) miss = 1;
    else if (rd_adxf(s, 0, magic, 4) != 4 && s->bad == 2) { free(s->cache); s->cache = NULL; return; }   /* still PH_OPEN: again at the next service */
    else if (!s->c_len) miss = !s->bad;   /* not readable: ERROR below, nothing for the original decoder either */
    else if (memcmp(magic, "AST1", 4)) miss = 1;
    else if ((p = aica_ast_open(rd_adxf, s))) {
        mutex_lock(&g_mx);
        s->p = p;
        if (s->gen == g) set_stat(s, ADXT_PREP, AIXP_PREP);
        mutex_unlock(&g_mx);
        aica_ast_prepare(p, AST_PREP);
    }
    mutex_lock(&g_mx);
    res_t r = { 0 };
    if (s->gen != g) { mutex_unlock(&g_mx); return; } /* stopped meanwhile: the next service tears down */
    if (miss) {                                         /* original file: the game thread reissues the start */
        r = detach(s); s->miss = 1; adxt_dc_stats.misses++;
        printf("AICA MISS stream %s %s: not an AST1 file, original %s decode\n", kname(s->kind), s->name, kname(s->kind));
    } else if (!p) {
        r = detach(s); set_stat(s, ADXT_ERROR, AIXP_ERROR); adxt_dc_stats.errors++;
        if (s->kind == K_ADXT) S16(s->h, ADXT_ERR) = -1;
        printf("AICA MISS stream %s %s: %s\n", kname(s->kind), s->name, s->bad ? "not readable" : "no AICA channel / sound RAM");
    } else {
        s->ph = PH_READY; s->ready = 1; adxt_dc_stats.native++;
        set_stat(s, ADXT_PLAYING, AIXP_PLAYING);        /* buffered: PLAYING + ready, output gated by pause */
        s->vol = INT_MIN; s->mono = -1; s->pause = -1; s->loop = -1;   /* first apply sets everything */
        for (int t = 0; t < AST_MAXCH; t++) s->trvol[t] = INT_MIN;
        apply(s);                                       /* ADXT keeps the file's loop flag (the game never sets one) */
    }
    uint64_t go = s->go_ms; s->go_ms = 0;
    mutex_unlock(&g_mx);
    release(r);
    if (go) printf("AICA-ADXT: %s %s go t=%llu ms\n", kname(s->kind), s->name, (unsigned long long)go);
}
static void service(slot_t *s) {
    res_t r = { 0 };
    if (!*(volatile U *)&s->h) return;                 /* no lock for an empty slot: start_native fills one, then wakes this thread */
    mutex_lock(&g_mx);
    if (!s->h) { mutex_unlock(&g_mx); return; }
    if (s->wgen != s->gen) {                           /* Start / Stop / Destroy since the last service */
        r = detach(s);
        s->wgen = s->gen;
        if (s->want && s->fnew) { s->f = s->fnew; s->fnew = NULL; s->ph = PH_OPEN; }
        else if (!s->want && !s->miss) { s->h = 0; cond_broadcast(&g_cv); }   /* stopped: slot free (Destroy waits) */
    }
    uint32_t g = s->wgen;
    int ph = s->ph;
    if (ph == PH_READY || ph == PH_PLAY) apply(s);
    ph = s->ph;
    uint64_t go = s->go_ms; s->go_ms = 0;
    mutex_unlock(&g_mx);
    release(r);
    if (go) printf("AICA-ADXT: %s %s go t=%llu ms\n", kname(s->kind), s->name, (unsigned long long)go);
    if (ph == PH_OPEN) open_stream(s, g);
    else if (ph == PH_READY) aica_ast_prepare(s->p, AST_RING_BLOCKS);   /* kept paused: fill the whole ring before key-on */
    else if (ph == PH_PLAY) {
        int alive = aica_ast_poll(s->p), ended = 0;
        mutex_lock(&g_mx);
        if (s->gen == g) {
            if (!alive) { r = detach(s); set_stat(s, ADXT_PLAYEND, AIXP_PLAYEND); adxt_dc_stats.ends++; ended = 1; }
            else if (s->kind == K_ADXT && s->stat == ADXT_PLAYING && aica_ast_src_done(s->p)) s->stat = ADXT_DECEND;
        }
        mutex_unlock(&g_mx);
        release(r);
        if (ended) printf("AICA-ADXT: %s %s end t=%llu ms\n", kname(s->kind), s->name, (unsigned long long)timer_ms_gettime64());
    }
}
static void *worker(void *arg) {
    (void)arg;
    for (;;) {
        sem_wait_timed(&g_wake, POLL_MS);
        uint64_t t0 = timer_us_gettime64();
        for (int i = 0; i < NSLOT; i++) service(&g_slot[i]);
        adxt_dc_stats.work_us += timer_us_gettime64() - t0;
    }
    return NULL;
}

/* ---------------- game-thread side ---------------- */
static void wake(void) { if (g_thr) sem_signal(&g_wake); }
static int start_native(U h, int kind, ADXF f, int afs, U a1, U a2, const char *name) {   /* 0: no slot */
    if (!g_thr) {
        /* g57 stk: hw 808 B: 8 KiB, canary-guarded (docs/MEMORY_FIT.md 21, i23) */
        static const kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = PRIO_DEFAULT - 1, .label = "aica-adxt" };
        if (!(g_thr = dc_thd_create(&at, worker, NULL))) { printf("AICA MISS stream: no worker thread\n"); return 0; }
        DC_HW_NAME(&g_wake, "adxt wk"); DC_HW_NAME(&g_cv, "adxt cv"); DC_HW_NAME(&g_mx, "adxt mtx");
    }
    mutex_lock(&g_mx);
    slot_t *s = find(h);
    if (!s) for (int i = 0; i < NSLOT && !s; i++) if (!g_slot[i].h) s = &g_slot[i];
    if (!s) { mutex_unlock(&g_mx); printf("AICA MISS stream %s %s: no native slot\n", kname(kind), name); return 0; }
    if (s->p) aica_ast_set_db(s->p, -960);             /* previous stream: silent now, torn down by the worker */
    if (s->fnew) ADXF_Close(s->fnew);                  /* previous request the worker never took */
    s->h = h; s->kind = kind; s->gen++; s->want = 1; s->miss = 0; s->fnew = f;
    s->afs = afs; s->a1 = a1; s->a2 = a2;
    strncpy(s->name, name, sizeof s->name - 1); s->name[sizeof s->name - 1] = 0;
    s->stat = 1; s->ready = 0;                         /* ADXT DECINFO / AIXP PREP, as the original start */
    adxt_dc_stats.starts++;
    mutex_unlock(&g_mx);
    wake();
    /* one line per request (BGM / jingle / voice changes: rare): a start that never reaches "go" (kept paused,
     * stopped while opening) is still visible in the serial log */
    printf("AICA-ADXT: %s %s request t=%llu ms%s\n", kname(kind), name, (unsigned long long)timer_ms_gettime64(),
           (kind == K_ADXT ? B8(h, ADXT_PAUSE) : S32(h, AIXP_PAUSE)) ? " paused" : "");
    return 1;
}
static void native_stop(U h, int destroy) {
    if (!peek(h)) return;
    mutex_lock(&g_mx);
    slot_t *s = find(h);
    if (s) {
        s->gen++; s->want = 0; s->miss = 0; s->stat = 0; s->ready = 0;
        if (s->p) aica_ast_set_db(s->p, -960);         /* silent at once; channels freed by the worker */
        if (s->fnew) { ADXF_Close(s->fnew); s->fnew = NULL; }
        wake();
        if (destroy) while (find(h)) cond_wait(&g_cv, &g_mx);   /* the object is freed after we return */
    }
    mutex_unlock(&g_mx);
}
static void native_stop_kind(int kind) {             /* Finish: every native handle of a kind, Destroy semantics */
    for (;;) {
        U h = 0;
        mutex_lock(&g_mx);
        for (int i = 0; i < NSLOT && !h; i++) if (g_slot[i].h && g_slot[i].kind == kind) h = g_slot[i].h;
        mutex_unlock(&g_mx);
        if (!h) return;
        native_stop(h, 1);
    }
}
/* a native start that found an original (non-AST1) file is reissued here, from the game thread */
static void fallback(U h) {
    char name[256];
    if (!peek(h)) return;
    mutex_lock(&g_mx);
    slot_t *s = find(h);
    if (!s || !s->miss) { mutex_unlock(&g_mx); return; }
    int kind = s->kind, afs = s->afs;
    U a1 = s->a1, a2 = s->a2;
    memcpy(name, s->name, sizeof name);
    s->h = 0; s->miss = 0;                             /* no worker resources left (detached before miss was set) */
    adxt_dc_stats.fallbacks++;
    mutex_unlock(&g_mx);
    if (kind == K_ADXT) { if (afs) CALL(__real_func_006AE668, h, a1, a2); else CALL(__real_func_006AE8C8, h, name, 0); }
    else { if (afs) CALL(__real_func_006B13D0, h, a1, a2); else CALL(__real_func_006B1360, h, name, a2); }
}
/* 1: a start waits to be reissued. The CRI server's own GetStat (0x6B0140) does that too, so its tick is not empty then
 * (dc_critick.c). */
int adxt_dc_reissue(void) { for (int i = 0; i < NSLOT; i++) if (*(volatile int *)&g_slot[i].miss) return 1; return 0; }
static int native_query(U h, int ready, int *v) {     /* 1: native handle, *v = status / ready flag */
    if (!peek(h)) return 0;
    fallback(h);
    mutex_lock(&g_mx);
    slot_t *s = find(h);
    if (s) *v = ready ? s->ready : s->stat;
    mutex_unlock(&g_mx);
    return s != NULL;
}
static U start_fname(int kind, U h, U fname, U a2) {
    const char *fn = (const char *)(uintptr_t)fname;
    ADXF f = ADXF_Open(fn, NULL);
    if (!f) {                                          /* original path reports it (error / ERROR status) */
        adxt_dc_stats.nofile++;
        printf("AICA MISS stream %s %s: not on disc, original start\n", kname(kind), fn);
        return 0;
    }
    if (kind == K_ADXT) CALL(__real_func_006AB8B8, h, 0, 0); else CALL(__real_func_006B16B8, h, 0, 0);   /* start stops first */
    if (start_native(h, kind, f, 0, fname, a2, fn)) return 1;
    ADXF_Close(f);
    return 0;
}
static U start_afs(int kind, U h, U ptid, U fid) {
    char name[32];
    ADXF f = ADXF_DcOpenAfsSoft((int32_t)ptid, (int32_t)fid);
    if (!f) {
        adxt_dc_stats.nofile++;
        printf("AICA MISS stream %s afs %ld/%ld: no AFS entry, original start\n", kname(kind), (long)(int32_t)ptid, (long)(int32_t)fid);
        return 0;
    }
    if (kind == K_ADXT) CALL(__real_func_006AB8B8, h, 0, 0); else CALL(__real_func_006B16B8, h, 0, 0);
    snprintf(name, sizeof name, "afs %ld/%ld", (long)(int32_t)ptid, (long)(int32_t)fid);
    if (start_native(h, kind, f, 1, ptid, fid, name)) return 1;
    ADXF_Close(f);
    return 0;
}

/* ---------------- ADXT ---------------- */
U __wrap_func_006AE8C8(SIG) {   /* ADXT_StartFname(adxt, fname) */
    if (adxt_dc_native && a0 && a1 && start_fname(K_ADXT, a0, a1, 0)) return 0;
    native_stop(a0, 0);
    return __real_func_006AE8C8(ARGS);
}
U __wrap_func_006AE668(SIG) {   /* ADXT_StartAfs(adxt, patid, fid) */
    if (adxt_dc_native && a0 && start_afs(K_ADXT, a0, a1, a2)) return 0;
    native_stop(a0, 0);
    return __real_func_006AE668(ARGS);
}
U __wrap_func_006AB8B8(SIG) { native_stop(a0, 0); return __real_func_006AB8B8(ARGS); }   /* ADXT_Stop */
U __wrap_func_006AB278(SIG) { native_stop(a0, 1); return __real_func_006AB278(ARGS); }   /* ADXT_Destroy */
U __wrap_func_006AB9A8(SIG) {   /* ADXT_GetStat */
    int v;
    if (a0 && native_query(a0, 0, &v)) return (U)v;
    return __real_func_006AB9A8(ARGS);
}
U __wrap_func_006AD6E8(SIG) {   /* ADXT_IsReadyPlayStart */
    int v;
    if (a0 && native_query(a0, 1, &v)) return (U)v;
    return __real_func_006AD6E8(ARGS);
}
U __wrap_func_006AD750(SIG) { U r = __real_func_006AD750(ARGS); if (peek(a0)) { fallback(a0); wake(); } return r; }   /* ADXT_Pause */
U __wrap_func_006AC710(SIG) { U r = __real_func_006AC710(ARGS); if (peek(a0)) wake(); return r; }                     /* ADXT_SetOutVol */

/* ---------------- AIXP ---------------- */
U __wrap_func_006B1360(SIG) {   /* AIXP_StartFname(aixp, fname, atr) */
    if (adxt_dc_native && a0 && a1 && start_fname(K_AIXP, a0, a1, a2)) return 0;
    native_stop(a0, 0);
    return __real_func_006B1360(ARGS);
}
U __wrap_func_006B13D0(SIG) {   /* AIXP_StartAfs(aixp, patid, fid) */
    if (adxt_dc_native && a0 && start_afs(K_AIXP, a0, a1, a2)) return 0;
    native_stop(a0, 0);
    return __real_func_006B13D0(ARGS);
}
U __wrap_func_006B16B8(SIG) { native_stop(a0, 0); return __real_func_006B16B8(ARGS); }   /* AIXP_Stop */
U __wrap_func_006B0F48(SIG) { native_stop(a0, 1); return __real_func_006B0F48(ARGS); }   /* AIXP_Destroy */
U __wrap_func_006A4168(SIG) { if (*adxt_dc_adxt_init == 1) native_stop_kind(K_ADXT); return __real_func_006A4168(ARGS); }   /* ADXT_Finish */
U __wrap_func_006B09C0(SIG) { if (*adxt_dc_aixp_init == 1) native_stop_kind(K_AIXP); return __real_func_006B09C0(ARGS); }   /* AIXP_Finish */
U __wrap_func_006B17A0(SIG) {   /* AIXP_GetStat */
    int v;
    if (a0 && native_query(a0, 0, &v)) return (U)v;
    return __real_func_006B17A0(ARGS);
}
U __wrap_func_006B1E90(SIG) { U r = __real_func_006B1E90(ARGS); if (peek(a0)) { fallback(a0); wake(); } return r; }   /* AIXP_Pause */
U __wrap_func_006B2CD0(SIG) { U r = __real_func_006B2CD0(ARGS); if (peek(a0)) wake(); return r; }                     /* AIXP_SetOutVol */
U __wrap_func_006B2E70(SIG) { U r = __real_func_006B2E70(ARGS); if (peek(a0)) wake(); return r; }                     /* AIXP_SetTrVol */

void adxt_dc_stats_print(const char *tag) {
    adxt_dc_stats_t *t = &adxt_dc_stats;
    int play = 0;                                      /* no g_mx: also called from the watchdog dump */
    for (int i = 0; i < NSLOT; i++) play += g_slot[i].h && g_slot[i].ph == PH_PLAY;
    printf("AICA-ADXT %s: starts %lu native %lu miss %lu nofile %lu fallback %lu error %lu ended %lu playing %d worker %lu ms\n",
           tag ? tag : "", (unsigned long)t->starts, (unsigned long)t->native, (unsigned long)t->misses,
           (unsigned long)t->nofile, (unsigned long)t->fallbacks, (unsigned long)t->errors, (unsigned long)t->ends, play,
           (unsigned long)(t->work_us / 1000));
}
int adxt_dc_slot_of(U h) {   /* test / debug: native slot bound to h, -1 if none */
    mutex_lock(&g_mx);
    slot_t *s = find(h);
    int r = s ? (int)(s - g_slot) : -1;
    mutex_unlock(&g_mx);
    return r;
}
