/* VMU/mcserv test ELF (KOS): drives the REAL src/platform/dc_rpc_mc.c through mcserv RPCs laid out exactly like
 * the game's libmc (send/recv/scratch structures, head/tail write split, GetDir count-then-fetch), on the VMU that
 * flycast emulates. Multi-phase: the phase number lives on the VMU itself (root file /VMUTEST written through
 * mcserv), so tests/vmu/run_dc.sh restarts the emulator between phases with the same --system directory.
 *   phase 1  fresh VMU: GetInfo semantics, LCD emblem draw cost, 7 new saves (SYS, DAT0-5), timings
 *   phase 2  restart: cold loads + verify, overwrite DAT0, delete DAT3, then an overwrite of DAT1 that the runner
 *            kills mid-write (serial "VMU: wblk")
 *   phase 3  restart: DAT1 must be the OLD data, the rest as expected; leaks reclaimed by the next save
 *   phase 4  restart: bit rot in DAT2 + other games' files fill the VMU: damaged-data report, full-card refusal,
 *            previous data intact
 *   phase 5  restart: cleanup, recovery save of DAT2, format (game files only), done
 *   NOVMU=1 build/run (no memory card in Controller A): every call on both ports reports no card.
 * -DNO_DEFER builds the variant without deferred completion (blocking I/O fallback). */
#include <kos.h>
#include <dc/maple.h>
#include <dc/maple/vmu.h>
#include <dc/vmufs.h>
#include <arch/timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_sifrpc.h"
#include "vmu/vmu_card.h"   /* capacity budgets, the game's icon.sys (mcc_isys_template) */

extern int dc_vmu_trace_writes;
void dc_rpc_mc_stats(void);

static int fails;
#define FULLFREE (2 * MCC_SLOT_BLOCKS - 1)   /* phase 4: VMU free blocks left by the other games' files */
#define CHECK(c) do { if (!(c)) { fails++; printf("VMUTEST: FAIL line %d: %s\n", __LINE__, #c); } } while (0)

/* ---------------- SIF RPC stand-ins (dc_sifrpc.c is not linked) */
static dc_rpc_fn *mcfn;
void dc_sifrpc_register(uint32_t id, dc_rpc_fn *fn, const char *name) { (void)name; if (id == 0x80000400u) mcfn = fn; }
#ifndef NO_DEFER
static volatile int deferred, done;
uint32_t dc_sifrpc_defer(void) { deferred = 1; return 0x1234; }
void dc_sifrpc_complete(uint32_t token) { (void)token; done = 1; }
#endif

static uint8_t sendA[0x30] __attribute__((aligned(64)));    /* libmc 0x8B0180 */
static uint8_t sendB[0x414] __attribute__((aligned(64)));   /* libmc 0x8B01B0 */
static uint8_t recvb[16] __attribute__((aligned(64)));      /* libmc 0x8B16C0 */
static uint8_t scratch[0xC0] __attribute__((aligned(64)));  /* libmc 0x8B0600 */
static char olddir[0x400];                                  /* libmc 0x8B06C0 */

static uint32_t U(const void *p) { return (uint32_t)(uintptr_t)p; }
static void W(uint8_t *s, int o, uint32_t v) { memcpy(s + o, &v, 4); }
static int32_t R(const uint8_t *s, int o) { int32_t v; memcpy(&v, s + o, 4); return v; }

