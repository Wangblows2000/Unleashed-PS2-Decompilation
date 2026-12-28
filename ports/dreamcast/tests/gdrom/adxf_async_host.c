/* Host test of the Dreamcast half of src/platform/cri_adxf_dc.c: opens whose header is still on its way, with a reader thread and a drive that is
 * slow or fails, over the synthetic archive of mk_lz_afs.py (with and without its size list). Run by adxf_async_host.sh, on one CPU.
 * usage: adxf_async_host DIR LISTED(0/1) */
#define ADXF_DC_ASYNC_API
#include "kos_shim.h"
#include "cri_adxf_dc.h"
#include "dc_disc.h"
#include "../../src/mem/dc_vmem.h"
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#define BASE 1000u
#define NB (1u << 20)
static uint8_t *disc; static uint32_t disc_n; static int fails, listed;
#define BAD(...) do { fails++; printf("  BAD: " __VA_ARGS__); printf("\n"); } while (0)
/* ---- threads ---- */
__thread kthread_t *k_self;
struct st { void *(*fn)(void *); void *arg; kthread_t *k; };
static void *enter(void *p) { struct st s = *(struct st *)p; free(p); k_self = s.k; return s.fn(s.arg); }
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*fn)(void *), void *arg) {
    (void)a; kthread_t *k = calloc(1, sizeof *k); struct st *s = malloc(sizeof *s); *s = (struct st){ fn, arg, k };
    pthread_create(&k->t, NULL, enter, s); pthread_detach(k->t); return k;
}
/* ---- drive: one command at a time in queue order, as dc_disc.c ---- */
static pthread_mutex_t q = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
static dc_disc_req *head, *tail; static int reader_up;
static unsigned slow_us = 300; static uint32_t bad_lba, bad_n; static volatile int hold;   /* bad_n commands at bad_lba fail; hold: the drive stands still */
static int xfer(uint32_t lba, uint32_t n, void *buf) {
    for (const uint64_t t0 = timer_ms_gettime64(); hold; usleep(200)) if (timer_ms_gettime64() - t0 > 8000) { BAD("the game's thread waits for a drive that stands still"); exit(1); }
    usleep(slow_us + (unsigned)rand() % (slow_us + 1));
    if (bad_n && lba == bad_lba) { bad_n--; return -1; }
    if (lba < BASE || (uint64_t)(lba - BASE + n) * 2048 > disc_n) { BAD("read outside the archive: %u + %u", lba - BASE, n); return -1; }
    memcpy(buf, disc + (lba - BASE) * 2048ul, n * 2048ul); return 0;
}
static int pending(dc_disc_req *r) { int s = r->state; return s == DC_DISC_REQ_QUEUED || s == DC_DISC_REQ_BUSY || (s & 0x100); }
static void *reader(void *a) {
    (void)a; pthread_mutex_lock(&q);
    for (;;) {
        while (!head) pthread_cond_wait(&cv, &q);
        dc_disc_req *r = head; head = r->next; if (!head) tail = NULL;
        r->state = DC_DISC_REQ_BUSY; pthread_mutex_unlock(&q);
        int st = xfer(r->lba, r->nsct, r->buf) ? DC_DISC_REQ_ERR : DC_DISC_REQ_OK;
        if (r->done) { r->state = st | 0x100; r->done(r); pthread_mutex_lock(&q); if (r->state & 0x100) r->state = st; }
        else { pthread_mutex_lock(&q); r->state = st; }
        pthread_cond_broadcast(&cv);
    }
}
int dc_disc_submit(dc_disc_req *r, int front) {
    pthread_mutex_lock(&q); if (!reader_up) { reader_up = 1; kthread_attr_t at = { 0 }; thd_create_ex(&at, reader, NULL); }
    r->state = DC_DISC_REQ_QUEUED; r->next = NULL;
    if (front) { r->next = head; head = r; if (!tail) tail = r; } else { if (tail) tail->next = r; else head = r; tail = r; }
    pthread_cond_broadcast(&cv); pthread_mutex_unlock(&q); return 0;
}
int dc_disc_wait(dc_disc_req *r) { pthread_mutex_lock(&q); while (pending(r)) pthread_cond_wait(&cv, &q); int e = r->state == DC_DISC_REQ_ERR; pthread_mutex_unlock(&q); return e ? -1 : 0; }
int dc_disc_read_lba(uint32_t lba, uint32_t n, void *b) { dc_disc_req r; memset(&r, 0, sizeof r); r.lba = lba; r.nsct = n; r.buf = b; dc_disc_submit(&r, 1); return dc_disc_wait(&r); }
int dc_disc_read(const dc_disc_file *f, uint32_t s, uint32_t n, void *b) { return dc_disc_read_lba(f->lba + s, n, b); }
int dc_disc_open(const char *p, dc_disc_file *o) { (void)p; o->lba = BASE; o->size = disc_n; return 0; }
int dc_disc_read_on(uint32_t l, uint32_t n, void *b, int s) { (void)l; (void)n; (void)b; (void)s; return 1; }
void dc_disc_hold(int on) { (void)on; }
/* ---- memory: no ANON pool ---- */
volatile uint32_t dc_vm_ahead_asked, dc_vm_ahead_stop; int dc_vm_ahead_pause(void) { return 1; }
void *dc_vm_anon_carve(uint32_t n) { (void)n; return NULL; } int dc_vm_anon_uncarve(void *p) { (void)p; return 0; }
int dc_vm_anon_release(uint32_t v, uint32_t n) { (void)v; (void)n; return 0; } int dc_vm_anon_peek(uint32_t v, uint32_t *p) { (void)v; (void)p; return -1; }
void dc_vm_set_refill(dc_vm_refill_fn f) { (void)f; } void dc_vm_note_write(uint32_t v, uint32_t n) { (void)v; (void)n; }
void dc_vm_note_file(uint32_t v, uint32_t n, uint32_t a, uint32_t b, uint32_t e) { (void)v; (void)n; (void)a; (void)b; (void)e; }
/* ---- the game ---- */
static uint8_t *ref[64], *mem; static long len[64]; static int n_ent; static uint32_t lba_of[64]; static int raw[64], known[64];
static uint32_t rd(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }
static uint8_t *slurp(const char *d, const char *n, long *z) {
    char p[600]; snprintf(p, sizeof p, "%s/%s", d, n); FILE *f = fopen(p, "rb"); if (!f) { printf("no %s\n", p); exit(2); }
    fseek(f, 0, SEEK_END); *z = ftell(f); rewind(f); uint8_t *b = calloc(1, (size_t)*z + 4096); if (fread(b, 1, (size_t)*z, f) != (size_t)*z) exit(2); fclose(f); return b;
}
static int sct(int i) { return (int)((len[i] + 2047) / 2048); }
static int wait_read(ADXF f) { uint64_t t0 = timer_ms_gettime64(); int s; while ((s = ADXF_GetStat(f)) == ADXF_STAT_READING) { usleep(100); if (timer_ms_gettime64() - t0 > 20000) { BAD("a read never ends"); exit(1); } } return s; }
static void settle(void) { usleep(slow_us * 8 + 3000); }
static int whole(int i, uint8_t *b) { return !memcmp(b, ref[i], (size_t)len[i]); }   /* (a stored entry's tail is the disc's padding, zero too) */
static void size_ok(ADXF f, int i, const char *w) { if (ADXF_GetFsizeByte(f) != len[i] || ADXF_GetFsizeSct(f) != sct(i)) BAD("%s: entry %d is %d bytes, %ld expected", w, i, (int)ADXF_GetFsizeByte(f), len[i]); }

