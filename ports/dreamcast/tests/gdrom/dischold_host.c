/* Host test of the drive's queue (dc_disc.c q_take, dc_disc_submit, dc_disc_hold): tests/gdrom/dischold_host.sh.  TEST ONLY.
 * Random submits, holds and turns of the reader (one semaphore count each), against a model of the queue: the request that runs is the
 * first one that may; a read-ahead or a piece of music never runs while the drive is held; every other read runs then as ever; when all counts are used up
 * and nothing is held, no request is left behind.  In play the same two kinds also wait NEXT ms after an urgent read, up to LATE ms after they were asked for. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define DC_DISC_REQ_QUEUED 1
#define DC_DISC_TRY 2
#define HELD(r) ((r)->ahead || (r)->opt >= 2)            /* the model's own rule */
typedef struct dc_disc_req dc_disc_req;
struct dc_disc_req { uint32_t lba, nsct; void *buf; int32_t state; dc_disc_req *next; uint8_t opt, ahead, urgent; uint32_t t0; };
static uint32_t T = 1000, urg; static int play;          /* the clock; the last urgent read's end by the model; the stage's play state */
static uint64_t timer_ms_gettime64(void) { return T; }
int dc_cold_playing(void) { return play; }
typedef struct { int n; } semaphore_t; typedef int mutex_t;
static int thd, *g_reader = &(int){0}; static mutex_t g_q; static semaphore_t g_qsem; static dc_disc_req *g_head, *g_tail;
static void start_reader(void) {}
static int *thd_get_current(void) { return &thd; }
static void dc_vm_note_write(uint32_t a, uint32_t n) { (void)a; (void)n; }
static void dc_vm_disc_asked(void) {}
static void mutex_lock(mutex_t *m) { if ((*m)++) { puts("FAIL: locked twice"); exit(1); } }
static void mutex_unlock(mutex_t *m) { if (--*m) { puts("FAIL: not locked"); exit(1); } }
static void sem_signal(semaphore_t *s) { s->n++; }
static int npass; static void thd_pass(void) { npass++; }    /* dc_disc_hold(0) with music waiting and no request running: the reader's turn */
#include "dischold_body.inc"
#define N 12
static dc_disc_req q[N], *m[N]; static uint32_t at[N]; static int mn, hold, soon; static unsigned ran, passed, stayed;   /* at: q's time of asking */
static int stays(const dc_disc_req *r) { return play && urg && T - urg < 60 && T - at[r - q] < 250; }
static int bad(const char *t, int s) { printf("dischold_host: seed %d: %s: FAIL\n", s, t); return 1; }
static uint32_t mus;                                      /* the model: when the last piece of music ended */
static const char *music_ok(void) {
    int want = mus && T - mus < 150;
    for (int k = 0; k < mn; k++) want |= m[k]->opt >= 2;
    return dc_disc_music() == want ? NULL : "music in a row or not";
}
static const char *turn(void) {                          /* reader() */
    if (g_qsem.n) g_qsem.n--;                             /* (none left: the timed wait ran out, soon) */
    mutex_lock(&g_q); dc_disc_req *r = q_take(); soon = g_head && !g_hold; mutex_unlock(&g_q);
    int k = 0; while (k < mn && HELD(m[k]) && (hold || stays(m[k]))) { stayed += !hold; k++; }
    if (r != (k < mn ? m[k] : NULL)) return "not the first request that may run";
    if (!r) { g_run = 0; return NULL; }
    if (k) passed++;
    if (r->opt >= 2) { T += (uint32_t)rand() % 200; mus = g_mus_t = T; g_mus_n--; }
    if (r->urgent) { T += (uint32_t)rand() % 200; urg = g_urg = T; }
    memmove(m + k, m + k + 1, (size_t)(--mn - k) * sizeof *m); r->state = 0; g_run = 0; ran++;
    return music_ok();
}
int main(void) {
    for (int s = 1; s <= 2000; s++) {
        const char *e;
        srand((unsigned)s); play = s & 1; urg = g_urg = 0; soon = 0; mus = g_mus_t = 0;
        for (int i = 0; i < 400; i++) switch (T += (uint32_t)rand() % 20, rand() % 5) {
            case 0: case 1: {
                dc_disc_req *r = &q[rand() % N]; if (r->state) break;
                const int f = rand() % 3 - 1;
                r->opt = (uint8_t)(rand() % 5); r->ahead = (uint8_t)rand();               /* what stood there before does not count */
                if (dc_disc_submit(r, f) || r->ahead != (f < 0)) return bad("submit", s);
                if (r->urgent != (f > 0 && !r->opt)) return bad("urgent", s);
                at[r - q] = T;
                if (f > 0) { memmove(m + 1, m, (size_t)mn * sizeof *m); m[0] = r; } else m[mn] = r;
                mn++; break; }
            case 2: if (hold && rand() % 2) { hold--; int want = 0; npass = 0;
                    if (!hold && !g_run) for (int k = 0; k < mn; k++) want |= m[k]->opt >= 2;
                    dc_disc_hold(0); if (npass != want) return bad("music waits and the reader gets no turn, or a turn for nothing", s); } else if (hold < 2) { hold++; dc_disc_hold(1); } break;
            default: if ((e = music_ok()) || ((g_qsem.n || soon) && (e = turn()))) return bad(e, s);
        }
        for (int t = 0; t < 100 && (g_qsem.n || soon); t++, T += 10) if ((e = turn())) return bad(e, s);
        for (int k = 0; k < mn; k++) if (!hold || !HELD(m[k])) return bad("a request is left behind", s);
        while (hold) { hold--; dc_disc_hold(0); }
        for (int t = 0; t < 100 && (g_qsem.n || soon); t++, T += 10) if ((e = turn())) return bad(e, s);
        if (mn || g_head || g_tail) return bad("a read-ahead is left behind after the hold", s);
    }
    printf("dischold_host: %u reads, %u of them past one that was held back, %u times one stayed behind an urgent read: %s\n", ran, passed, stayed, passed && stayed ? "all pass" : "FAIL");
    return !(passed && stayed);
}