static uint64_t io_us, waited_ms_total;
static int call(uint32_t fno, uint8_t *send, uint32_t ssize) {
    uint64_t t0 = timer_us_gettime64();
    W(recvb, 0, 0xDEADBEEF);
#ifndef NO_DEFER
    deferred = 0; done = 0;
#endif
    mcfn(fno, send, ssize, recvb, 4);
#ifndef NO_DEFER
    if (deferred) {   /* the game thread is free here: it keeps rendering while sceMcSync(1) reports "running" */
        while (!done) thd_sleep(2);
        waited_ms_total += (timer_us_gettime64() - t0) / 1000;
    }
#endif
    io_us += timer_us_gettime64() - t0;
    return R(recvb, 0);
}
static int mc_getinfo(int port, int *type, int *freec, int *fmt) {
    memset(scratch, 0x77, sizeof scratch);   /* stale bytes, as after earlier calls */
    W(sendA, 4, (uint32_t)port); W(sendA, 8, 0); W(sendA, 0x1C, U(scratch));
    int rc = call(1, sendA, 0x30);
    *type = R(scratch, 0); *freec = R(scratch, 4); *fmt = R(scratch, 0x90);
    return rc;
}
static int path_call(uint32_t fno, int port, const char *name, uint32_t w8, uint32_t wC, uint32_t w10) {
    W(sendB, 0, (uint32_t)port); W(sendB, 4, 0); W(sendB, 8, w8); W(sendB, 0xC, wC); W(sendB, 0x10, w10);
    strncpy((char *)sendB + 0x14, name, 0x3FF); sendB[0x413] = 0;
    return call(fno, sendB, 0x414);
}
static int mc_open(int port, const char *n, uint32_t fl) { return path_call(2, port, n, fl, 0, 0); }
static int mc_mkdir(int port, const char *n) { return mc_open(port, n, 0x40); }
static int mc_chdir(int port, const char *n) { return path_call(0xC, port, n, 0, 0, U(olddir)); }
static int mc_delete(int port, const char *n) { return path_call(0xF, port, n, 0, 0, 0); }
static int mc_getdir(int port, const char *n, uint32_t mode, int32_t maxent, uint8_t *tab) { return path_call(0xD, port, n, mode, (uint32_t)maxent, U(tab)); }
static int mc_close(int fd) { W(sendA, 0, (uint32_t)fd); return call(3, sendA, 0x30); }
static int mc_format(int port) { W(sendA, 4, (uint32_t)port); W(sendA, 8, 0); return call(0x10, sendA, 0x30); }
static int mc_read(int fd, void *dst, uint32_t n) {
    /* stale head/tail lengths in the scratch: the server must clear them, or the end function would copy garbage */
    memset(scratch, 0x55, sizeof scratch);
    W(sendA, 0, (uint32_t)fd); W(sendA, 0xC, n); W(sendA, 0x18, U(dst)); W(sendA, 0x1C, U(scratch));
    int rc = call(5, sendA, 0x30);
    CHECK(R(scratch, 0) == 0 && R(scratch, 4) == 0);
    return rc;
}
static int mc_write(int fd, const uint8_t *src, uint32_t n) {   /* libmc 0x68C148 head/tail split */
    uint32_t head, p = U(src);
    W(sendA, 0, (uint32_t)fd);
    if (n <= 16) { head = n; W(sendA, 0xC, 0); W(sendA, 0x18, 0); }
    else { head = ((p - 1) & ~15u) - (p - 16); W(sendA, 0x18, p + head); W(sendA, 0xC, n - head); }
    W(sendA, 0x14, head);
    memcpy(sendA + 0x20, src, head);
    return call(6, sendA, 0x30);
}

/* ---------------- game-shaped data */
#define DATSZ 0x5490
#define ICOSZ 61888
#define SYSSZ 0x10
static uint8_t databuf[DATSZ] __attribute__((aligned(32))), cmpbuf[DATSZ + 64] __attribute__((aligned(32)));
static uint8_t icobuf[ICOSZ], isys[964];
static void make_data(uint8_t *p, size_t n, unsigned seed, int random) {
    uint32_t x = seed * 2654435761u + 1;
    memset(p, 0, n);
    for (size_t i = 0; i < n; i++) {
        x = x * 1103515245u + 12345u;
        if (random) p[i] = (uint8_t)(x >> 16);
        else if (i < 2048) p[i] = (uint8_t)((i % 97 == 0) ? (x >> 16) : (i < 512 ? i * seed : 0));
        else if ((i & 63) < 6) p[i] = (uint8_t)(x >> 24);
    }
}
static const char *dname(int slot, char *b) { if (slot == 6) strcpy(b, "BASLUS-21846SYS"); else sprintf(b, "BASLUS-21846DAT%d", slot); return b; }
static uint32_t dsize(int slot) { return slot == 6 ? SYSSZ : DATSZ; }

