/* Host test of src/platform/dc_rpc_mc.c: the cards' state in a pageable page (card_new, busy[]). Random mcserv calls of both ports
 * (saves, loads, deletes, listings, files left open or without icon.sys), cards pulled, put back and swapped, idle time between; the log of every
 * reply, VMU block access and clock goes to stdout and must equal that of the build with the state on the heap, looked at every
 * 500 ms (-DREF by tests/vmu/cardpage.sh). In the paged build the page is taken away (PROT_NONE) once the worker has had an idle tick with
 * nothing to write: a touch by a later tick is a fault. */
#define _GNU_SOURCE
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include MC_SRC
const uint16_t dc_vmu_icon_pal[16] = { 1, 2, 3 };
const uint8_t dc_vmu_icon_bmp[512] = { 4, 5 }, dc_vmu_lcd_bmp[192] = { 6 };
static uint64_t now = 1000;                       /* ms */
static uint32_t rs;
static uint32_t rnd(uint32_t n) { rs = rs * 1103515245u + 12345u; return (rs >> 8) % n; }
static uint32_t h32(const void *p, size_t n) { const uint8_t *b = p; uint32_t h = 2166136261u; while (n--) h = (h ^ *b++) * 16777619u; return h; }
#define LOG(...) printf(__VA_ARGS__)

static uint8_t vmu[3][256][512];                   /* three cards */
static int in[2] = { 0, 1 };                       /* the card in socket 1 / 2, -1 none */
static maple_device_t dev[2] = { { 0, 1, { MAPLE_FUNC_MEMCARD | MAPLE_FUNC_LCD } }, { 0, 2, { MAPLE_FUNC_MEMCARD } } };
static void (*cb_)(maple_device_t *, void *);
maple_device_t *maple_enum_dev(int p, int u) { return p == 0 && u >= 1 && u <= 2 && in[u - 1] >= 0 ? &dev[u - 1] : NULL; }
void maple_attach_callback(uint32_t f, void (*cb)(maple_device_t *, void *), void *u) { (void)f; (void)u; cb_ = cb; }
void maple_detach_callback(uint32_t f, void (*cb)(maple_device_t *, void *), void *u) { (void)f; (void)cb; (void)u; }
int vmu_block_read(maple_device_t *d, uint16_t b, uint8_t *buf) { now += 17; if (b > 255) abort(); memcpy(buf, vmu[in[d->unit - 1]][b], 512); return MAPLE_EOK; }
int vmu_block_write(maple_device_t *d, uint16_t b, const uint8_t *buf) {
    now += 83; if (b > 255) abort();
    memcpy(vmu[in[d->unit - 1]][b], buf, 512); LOG("w%d.%u@%lu %08x\n", d->unit, b, (unsigned long)now, h32(buf, 512)); return MAPLE_EOK;
}
int vmu_draw_lcd_rotated(maple_device_t *d, const void *b) { (void)b; LOG("lcd%d\n", d->unit); return MAPLE_EOK; }
int mutex_lock(mutex_t *m) { if (*m) abort(); *m = 1; return 0; }
int mutex_trylock(mutex_t *m) { if (*m) return -1; *m = 1; return 0; }
int mutex_unlock(mutex_t *m) { *m = 0; return 0; }
int sem_init(semaphore_t *s, int n) { *s = n; return 0; }
int sem_signal(semaphore_t *s) { ++*s; return 0; }
void thd_sleep(int ms) { now += (unsigned)ms; }
uint64_t timer_us_gettime64(void) { return now * 1000; }
uint64_t timer_ms_gettime64(void) { return now; }
long rtc_unix_secs(void) { return 1700000000L + (long)(now / 1000); }

static jmp_buf out; static int idle_left;
static void *(*wfn)(void *);
void dc_thd_create(const kthread_attr_t *a, void *(*fn)(void *), void *arg) { (void)a; (void)arg; wfn = fn; }
int sem_wait_timed(semaphore_t *s, int ms) {
    if (*s) { --*s; return 0; }
    if (!idle_left) longjmp(out, 1);
    idle_left--; now += (unsigned)ms; return -1;
}
static void run_worker(int idle) { idle_left = idle; if (!setjmp(out)) wfn(0); }