static void as_the_game(void) {                          /* open, size, buffer; the next update: read; then only the status */
    for (int round = 0; round < 6; round++) for (int i = 0; i < n_ent; i++) {
        const uint64_t w0 = adxf_stats.blocked_us; const uint32_t o0 = adxf_stats.open_waits;
        hold = 1;                                         /* the drive answers nothing: a game thread that waits for it stands still */
        ADXF f = ADXF_OpenAfs(0, i); uint8_t *b = mem;
        if (!known[i]) hold = 0;
        if (!f || !ADXF_DcIsOpenDone(f)) { BAD("open %d", i); hold = 0; continue; }
        size_ok(f, i, "just opened"); memset(b, 0xA5, (size_t)sct(i) * 2048 + 64);
        if (round & 1) { hold = 0; settle(); hold = known[i]; }
        if (ADXF_ReadNw(f, sct(i), b) != sct(i)) BAD("ReadNw %d", i);
        if (known[i] && (adxf_stats.open_waits != o0 || adxf_stats.blocked_us != w0)) BAD("entry %d: the game waited for the disc", i);
        hold = 0;
        if (wait_read(f) != ADXF_STAT_READEND || !whole(i, b)) BAD("entry %d: contents", i);
        if (ADXF_GetNumReadSct(f) != sct(i) || ADXF_Tell(f) != sct(i)) BAD("entry %d: position after the read", i);
        for (int k = 0; k < 64; k++) if (b[(size_t)sct(i) * 2048 + (size_t)k] != 0xA5) { BAD("entry %d: written past the end", i); break; }
        size_ok(f, i, "after the read"); ADXF_Close(f);
    }
}
static void parts(void) {                                /* reads of pieces, the first of them asked for before the header is there */
    for (int k = 0; k < 160; k++) {
        const int i = rand() % n_ent; ADXF f = ADXF_OpenAfs(0, i); uint8_t *b = mem;
        for (int j = 0; j < 3; j++) {
            const int a = rand() % sct(i), m = sct(i) - a, c = 1 + rand() % (m > 40 ? 40 : m); ADXF_Seek(f, a, ADXF_SEEK_SET);
            memset(b, 0x5A, (size_t)c * 2048 + 1); if (ADXF_ReadNw(f, c, b) != c || wait_read(f) != ADXF_STAT_READEND) BAD("piece of %d: %d + %d", i, a, c);
            else if (memcmp(b, ref[i] + a * 2048l, (size_t)c * 2048) || b[(size_t)c * 2048] != 0x5A) BAD("piece of %d: %d + %d: contents", i, a, c);
        }
        ADXF_Close(f);
    }
}
static void given_up(void) {                             /* Close and Stop at every point of an open and a read */
    for (int k = 0; k < 400; k++) {
        const int i = rand() % n_ent, how = k & 3; ADXF f = ADXF_OpenAfs(0, i); uint8_t *b = mem;
        if (how) { memset(b, 0, (size_t)sct(i) * 2048); if (ADXF_ReadNw(f, sct(i), b) != sct(i)) BAD("ReadNw %d", i); }
        if (k & 4) usleep((unsigned)rand() % (slow_us * 4));
        if (how >= 2) {
            ADXF_Stop(f); int s = ADXF_GetStat(f); if (s != ADXF_STAT_STOP) BAD("status %d after Stop", s);
            if (how == 3) { if (ADXF_GetNumReadSct(f) == sct(i) && ADXF_Tell(f) == sct(i)) ; else {      /* and read again with the same handle */
                ADXF_Seek(f, 0, ADXF_SEEK_SET); if (ADXF_ReadNw(f, sct(i), b) != sct(i) || wait_read(f) != ADXF_STAT_READEND || !whole(i, b)) BAD("entry %d after Stop", i); } }
        }
        ADXF_Close(f); memset(b, 0xC3, (size_t)sct(i) * 2048);
        if (k % 8 == 0) { settle(); for (long z = 0; z < sct(i) * 2048l; z++) if (b[z] != 0xC3) { BAD("written after Close (entry %d)", i); break; } }
    }
}
static void many(void) {                                 /* eight files open at once: one prefetch buffer between them */
    for (int r = 0; r < 20; r++) {
        ADXF f[8]; int id[8]; uint8_t *b[8];
        for (int k = 0; k < 8; k++) { id[k] = rand() % n_ent; b[k] = mem + k * NB; f[k] = ADXF_OpenAfs(0, id[k]); size_ok(f[k], id[k], "of eight"); if (ADXF_ReadNw(f[k], sct(id[k]), b[k]) != sct(id[k])) BAD("ReadNw of eight"); }
        for (int k = 7; k >= 0; k--) { if (r & 1 && k == 3) { ADXF_Close(f[k]); continue; } if (wait_read(f[k]) != ADXF_STAT_READEND || !whole(id[k], b[k])) BAD("entry %d of eight", id[k]); ADXF_Close(f[k]); }
    }
}
static void unreadable(void) {                           /* the first read fails for good, once, or after the game has asked */
    for (int i = 0; i < n_ent; i++) for (int late = 0; late < 2; late++) {
        bad_lba = lba_of[i]; bad_n = 1; ADXF f = ADXF_OpenAfs(0, i); const uint64_t t0 = timer_ms_gettime64();
        while (late && ADXF_DcIsOpenDone(f) && timer_ms_gettime64() - t0 < 5000) usleep(200);
        const int r = ADXF_ReadNw(f, sct(i), mem), s = wait_read(f);
        if (s != ADXF_STAT_ERROR) BAD("entry %d%s: status %d after a failed first read", i, late ? ", asked late" : "", s);
        if ((late || !known[i]) && r != -1) BAD("entry %d: ReadNw %d after a failed first read", i, r);
        if (late && ADXF_DcIsOpenDone(f)) BAD("entry %d counts as open", i);
        ADXF_Close(f); bad_n = 0;
        f = ADXF_OpenAfs(0, i); if (ADXF_ReadNw(f, sct(i), mem) != sct(i) || wait_read(f) != ADXF_STAT_READEND || !whole(i, mem)) BAD("entry %d after a failure", i); ADXF_Close(f);
        bad_lba = lba_of[i]; bad_n = 2; f = ADXF_DcOpenAfsSoft(0, i);                 /* music: the open fails, the first try reads the header again and fails, the second is good */
        int k = 0, got; while ((got = ADXF_DcReadTry(f, sct(i), mem, k)) < 0 && k < 5) k++;
        if (got != sct(i) || k != 1 || !whole(i, mem)) BAD("entry %d as music: %d after %d failed tries", i, got, k); 
        ADXF_Close(f); bad_n = 0;
        f = ADXF_OpenAfs(0, i); if (ADXF_DcReadSync(f, sct(i), mem) != sct(i) || !whole(i, mem)) BAD("entry %d read by the platform", i); ADXF_Close(f);
    }
}
int main(int c, char **v) {
    long z; if (c < 3) return 2; listed = atoi(v[2]); srand(7); k_self = calloc(1, sizeof *k_self);
    disc = slurp(v[1], listed ? "ONEPS2.AFS" : "PLAIN.AFS", &z); disc_n = (uint32_t)z; n_ent = (int)rd(disc + 4);
    mem = mmap(NULL, 9 * NB, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0); if (mem == MAP_FAILED) return 2;
    int nk = 0, nr = 0;
    for (int i = 0; i < n_ent; i++) { char p[32]; snprintf(p, sizeof p, "ref_%d.bin", i); ref[i] = slurp(v[1], p, &len[i]); lba_of[i] = BASE + rd(disc + 8 + 8 * i) / 2048;
        raw[i] = memcmp(disc + rd(disc + 8 + 8 * i), "DCZ", 3) != 0; known[i] = listed && !(len[i] % 32); nk += known[i]; nr += raw[i] && known[i]; }
    if (ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0)) { puts("FAIL partition"); return 1; }
    if (listed && (nk < 3 || !nr || nk == n_ent)) BAD("the archive does not cover listed, stored and unlisted entries");
    for (slow_us = 50; slow_us <= 800; slow_us *= 4) { as_the_game(); parts(); given_up(); many(); unreadable(); }
    printf("adxf_async_host: %d entries, %d sizes listed (%d of them stored), %u reads, open waits %u: %s\n", n_ent, nk, nr, (unsigned)adxf_stats.reads, (unsigned)adxf_stats.open_waits, fails ? "FAIL" : "ok");
    return fails != 0;
}