static int put(int port, const char *n, uint32_t fl, const uint8_t *d, uint32_t len) {
    int fd = mc_open(port, n, fl), rc;
    if (fd < 0) return fd;
    rc = mc_write(fd, d, len);
    if (rc != (int)len) { mc_close(fd); return rc < 0 ? rc : -99; }
    return mc_close(fd);
}
static int save_new(int port, int slot, unsigned seed, int random) {
    char dn[32], path[40]; int rc, t, f, fm;
    dname(slot, dn); sprintf(path, "/%s", dn);
    make_data(databuf, dsize(slot), seed, random);
    if ((rc = mc_getinfo(port, &t, &f, &fm)) < 0) return rc;
    if (f < 88) return -90;   /* the game's own pre-save check (0x4F7960) */
    if ((rc = mc_mkdir(port, path))) return rc;
    if ((rc = mc_chdir(port, path))) return rc;
    if ((rc = put(port, dn, 0x202, databuf, dsize(slot)))) return rc;
    memset(icobuf, 0x3C, ICOSZ);
    if ((rc = put(port, "vew.ico", 0x202, icobuf, ICOSZ))) return rc;
    mcc_isys_template(dn, isys);   /* the bytes the game writes */
    return put(port, "icon.sys", 0x202, isys, 964);
}
static int save_over(int port, int slot, unsigned seed, int random) {
    char dn[32], path[40]; int rc, t, f, fm;
    dname(slot, dn); sprintf(path, "/%s", dn);
    make_data(databuf, dsize(slot), seed, random);
    if ((rc = mc_getinfo(port, &t, &f, &fm)) < 0) return rc;
    if ((rc = mc_chdir(port, path))) return rc;
    if ((rc = mc_delete(port, "icon.sys"))) return rc;
    if ((rc = put(port, dn, 0x2, databuf, dsize(slot)))) return rc;
    mcc_isys_template(dn, isys);
    return put(port, "icon.sys", 0x202, isys, 964);
}
/* 0 = data matches seed, 1 = damaged (icon.sys missing/size), 2 = no save, 3 = other data, <0 = error */
static int load(int port, int slot, unsigned seed, int random) {
    static uint8_t tab[64 * 10] __attribute__((aligned(64)));
    char dn[32], path[40]; int rc, t, f, fm, n, fd;
    dname(slot, dn); sprintf(path, "/%s", dn);
    if ((rc = mc_getinfo(port, &t, &f, &fm)) < 0) return rc;
    if ((n = mc_getdir(port, path, 0, -1, tab)) < 0) return n;
    if (!n) return 2;
    if ((rc = mc_chdir(port, path))) return rc;
    if ((n = mc_getdir(port, "icon.sys", 0, -1, tab)) < 0) return n;
    if (n != 1) return 1;
    if ((n = mc_getdir(port, "icon.sys", 0, 10, tab)) != 1 || R(tab, 0x10) != 964) return 1;
    if ((fd = mc_open(port, dn, 1)) < 0) return fd;
    memset(cmpbuf, 0xA5, sizeof cmpbuf);
    rc = mc_read(fd, cmpbuf + 3, dsize(slot));   /* unaligned destination, like the game's heap buffers can be */
    mc_close(fd);
    if (rc != (int)dsize(slot)) return -98;
    make_data(databuf, dsize(slot), seed, random);
    return memcmp(cmpbuf + 3, databuf, dsize(slot)) ? 3 : 0;
}
static int get_phase(void) {
    int fd = mc_open(0, "/VMUTEST", 1), ph = 1; uint8_t b[4] __attribute__((aligned(4)));
    if (fd < 0) return 1;
    if (mc_read(fd, b, 4) == 4) memcpy(&ph, b, 4);
    mc_close(fd);
    return ph;
}
static void set_phase(int ph) {
    uint8_t b[4]; memcpy(b, &ph, 4);
    CHECK(put(0, "/VMUTEST", 0x202, b, 4) == 0);
    W(sendA, 0, 0);
    { int fd = mc_open(0, "/VMUTEST", 1); W(sendA, 0, (uint32_t)fd); CHECK(call(0xA, sendA, 0x30) == 0); mc_close(fd); }   /* Flush */
}

/* raw VMU helpers (only before the first mcserv call of a phase: the backend caches the filesystem) */
static maple_device_t *vmu0(void) {
    for (int p = 0; p < 4; p++) for (int u = 1; u < 3; u++) { maple_device_t *d = maple_enum_dev(p, u); if (d && (d->info.functions & MAPLE_FUNC_MEMCARD)) return d; }
    return 0;
}

static uint64_t ms(void) { return timer_ms_gettime64(); }
#define TIMED(label, expr) do { uint64_t _t = ms(), _w0 = waited_ms_total; int _r = (expr); \
    printf("VMUTEST: %-28s rc %d  %4lu ms (game thread free %lu ms)\n", label, _r, (unsigned long)(ms() - _t), (unsigned long)(waited_ms_total - _w0)); last = _r; } while (0)