static dc_rpc_fn *fn_; static int def, comp;
void dc_sifrpc_register(uint32_t id, dc_rpc_fn *f, const char *n) { (void)id; (void)n; fn_ = f; }
uint32_t dc_sifrpc_defer(void) { return rnd(16) ? (def = 1, 77) : 0; }     /* 0: a blocking call */
void dc_sifrpc_complete(uint32_t t) { if (t != 77) abort(); comp = 1; }
static uint8_t *page; static long gone;
#ifndef REF
int dc_vm_add_anon(uint32_t va, uint32_t n) {
    page = mmap((void *)(uintptr_t)va, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    return page == MAP_FAILED ? -1 : 3;
}
#endif
static uint8_t sA[0x30], sB[0x414], rv[16], sc[0xC0], old_[0x400], tab[64 * 40], data[0x6000], buf[0x6000];
static uint32_t U(const void *p) { return (uint32_t)(uintptr_t)p; }
static void W(uint8_t *s, int o, uint32_t v) { memcpy(s + o, &v, 4); }
static int call(uint32_t f, uint8_t *s, uint32_t n) {
    int32_t r; def = comp = 0; W(rv, 0, 0xDEADBEEF);
    fn_(f, s, n, rv, 4);
    if (def) { run_worker(0); if (!comp) abort(); }
    memcpy(&r, rv, 4);
    LOG("%x>%d@%lu\n", f, r, (unsigned long)now);
    return r;
}
static int path(uint32_t f, int port, const char *n, uint32_t a, uint32_t b, uint32_t c) {
    memset(sB, 0, sizeof sB); W(sB, 0, (uint32_t)port); W(sB, 8, a); W(sB, 0xC, b); W(sB, 0x10, c); strcpy((char *)sB + 0x14, n);
    return call(f, sB, sizeof sB);
}
static int onfd(uint32_t f, int fd, uint32_t n, void *p) { memset(sA, 0, sizeof sA); W(sA, 0, (uint32_t)fd); W(sA, 0xC, n); W(sA, 0x18, U(p)); W(sA, 0x1C, U(sc)); return call(f, sA, sizeof sA); }
static void info(int port) { memset(sA, 0, sizeof sA); memset(sc, 7, sizeof sc); W(sA, 4, (uint32_t)port); W(sA, 0x1C, U(sc)); call(1, sA, sizeof sA); LOG("i %08x\n", h32(sc, sizeof sc)); }

int main(int c, char **v) {
    const long ops = c > 1 ? atol(v[1]) : 4000; rs = c > 2 ? (uint32_t)atol(v[2]) : 1;
    for (unsigned i = 0; i < sizeof data; i++) data[i] = i % 37 ? 0 : (uint8_t)rnd(256);
    dc_rpc_mc_init();
    cb_(&dev[0], 0); cb_(&dev[1], 0);
    for (int p = 0; p < 2; p++) for (int k = 0; k < 2; k++) { info(p); memset(sA, 0, sizeof sA); W(sA, 4, (uint32_t)p); call(0x10, sA, sizeof sA); }
    for (long o = 0; o < ops; o++) {
        const int p = rnd(3) == 0; char d[40], f[80];
        const int s = (int)rnd(4);
        if (s == 3) strcpy(d, "BASLUS-21846SYS"); else sprintf(d, "BASLUS-21846DAT%d", s);
        switch (rnd(9)) {
        case 0: info(p); break;
        case 1: case 2: {                                   /* save; now and then without its icon.sys, or left open */
            const uint32_t n = s == 3 ? 16 : 21648; int fd; const int cut = (int)rnd(4);
            info(p); path(2, p, d, 0x40, 0, 0);
            data[rnd(sizeof data)] = (uint8_t)rnd(256);
            sprintf(f, "/%s/%s", d, d); fd = path(2, p, f, 0x203, 0, 0);
            if (fd >= 0) { onfd(6, fd, n, data); if (cut != 1) onfd(3, fd, 0, 0); }
            if (cut > 1) { sprintf(f, "/%s/icon.sys", d); fd = path(2, p, f, 0x203, 0, 0); if (fd >= 0) { onfd(6, fd, 964, data + 5); onfd(3, fd, 0, 0); } }
            break; }
        case 3: case 4: {                                   /* load */
            sprintf(f, "/%s/%s", d, d); const int fd = path(2, p, f, 1, 0, 0);
            if (fd >= 0) { memset(buf, 0, sizeof buf); onfd(5, fd, s == 3 ? 16 : 21648, buf); LOG("r %08x\n", h32(buf, sizeof buf)); onfd(3, fd, 0, 0); }
            break; }
        case 5: memset(tab, 0, sizeof tab); sprintf(f, "/%s/*", d); path(0xD, p, f, 0, 20, U(tab)); LOG("d %08x\n", h32(tab, sizeof tab)); break;
        case 6: path(0xC, p, d, 0, 0, U(old_)); LOG("c %s\n", old_); break;
        case 7: if (!rnd(4)) { sprintf(f, "/%s/%s", d, d); path(0xF, p, f, 0, 0, 0); } else onfd(3, (int)rnd(6), 0, 0); break;
        case 8: {                                           /* a card pulled, put back or changed */
            const int q = (int)rnd(2); int n = -1;
            if (in[q] < 0 || rnd(2)) do n = (int)rnd(3); while (n == in[!q]);
            in[q] = n; cb_(&dev[q], 0); LOG("s%d %d\n", q, in[q]); break; }
        }
        if (!rnd(3)) {
            int live = 0;
            for (int i = 0; i < 2; i++) {                   /* (one writes, the next finds nothing: a commit in the second tick is looked at once more) */
                run_worker(1);
                for (int k = 0; k < 2; k++) live |= P[k].card && P[k].card->mounted && mcc_dirty(P[k].card);
            }
            if (!live && page) { mprotect(page, 0x10000, PROT_NONE); gone++; }
            run_worker(1 + (int)rnd(12));
            if (page) mprotect(page, 0x10000, PROT_READ | PROT_WRITE);
        }
    }
    LOG("end %08x %08x %08x\n", h32(vmu[0], sizeof vmu[0]), h32(vmu[1], sizeof vmu[1]), h32(vmu[2], sizeof vmu[2]));
    fprintf(stderr, "commits %u + %u, page away %ld times\n", P[0].card->commits, P[1].card ? P[1].card->commits : 0, gone);
    return 0;
}
