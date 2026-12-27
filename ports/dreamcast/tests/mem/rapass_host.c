/* Host test of the read-ahead of file pages in play.  TEST ONLY.
 * tests/mem/rapass_host.sh cuts ra_set .. ra_pass out of src/mem/dc_vmem.c and adxf_dc_refill_on out of src/platform/cri_adxf_dc.c; the list is
 * src/mem/dc_fileorder.c itself. A page is its number in the first word. One thread: what others do happens inside the reads. */
#pragma GCC diagnostic ignored "-Waddress"
#define FO_TABLE "../../build-mem/ra_order.inc"
#include "../../src/mem/dc_fileorder.c"
#include <stdio.h>
#include <string.h>
static int fails;
#define FAIL(...) do { if (fails++ < 12) { printf("FAIL " __VA_ARGS__); printf("\n"); } } while (0)
#define DC_VM_FRAME 65536u
#define NOWN 0xFFFFFFFFu
#define BG_RESERVE 3u
#define PRIO_MAX 4096
#define PRIO_DEFAULT 10
enum { K_DIRECT, K_PAGED, K_ANON };
#define NPG 12u
#define NREG 1
typedef struct { uint8_t kind; uint32_t size, *fsa, *fsb, *feo, *fhs, *apt; } region_t;
typedef struct { int real_prio; } kthread_t;
typedef int mutex_t, condvar_t, semaphore_t;
static uint32_t v_sa[NPG], v_sb[NPG], v_eo[NPG], v_hs[NPG], v_apt[NPG];
static region_t reg[NREG] = { { K_ANON, NPG << 16, v_sa, v_sb, v_eo, v_hs, v_apt } };
static int nreg = 1, r_irq, r_lock;
static uint32_t afree[32], nafree, fown[32];
static int irq_disable(void) { return r_irq++; }
static void irq_restore(int o) { r_irq = o; }
static int mutex_lock(mutex_t *m) { (void)m; return 0; }
static int mutex_unlock(mutex_t *m) { (void)m; return 0; }
static void cond_broadcast(condvar_t *c) { (void)c; }
static void thd_set_prio(kthread_t *t, int p) { t->real_prio = p; }
static void thd_sleep(int ms) { (void)ms; }
static int ready_cb(void *a, void *b) { (void)a; (void)b; return 0; }
static int thd_each(int (*cb)(void *, void *), void *d) { (void)cb; (void)d; return 0; }
static uint32_t fidx(uint32_t f) { return (f >> 16) & 31u; }
static uint32_t frames_free(void) { return nafree; }
static uint32_t anon_frame_raw(void) { return nafree ? afree[--nafree] & 0x7FFFFFFFu : 0; }
static void anon_used_update(void) {}
static int fdropped(const region_t *r, uint32_t pg) { return r->fsa[pg] && !r->apt[pg]; }
/* "VRAM": `room` slots; a page filed there is pushed out again at once when `churn` */
static uint32_t held[NPG]; static int room, churn, filed;
static int pg_of(uint32_t sa, uint32_t eo) { for (uint32_t p = 0; p < NPG; p++) if (v_sa[p] == sa && v_eo[p] == eo) return (int)p; return -1; }
static int base_held(const region_t *r, uint32_t pg, int in) { (void)r; (void)in; return (int)held[pg]; }
static int back_held(const region_t *r, uint32_t pg) { return base_held(r, pg, -1); }
int dc_cold_playing(void) { return 1; }
static uint32_t f_word[32];                              /* first word of each frame */
int dc_cold_file_ahead(uint32_t sa, uint32_t eo, const void *src) {
    const int p = pg_of(sa, eo);
    if (p < 0 || held[p] || room <= 0) return 0;
    if (src) { filed++; if (!churn) { held[p] = 1; room--; } }
    return 1;
}
void dc_cold_file_put(uint32_t sa, uint32_t eo, const void *src) { (void)sa; (void)eo; (void)src; }
static uint32_t fhash(uint32_t f) { return f_word[fidx(f)]; }
uint32_t dc_adxf_entry_lba(uint32_t part, uint32_t idx) { (void)part; return 100 + idx; }
/* the reader below adxf_dc_refill_on; the mutex is the game's `lock` times */
#define ADXF_SCT_SIZE 2048u
static struct { uint32_t lba, n; uint8_t *buf; } rf_last;
static int due_n;                                        /* code pages the sweep wants: after so many looks there are some, < 0 = always */
int dc_cold_code_due(void) { return due_n < 0 || (due_n && !--due_n && (due_n = -1)); }
static int rf_on, lock, reads[NPG], bad, stop_in, g_rtc_mtx, nread;
static int mutex_trylock(mutex_t *m) { (void)m; if (lock > 0) { lock--; r_lock++; return -1; } return 0; }
static int refill_page(uint8_t *dst, uint32_t sa, uint32_t sb, uint32_t eo, uint8_t *t1, uint8_t *t2);
#include "rapass_body.inc"
static int refill_page(uint8_t *dst, uint32_t sa, uint32_t sb, uint32_t eo, uint8_t *t1, uint8_t *t2) {
    const int p = pg_of(sa, eo);
    (void)sb; (void)t1; (void)t2;
    if (r_irq) FAIL("a read with the interrupts masked");
    if (p < 0) { FAIL("reads a page of nobody"); return -1; }
    reads[p]++; nread++;
    if (nread > 400) { FAIL("a run without an end"); dc_vm_ahead_stop = 1; return -1; }
    if (stop_in && !--stop_in) { dc_vm_ahead_stop = 1; return -1; }
    f_word[fidx((uint32_t)(uintptr_t)dst)] = v_hs[p] + (uint32_t)bad;
    return 0;
}
static kthread_t me;
static void start(void) {
    ra_thd = &me; dc_fo_stage(0x7777); dc_fo_stage(1);
    memset(held, 0, sizeof held); memset(reads, 0, sizeof reads); memset(v_apt, 0, sizeof v_apt);
    nafree = 0; for (uint32_t i = 1; i <= 8; i++) afree[nafree++] = i << 16 | 0x80000000u;
    room = 8; churn = due_n = lock = bad = filed = stop_in = nread = r_lock = 0;
    for (uint32_t p = 0; p < NPG; p++) { v_sa[p] = 100 + p / 6; v_sb[p] = 0; v_eo[p] = p % 6 * DC_VM_FRAME; v_hs[p] = 1000 + p; }
}
static void end(const char *w) { if (nafree != 8 || r_irq || ra.on || me.real_prio != PRIO_DEFAULT) FAIL("%s: %u frames, irq %d, on %u, prio %d", w, (unsigned)nafree, r_irq, (unsigned)ra.on, me.real_prio); }
int main(void) {
    static const int L[] = { 1, 2, 4, 7 };                /* the list (rapass_host.sh): 1 and 2 follow each other */
    const int n = 4;
    /* every page of the list once, no other */
    start(); if (dc_fo_n() != (uint32_t)n || !fl_due()) FAIL("%u pages in the list", (unsigned)dc_fo_n());
    for (int t = 0; t < 10; t++) ra_pass();
    for (int i = 0; i < n; i++) if (reads[L[i]] != 1 || !held[L[i]]) FAIL("page %d: %d reads", L[i], reads[L[i]]);
    if (nread != n || filed != n || fl_due()) FAIL("%d reads, %d filed", nread, filed);
    end("all");
    /* the game holds the reader for 20 tries: none of them counts, all pages come after it */
    start(); lock = 20;
    for (int t = 0; t < 20; t++) { ra_pass(); if (nread) FAIL("busy: a read"); if (!fl_due()) { FAIL("busy: the list is empty after %d tries", t + 1); break; } }
    if (r_lock != 20) FAIL("busy: %d tries, not one a run", r_lock);
    for (int t = 0; t < 10; t++) ra_pass();
    for (int i = 0; i < n; i++) if (!held[L[i]]) FAIL("busy: page %d lost for the play", L[i]);
    end("busy");
    /* filed pages pushed out again each time: two reads a page, then none */
    start(); churn = 1;
    for (int t = 0; t < 60; t++) ra_pass();
    for (int i = 0; i < n; i++) if (reads[L[i]] != 2) FAIL("churn: page %d read %d times", L[i], reads[L[i]]);
    if (nread != 2 * n || fl_due()) FAIL("churn: %d reads", nread);
    end("churn");
    /* wrong data: four times a page */
    start(); bad = 1;
    for (int t = 0; t < 60; t++) ra_pass();
    for (int i = 0; i < n; i++) if (reads[L[i]] != 4 || held[L[i]]) FAIL("bad: page %d read %d times", L[i], reads[L[i]]);
    end("bad");
    /* the game (a file, code: cold_read) wants the drive in the middle of a read: the run ends there, the page does not count as tried */
    start();
    for (int t = 0; t < 12; t++) { const int r0 = nread; stop_in = 1; ra_pass(); if (nread != r0 + 1) FAIL("stop: %d reads in a run", nread - r0); }
    stop_in = 0;
    for (int t = 0; t < 10; t++) ra_pass();
    for (int i = 0; i < n; i++) if (!held[L[i]]) FAIL("stop: page %d lost for the play", L[i]);
    end("stop");
    /* asked for meanwhile: not read, also not as the next of the entry; no slot: no read */
    start(); dc_fo_asked(v_sa[2], v_eo[2]);
    for (int t = 0; t < 10; t++) ra_pass();
    if (reads[2] || reads[1] != 1 || reads[4] != 1 || reads[7] != 1) FAIL("asked: reads %d %d %d %d", reads[1], reads[2], reads[4], reads[7]);
    end("asked");
    start(); room = 0; for (int t = 0; t < 10; t++) ra_pass();
    if (nread) FAIL("no slot: %d reads", nread);
    room = 8; for (int t = 0; t < 10; t++) ra_pass();
    if (nread != n) FAIL("a slot again: %d reads", nread);
    end("room");
    /* after the game's own re-read of page 7 or 2 (its two frames left): the list first; with nothing of it left, on in the entry, RA_MORE pages at most */
#define REREAD(p) do { ra.r = reg; ra.pg = (p); ra.t1 = afree[--nafree] & 0x7FFFFFFFu; ra.t2 = afree[--nafree] & 0x7FFFFFFFu; ra_pass(); } while (0)
    start(); REREAD(8);
    if (reads[9] || nread != n) FAIL("list first: %d reads, page 9 %d", nread, reads[9]);
    end("list first");
    REREAD(8);
    if (reads[9] != 1 || reads[10] != 1 || reads[11] != 1 || nread != n + 3 || !held[11]) FAIL("on: %d reads", nread);
    end("on");
    REREAD(8); REREAD(2);                                /* 9 is in VRAM; 3 is not, 4 is the list's and done */
    if (reads[9] != 1 || reads[3] != 1 || reads[4] != 1 || nread != n + 4) FAIL("on, held: %d reads", nread);
    end("on, held");
    start(); room = 4; REREAD(8); REREAD(8);
    if (nread != n) FAIL("on, no slot: %d reads", nread);
    end("on, no slot");
    start(); for (int t = 0; t < 4; t++) ra_pass();
    v_sa[6] = v_sa[7] = v_sa[8] = v_sa[9] = v_sa[10] = v_sa[11] = 300; for (uint32_t p = 6; p < NPG; p++) v_eo[p] = (p - 6) * DC_VM_FRAME, held[p] = 0;
    nread = 0; REREAD(6);
    if (nread != RA_MORE || reads[11]) FAIL("on, the limit: %d reads", nread);
    end("on, the limit");
    /* code first: no page while the sweep wants some, whenever that begins; none counts as tried; the list goes on afterwards */
    start(); due_n = -1; for (int t = 0; t < 10; t++) { ra_pass(); REREAD(8); }
    if (nread || fl_due()) FAIL("code: %d reads", nread);
    end("code");
    due_n = 0; for (int t = 0; t < 10; t++) ra_pass();
    if (nread != n) FAIL("code, after: %d reads", nread);
    end("code, after");
    for (int at = 1; at < 9; at++) {
        start(); due_n = at; ra_pass(); const int r0 = nread;
        for (int t = 0; t < 6; t++) ra_pass();
        if (nread != r0 || r0 >= at || dc_vm_ahead_on()) FAIL("code at look %d: %d, then %d reads", at, r0, nread);
        end("code at a look");
        due_n = 0; for (int t = 0; t < 10; t++) ra_pass();
        if (nread != n) FAIL("code at look %d: %d reads in the end", at, nread);
    }
    printf("rapass_host: %d failures\n", fails);
    return fails != 0;
}