int main(int argc, char **argv) {
    int t, f, fm, rc, ph, last = 0;
    (void)argc; (void)argv;
    {   /* let Maple enumerate; flycast's libretro core attaches expansion devices a few frames after boot, so this
         * also sees a VMU arrive (hot-plug path of the adapter's attach callback is exercised by later phases) */
        uint64_t t0 = ms();
        while (ms() - t0 < 4000 && !vmu0()) thd_sleep(50);
        printf("VMUTEST: memory card %s after %lu ms\n", vmu0() ? "found" : "not found", (unsigned long)(ms() - t0));
    }
    for (int p = 0; p < 4; p++) for (int u = 0; u < 3; u++) {
        maple_device_t *d = maple_enum_dev(p, u);
        if (d) printf("VMUTEST: maple %c%d functions %08lx '%.30s'\n", 'A' + p, u, (unsigned long)d->info.functions, d->info.product_name);
    }
#ifdef NOVMU
    dc_rpc_mc_init();
    CHECK(mcfn != 0);
    rc = mc_getinfo(0, &t, &f, &fm);
    printf("VMUTEST: no-VMU getinfo %d type %d free %d fmt %d\n", rc, t, f, fm);
    CHECK(rc == -10 && t == 0 && f == 0 && fm == 0);
    CHECK(mc_open(0, "/BASLUS-21846DAT0/BASLUS-21846DAT0", 1) == -10);
    CHECK(mc_mkdir(0, "/BASLUS-21846DAT0") == -10);
    CHECK(save_new(0, 0, 1, 0) == -10);
    /* PS2 port 1 = Controller A, Expansion Socket 2: no card there either (run_dc.sh b1only: a VMU in B1 only is
     * never used, the game's messages name Controller A's sockets) */
    rc = mc_getinfo(1, &t, &f, &fm);
    printf("VMUTEST: no-VMU port 1 getinfo %d\n", rc);
    CHECK(rc == -10);
    goto out;
#endif
#ifdef HOTPLUG
    /* hot-plug: the runner pulls / re-inserts the VMU when it sees the PULL / PLUG lines (frontend
     * --opt-on-serial), and pulls it once more at the 10th block write of an overwrite */
    dc_rpc_mc_init();
    CHECK(mcfn != 0);
    rc = mc_getinfo(0, &t, &f, &fm); CHECK(rc == -1);
    rc = mc_getinfo(0, &t, &f, &fm); CHECK(rc == 0);
    if (fm && f < 2 * 88) { CHECK(mc_format(0) == 0); }   /* leftovers of an earlier run */
    rc = save_new(0, 0, 1, 0); if (rc == -4 || rc == -5) rc = save_over(0, 0, 1, 0);
    CHECK(rc == 0); CHECK(load(0, 0, 1, 0) == 0);
    for (int round = 1; round <= 2; round++) {
        uint64_t t0;
        if (round == 1) printf("VMUTEST: PULL1\n");
        else {   /* pulled during the overwrite: block writes fail, the commit fails, the previous save survives */
            printf("VMUTEST: overwrite with pull at block write 10\n");
            dc_vmu_trace_writes = 1;
            rc = save_over(0, 0, 2, 1);
            dc_vmu_trace_writes = 0;
            printf("VMUTEST: overwrite during pull -> %d\n", rc);
            CHECK(rc < 0);
        }
        t0 = ms();
        while ((rc = mc_getinfo(0, &t, &f, &fm)) != -10 && ms() - t0 < 5000) thd_sleep(20);
        printf("VMUTEST: pull %d seen after %lu ms (getinfo %d)\n", round, (unsigned long)(ms() - t0), rc);
        CHECK(rc == -10);
        CHECK(mc_open(0, "/BASLUS-21846DAT0/BASLUS-21846DAT0", 1) == -10);
        CHECK(save_over(0, 0, 9, 0) == -10);
        printf("VMUTEST: PLUG%d\n", round);
        t0 = ms();
        while ((rc = mc_getinfo(0, &t, &f, &fm)) == -10 && ms() - t0 < 5000) thd_sleep(20);
        printf("VMUTEST: plug %d seen after %lu ms (getinfo %d, then %d)\n", round, (unsigned long)(ms() - t0), rc, mc_getinfo(0, &t, &f, &fm));
        CHECK(rc == -1);   /* libmc: card changed since the last call */
        rc = load(0, 0, 1, 0);
        printf("VMUTEST: after re-insert: DAT0 load %d (0 = previous save)\n", rc);
        CHECK(rc == 0);
    }
    TIMED("overwrite after re-insert", save_over(0, 0, 3, 1)); CHECK(last == 0);
    CHECK(load(0, 0, 3, 1) == 0);
    CHECK(mc_format(0) == 0);
    goto out;
#endif
    ph = 1;
    {   /* phase 4/5 setup needs raw VMU access before the backend mounts: peek the phase file through vmufs */
        /* the phase itself is read through mcserv below; the raw setup for phases 4/5 is decided by marker files
         * the previous phase left, and done before the backend starts (it caches the filesystem) */
        maple_device_t *d = vmu0(); void *buf = 0; int sz = 0;
        if (d && vmufs_read(d, "VMUTEST_P4", &buf, &sz) == 0) {   /* entering phase 4 */
            vmu_dir_t *dir = 0; int cnt = 0, k = 0; static uint8_t junk[512 * 20];
            free(buf); vmufs_delete(d, "VMUTEST_P4");
            if (vmufs_readdir(d, &dir, &cnt) == 0) {
                for (int i = 0; i < cnt; i++) if (!strncmp(dir[i].filename, "SONICULDAT2", 11)) {
                    uint8_t blk[512]; uint16_t fat[256]; vmu_root_t root;
                    int b = dir[i].firstblk;
                    vmufs_root_read(d, &root); vmufs_fat_read(d, &root, fat);
                    b = fat[b];   /* second block: container bytes */
                    vmu_block_read(d, (uint16_t)b, blk); blk[300] ^= 0x40; vmu_block_write(d, (uint16_t)b, blk);
                    printf("VMUTEST: corrupted %.12s block %d\n", dir[i].filename, b);
                }
                free(dir);
            }
            memset(junk, 0xE5, sizeof junk);
            /* one block short of the game's DAT threshold (2 x MCC_SLOT_BLOCKS: a new slot + the rewrite reserve) */
            while (vmufs_free_blocks(d) > FULLFREE) {
                char n[24]; sprintf(n, "OTHERGAME%03d", (k++) % 1000);
                if (vmufs_write(d, n, junk, vmufs_free_blocks(d) - FULLFREE >= 20 ? 512 * 20 : 512 * (vmufs_free_blocks(d) - FULLFREE), VMUFS_OVERWRITE) < 0) break;
            }
            printf("VMUTEST: other games' files: %d, VMU free blocks now %d\n", k, vmufs_free_blocks(d));
        }
        if (d && vmufs_read(d, "VMUTEST_P5", &buf, &sz) == 0) {   /* entering phase 5: remove the other files */
            vmu_dir_t *dir = 0; int cnt = 0;
            free(buf); vmufs_delete(d, "VMUTEST_P5");
            if (vmufs_readdir(d, &dir, &cnt) == 0) {
                for (int i = 0; i < cnt; i++) if (!strncmp(dir[i].filename, "OTHERGAME", 9)) { char n[13]; memcpy(n, dir[i].filename, 12); n[12] = 0; vmufs_delete(d, n); }
                free(dir);
            }
            printf("VMUTEST: other games' files removed, VMU free blocks %d\n", vmufs_free_blocks(d));
        }
    }
    dc_rpc_mc_init();
    CHECK(mcfn != 0);
    TIMED("getinfo (mount)", mc_getinfo(0, &t, &f, &fm));
    printf("VMUTEST: first getinfo %d type %d free %d fmt %d\n", last, t, f, fm);
    CHECK(last == -1 && t == 2 && fm == 1);   /* new card after boot, like libmc */
    rc = mc_getinfo(0, &t, &f, &fm); CHECK(rc == 0);
    rc = mc_getinfo(1, &t, &f, &fm);
    printf("VMUTEST: port 1 getinfo %d\n", rc);
    if (rc == -1) {   /* a second VMU (run_dc.sh two): PS2 port 1 = the second memory card, independent of port 0 */
        int r2;
        CHECK(mc_getinfo(1, &t, &f, &fm) == 0);
        r2 = load(1, 0, 700, 0);
        if (r2 == 2) { TIMED("port 1: save new DAT0", save_new(1, 0, 700, 0)); CHECK(last == 0); r2 = load(1, 0, 700, 0); }
        printf("VMUTEST: port 1 DAT0 load %d, port 0 DAT0 load %d\n", r2, load(0, 0, 700, 0));
        CHECK(r2 == 0);
        CHECK(load(0, 0, 700, 0) != 0);   /* port 0 never sees port 1's save */
    }
    mc_getinfo(0, &t, &f, &fm);   /* refresh port 0 free space for the phase checks */
    ph = get_phase();
    printf("VMUTEST: PHASE %d\n", ph);
    switch (ph) {
    case 1:
        {   /* VMU LCD cost. The adapter drew the build-time emblem at the first getinfo ("VMU: lcd A1 card" line: the
             * call's own time); here one more draw end to end: queue + completion of its Maple frame (the device
             * frame lock is free again once the VMU answered) */
            extern const uint8_t dc_vmu_lcd_bmp[192];
            maple_device_t *d = maple_enum_dev(0, 1);
            if (d && (d->info.functions & MAPLE_FUNC_LCD)) {
                uint64_t t0 = timer_us_gettime64(), t1, t2; int r = vmu_draw_lcd_rotated(d, dc_vmu_lcd_bmp);
                t1 = timer_us_gettime64();
                maple_frame_lock(&d->frame);                  /* waits until the LCD frame was answered */
                d->frame.state = MAPLE_FRAME_VACANT;          /* release unsent (maple_frame_unlock asserts RESPONDED) */
                t2 = timer_us_gettime64();
                printf("VMUTEST: lcd draw -> %d, queued in %lu us, frame done after %lu us\n", r,
                       (unsigned long)(t1 - t0), (unsigned long)(t2 - t0));
                CHECK(r == 0);
            }
        }
        for (int s = 6; s >= 0; s--) {
            char lb[40]; sprintf(lb, "save new %s", s == 6 ? "SYS" : (char[]){ 'D', 'A', 'T', (char)('0' + s), 0 });
            TIMED(lb, save_new(0, s, 100 + s, 0)); CHECK(last == 0);
        }
        for (int s = 0; s < 7; s++) CHECK(load(0, s, 100 + s, 0) == 0);
        rc = mc_getinfo(0, &t, &f, &fm);
        printf("VMUTEST: after 7 saves: free clusters %d\n", f);
        {
            uint8_t tab[64 * 4] __attribute__((aligned(64))); int n0 = mc_getdir(0, "/*", 0, -1, tab), a = mc_getdir(0, "/*", 0, 4, tab), b = mc_getdir(0, "/*", 1, 4, tab);
            printf("VMUTEST: root entries %d (%d + %d)\n", n0, a, b);
            CHECK(n0 == 7 && a == 4 && b == 3);   /* 7 directories (the /VMUTEST root file comes later) */
        }
        set_phase(2);
        break;
    case 2:
        for (int s = 0; s < 7; s++) { char lb[40]; sprintf(lb, "cold load slot %d", s); TIMED(lb, load(0, s, 100 + s, 0)); CHECK(last == 0); }
        TIMED("overwrite DAT0", save_over(0, 0, 200, 0)); CHECK(last == 0);
        CHECK(load(0, 0, 200, 0) == 0);
        {   /* delete DAT3 like func_004F83D0: icon.sys, every file, then the directory */
            uint8_t tab[64 * 10] __attribute__((aligned(64))); int n; uint64_t t0 = ms();
            CHECK(mc_chdir(0, "/BASLUS-21846DAT3") == 0);
            CHECK(mc_delete(0, "icon.sys") == 0);
            n = mc_getdir(0, "*", 0, 10, tab);
            for (int i = 0; i < n; i++) { const char *nm = (char *)tab + i * 64 + 0x20; if (strcmp(nm, ".") && strcmp(nm, "..")) CHECK(mc_delete(0, nm) == 0); }
            CHECK(mc_chdir(0, "/") == 0);
            CHECK(mc_delete(0, "/BASLUS-21846DAT3") == 0);
            printf("VMUTEST: delete DAT3 %lu ms\n", (unsigned long)(ms() - t0));
        }
        CHECK(load(0, 3, 103, 0) == 2);
        set_phase(3);
        dc_rpc_mc_stats();
        printf("VMUTEST: KILLPOINT overwrite DAT1 starts\n");
        dc_vmu_trace_writes = 1;
        rc = save_over(0, 1, 300, 1);   /* incompressible: many data blocks before the commit point */
        dc_vmu_trace_writes = 0;
        printf("VMUTEST: PHASE2 NOT KILLED (overwrite rc %d)\n", rc);
        break;
    case 3:
        /* killed before the directory-block commit: the previous save; after it: the new one; never neither */
        rc = load(0, 1, 101, 0);
        if (rc != 0 && load(0, 1, 300, 1) == 0) rc = 100;
        printf("VMUTEST: after kill: DAT1 = %s (load %d)\n", rc == 0 ? "OLD" : rc == 100 ? "NEW" : "LOST", rc);
        CHECK(rc == 0 || rc == 100);
        CHECK(load(0, 0, 200, 0) == 0);
        CHECK(load(0, 3, 103, 0) == 2);
        for (int s = 2; s < 7; s++) if (s != 3) CHECK(load(0, s, 100 + s, 0) == 0);
        rc = mc_getinfo(0, &t, &f, &fm);
        printf("VMUTEST: free clusters before next save %d\n", f);
        TIMED("overwrite DAT1 (incompressible)", save_over(0, 1, 301, 1)); CHECK(last == 0);
        CHECK(load(0, 1, 301, 1) == 0);
        rc = mc_getinfo(0, &t, &f, &fm);
        printf("VMUTEST: free clusters after (leaks reclaimed) %d\n", f);
        set_phase(4);
        { maple_device_t *d = vmu0(); static uint8_t one[512]; CHECK(d && vmufs_write(d, "VMUTEST_P4", one, 512, 0) == 0); }
        break;
    case 4:
        rc = load(0, 2, 102, 0);
        printf("VMUTEST: DAT2 with bit rot: load %d (1 = damaged data report)\n", rc);
        CHECK(rc == 1);
        rc = mc_getinfo(0, &t, &f, &fm);
        printf("VMUTEST: full VMU: free clusters %d (game needs 88 for a new save)\n", f);
        CHECK(f < 88);
        CHECK(save_new(0, 3, 400, 0) == -90);
        TIMED("overwrite DAT4 on full VMU", save_over(0, 4, 401, 1));
        CHECK(last == -3);
        CHECK(load(0, 4, 104, 0) == 0);   /* previous save intact */
        set_phase(5);
        { maple_device_t *d = vmu0(); static uint8_t one[512]; CHECK(d && vmufs_write(d, "VMUTEST_P5", one, 512, 0) == 0); }
        break;
    case 5:
        CHECK(load(0, 4, 104, 0) == 0);
        {   /* recovery of the damaged DAT2 as the game's save path does it (files created again) */
            CHECK(mc_chdir(0, "/BASLUS-21846DAT2") == 0);
            make_data(databuf, DATSZ, 500, 0);
            CHECK(put(0, "BASLUS-21846DAT2", 0x202, databuf, DATSZ) == 0);
            CHECK(put(0, "vew.ico", 0x202, icobuf, ICOSZ) == 0);
            CHECK(put(0, "icon.sys", 0x202, isys, 964) == 0);
            CHECK(load(0, 2, 500, 0) == 0);
        }
        TIMED("format (game files only)", mc_format(0)); CHECK(last == 0);
        rc = mc_getdir(0, "/*", 0, -1, cmpbuf);
        CHECK(rc == 0);
        { maple_device_t *d = vmu0(); vmu_dir_t *dir = 0; int cnt = 0, ours = 0;
          if (d && vmufs_readdir(d, &dir, &cnt) == 0) { for (int i = 0; i < cnt; i++) ours += !strncmp(dir[i].filename, "SONICUL", 7); free(dir); }
          printf("VMUTEST: after format: game files on VMU %d, free blocks %d\n", ours, d ? vmufs_free_blocks(d) : -1); CHECK(ours == 0); }
        printf("VMUTEST: ALL PHASES DONE\n");
        break;
    default:
        printf("VMUTEST: unknown phase %d\n", ph); fails++;
    }
#if defined(NOVMU) || defined(HOTPLUG)
out:
#endif
    dc_rpc_mc_stats();
    printf("VMUTEST: mcserv i/o total %lu ms, game thread free %lu ms\n", (unsigned long)(io_us / 1000), (unsigned long)waited_ms_total);
    printf(fails ? "VMUTEST: RESULT %d FAILURES\n" : "VMUTEST: RESULT PASS\n", fails);
    printf("VMUTEST: EXIT\n");
    thd_sleep(200);
    return 0;
}
