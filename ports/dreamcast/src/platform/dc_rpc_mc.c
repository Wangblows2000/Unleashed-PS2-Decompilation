/* Native mcserv (IOP rpc 0x80000400) on Dreamcast VMUs. The unchanged EE libmc (0x68B7C0-0x68DB20) and the game's
 * CMemoryCard (0x4F9150..) stay the interface; this file decodes the RPCs and serves them from src/vmu (virtual PS2
 * card over a crash-safe VMU store, see src/vmu/vmu_card.h and docs/VMU.md).
 *
 * Send layouts, verified from the libmc disassembly (sceSifCallRpc sites; recv = 0x8B16C0, recv[0] = result):
 *   1 GetInfo   send 0x8B0180: +4 port +8 slot +0xC/+0x10/+0x14 want format/free/type, +0x1C scratch (0x8B0600);
 *               end func 0x68C388 copies scratch[0] type, [4] free clusters, [0x90] format to the caller.
 *   2 Open      send 0x8B01B0: +0 port +4 slot +8 flags (0x40 = Mkdir), name +0x14 (also used by 0xC-0xF, 0x12)
 *   3 Close / 0xA Flush: +0 fd.     4 Seek: +0 fd +0x10 offset +0x14 origin
 *   5 Read      +0 fd +0xC size +0x18 dst +0x1C scratch; end func 0x68BF80 copies scratch {u32 head_len, tail_len,
 *               head_dst, tail_dst, head[64] @0x10, tail[64] @0x50} into dst -> both lengths must be written as 0.
 *   6 Write     +0 fd +0x14 head len (bytes inline at +0x20) +0xC tail len +0x18 tail ptr
 *   0xC Chdir   +0x10 = buffer for the previous directory (end func 0x68C720 copies it out)
 *   0xD GetDir  +8 mode (0 first, else continue) +0xC maxent (signed; < 0 = count only, CMemoryCard 0x4F9CB0 calls
 *               with -1 first) +0x10 table (64-byte sceMcTblGetDir: size @0x10, attr @0x14, name @0x20)
 *   0xE SetFileInfo +8 flags (0x10 = rename: new name at table +0x20 = *(+0x10) + 0x20)   0xF Delete
 *   0x10 Format / 0x11 Unformat: send 0x8B0180 +4 port +8 slot     0x12 GetEntSpace   0xFE Init (+0x14/0x15/0x35)
 * Result codes: libmc's error translation (0x68D7B0) maps -10 -> ENODEV (game -120 "no card"), -3 -> ENOSPC (-90),
 * -1 -> 0x9003 (-150), -2 -> 0x2F (-140); CMemoryCard retries results below -2 up to 10 times.
 *
 * Devices: PS2 port p = the memory card in Controller A, Expansion Socket p+1 (A1, A2). Card sessions end on detach (maple
 * attach/detach callbacks) or when the card in that socket changes; the next GetInfo then reports -1 (new card), like libmc.
 *
 * Asynchronous completion: VMU block reads take one vblank, writes five (KOS queues Maple frames per vblank), so a
 * save commit takes ~1-4 s. Calls served from RAM complete inline. Calls that need the VMU run on a worker thread
 * when dc_sifrpc provides dc_sifrpc_defer/dc_sifrpc_complete (weak: the libmc end function then runs when the
 * worker finishes, and sceMcSync(1) keeps reporting "running" so the game keeps drawing); without them they run
 * inline (blocking, still correct). */
#include "dc_sifrpc.h"
#include <kos.h>
#include "dc_stackguard.h"   /* dc_thd_create: guarded VMU worker stack */
#include <dc/maple.h>
#include <dc/maple/vmu.h>
#include <arch/timer.h>
#include <arch/rtc.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* The backend is portable C in src/vmu (host-tested: tests/vmu/run_host.sh); built here as one unit so the main
 * Makefile's src/platform glob picks it up without a new rule. */
#include "../vmu/vmu_util.c"
#include "../vmu/vmu_fs.c"
#include "../vmu/vmu_card.c"

#define NPORT 2
#define IDLE_COMMIT_MS 3000

extern uint32_t dc_sifrpc_defer(void) __attribute__((weak));
extern void dc_sifrpc_complete(uint32_t token) __attribute__((weak));
/* src/mem/dc_vmem.c (weak: the tests/vmu ELFs link without it) */
extern void *dc_vm_anon_carve(uint32_t bytes) __attribute__((weak));
extern int dc_vm_anon_uncarve(void *p) __attribute__((weak));
extern int dc_vm_add_anon(uint32_t va, uint32_t size) __attribute__((weak));

typedef struct {
    mcc_t *card;             /* card_new(); port 0: at init, port 1: when its card first attaches (docs/MEMORY_FIT.md #8) */
    int mport, munit;        /* bound maple device, -1 none */
    uint32_t gen;            /* attach/detach generation the session belongs to */
    int fresh;               /* next GetInfo reports "new card" */
    int lcd_done;
    uint32_t lcd_commits;    /* commits of this card when the LCD was last drawn (redrawn after each save) */
} port_t;
static port_t P[NPORT];
/* The cards' state (22 KiB each) is used by memory card calls only: it lies in a pageable page of its own (dc_vmem ANON, thread
 * context: the game's calls and the worker), which takes a frame at a save or load and leaves it like any unused page. busy[p]:
 * a call has used card p since the worker last found nothing to write: the 500 ms check touches the page only then.
 * 0x52000000: after the IOP's blocks (src/aica/iop_env.c SYSMEM_END). No ANON pool (test ELFs): KOS heap. */
#define CARD_VA 0x52000000u
_Static_assert(NPORT * ((sizeof(mcc_t) + 31) & ~31u) <= 0x10000u, "the cards' page");
static uint8_t busy[NPORT];
static mcc_t *card_new(int p) {
    static int8_t anon;
    if (!anon) anon = dc_vm_add_anon && dc_vm_add_anon(CARD_VA, 0x10000u) >= 0 ? 1 : -1;
    return anon > 0 ? (mcc_t *)(uintptr_t)(CARD_VA + (uint32_t)p * ((sizeof(mcc_t) + 31) & ~31u)) : malloc(sizeof(mcc_t));
}
static volatile uint32_t maple_gen[4][3];   /* per Maple slot, bumped by memory-card attach/detach (IRQ context) */
static mutex_t lock = MUTEX_INITIALIZER;
static semaphore_t work;

typedef struct {
    uint32_t fno, token, recv;
    uint32_t w[8];           /* send words +0..+0x1C */
    char name[0x400];
    uint8_t head[16];
    uint64_t t0;
} job_t;
static job_t queue[2];
static volatile int qhead, qtail;

/* statistics (VMU: lines + docs/VMU.md) */
static uint32_t st_calls, st_deferred, st_sync_io;
static uint64_t st_io_us_max;

static void *ptr(uint32_t a) { return (void *)(uintptr_t)a; }
static uint32_t rd(const void *s, int o) { uint32_t v; memcpy(&v, (const char *)s + o, 4); return v; }
static void wr(void *s, int o, uint32_t v) { memcpy((char *)s + o, &v, 4); }

/* ---------------- block device: KOS VMU (one Maple frame per vblank) */
typedef struct { int port, unit; } bdev_t;
static bdev_t BD[NPORT];
static int b_read(void *ctx, int blk, uint8_t *buf) {
    bdev_t *b = ctx; maple_device_t *d = maple_enum_dev(b->port, b->unit);
    if (!d || !(d->info.functions & MAPLE_FUNC_MEMCARD)) return -1;
    for (int t = 0; t < 3; t++) if (vmu_block_read(d, (uint16_t)blk, buf) == MAPLE_EOK) return 0;
    return -1;
}
/* test hook (tests/vmu): when nonzero, each block write prints "VMU: wblk <n> blk <b>" with n counting from the
 * value set (1 = first write after enabling), so a test runner can stop the emulator at an exact write */
int dc_vmu_trace_writes;
static int b_write(void *ctx, int blk, const uint8_t *buf) {
    bdev_t *b = ctx; maple_device_t *d = maple_enum_dev(b->port, b->unit);
    if (!d || !(d->info.functions & MAPLE_FUNC_MEMCARD)) return -1;
    if (vmu_block_write(d, (uint16_t)blk, buf) != MAPLE_EOK) return -1;   /* KOS retries 4 times itself */
    if (dc_vmu_trace_writes) printf("VMU: wblk %d blk %d\n", dc_vmu_trace_writes++, blk);
    return 0;
}

static void rtc_bcd(uint8_t *t) {
    time_t s = rtc_unix_secs(); struct tm tm;
    int y, v[8];
    gmtime_r(&s, &tm);
    y = tm.tm_year + 1900;
    v[0] = y / 100; v[1] = y % 100; v[2] = tm.tm_mon + 1; v[3] = tm.tm_mday; v[4] = tm.tm_hour; v[5] = tm.tm_min;
    v[6] = tm.tm_sec; v[7] = (tm.tm_wday + 6) % 7;
    for (int i = 0; i < 8; i++) t[i] = (uint8_t)((v[i] / 10) << 4 | (v[i] % 10));
}

/* VMS file icon and VMU LCD emblem: generated at build time from the game's own memory-card icon (ICONS/ICON.ICO,
 * the PS2 save icon: Chip) by assets/tools/vmuicon/vmuicon.py -> build/vmu/vmuicon_gen.c (never tracked). */
extern const uint16_t dc_vmu_icon_pal[16];   /* ARGB4444, entry 0 transparent */
extern const uint8_t dc_vmu_icon_bmp[512];   /* 32x32 4bpp, high nibble = left pixel */
extern const uint8_t dc_vmu_lcd_bmp[192];    /* 48x32 1bpp, MSB = left, first byte top-left, 4-byte aligned */

/* Draw the emblem on the LCD of the VMU bound to PS2 port p (if it has one). vmu_draw_lcd only queues one Maple
 * frame (sent at the next vblank, completion unlocks it); EAGAIN = the device frame is busy: retried 3 times. Runs on
 * the mcserv worker or a blocking call, never in IRQ context. Prints the call time (docs/VMU.md: LCD cost). */
static void lcd_show(int p, const char *why) {
    maple_device_t *d = maple_enum_dev(P[p].mport, P[p].munit);
    uint64_t t0; int rc = MAPLE_EINVALID, tries = 0;
    if (!d || !(d->info.functions & MAPLE_FUNC_LCD)) return;
    t0 = timer_us_gettime64();
    while (tries++ < 3 && (rc = vmu_draw_lcd_rotated(d, dc_vmu_lcd_bmp)) == MAPLE_EAGAIN) thd_sleep(2);
    printf("VMU: lcd %c%d %s -> %d, %lu us\n", 'A' + P[p].mport, P[p].munit, why, rc,
           (unsigned long)(timer_us_gettime64() - t0));
}
/* after any VMU I/O: redraw the LCD of a card that has committed a save since the last draw */
static void lcd_after_save(void) {
    for (int p = 0; p < NPORT; p++)
        if (P[p].card && P[p].mport >= 0 && P[p].lcd_done && P[p].card->commits != P[p].lcd_commits) {
            P[p].lcd_commits = P[p].card->commits;
            lcd_show(p, "save");
        }
}

static void maple_cb(maple_device_t *d, void *u) { (void)u; if (d && d->port < 4 && d->unit < 3) maple_gen[d->port][d->unit]++; }

/* PS2 port n = the memory card in Controller A, Expansion Socket n+1 (fixed, so the game's "slot 1/2" messages,
 * reworded at build time to "Controller A, Expansion Socket 1/2" by assets/tools/vmutext, name the right socket) */
static int nth_card(int n, int *mp, int *mu) {
    maple_device_t *d = n >= 0 && n < 2 ? maple_enum_dev(0, n + 1) : NULL;
    if (!d || !(d->info.functions & MAPLE_FUNC_MEMCARD)) return 0;
    *mp = 0; *mu = n + 1;
    return 1;
}

/* Scratch for the temporary buffers of one VMU call (commit image + LZ tables + read-back ~78 KiB for a DAT slot, load
 * image): two 64 KiB frames carved out of the ANON pool for the call only, like the IOP staging windows (src/aica/sndf.c).
 * In game the KOS heap has no 24 KiB holes left (b19 DAT save: "Out of memory ... diff 24576" -> close -> -3 = ENOSPC,
 * nothing written). No pool (or no room): vmu_card falls back to malloc. */
#define WORK_BYTES (128u << 10)
static uint32_t st_work_calls, st_work_fail, st_work_peak;
static void *work_get(uint32_t *len) {
    void *p = dc_vm_anon_carve ? dc_vm_anon_carve(WORK_BYTES) : NULL;
    st_work_calls++;
    if (!p) { st_work_fail++; return NULL; }
    *len = WORK_BYTES;
    return p;
}
static void work_release(void) {
    for (int p = 0; p < NPORT; p++) if (P[p].card) {
        void *w = mcc_work_end(P[p].card);
        if (P[p].card->work_peak > st_work_peak) st_work_peak = P[p].card->work_peak;
        if (w) dc_vm_anon_uncarve(w);
    }
}

static void card_init(int p, mcc_t *c) {
    mcc_init(c, b_read, b_write, &BD[p]);
    c->work_get = work_get;
    c->now_bcd = rtc_bcd;
    c->icon_pal = dc_vmu_icon_pal;
    c->icon_bmp = dc_vmu_icon_bmp;
    P[p].card = c;
}
/* Validate/refresh the session of PS2 port p. 0 = card present (session current), MC_NOCARD otherwise. */
static int session(int p) {
    port_t *s = &P[p]; int mp, mu; uint32_t g;
    if (!nth_card(p, &mp, &mu)) {
        if (s->mport >= 0) { mcc_reset(s->card); s->mport = -1; }
        s->fresh = 1;
        return MC_NOCARD;
    }
    if (!s->card) {   /* first card for this port: its state is allocated now and kept (not in IRQ context) */
        mcc_t *c = card_new(p);
        if (!c) return MC_NOCARD;
        card_init(p, c);
    }
    g = maple_gen[mp][mu];
    if (s->mport != mp || s->munit != mu || s->gen != g) {   /* other card or re-attached: a new session */
        mcc_reset(s->card);
        s->mport = mp; s->munit = mu; s->gen = g; s->fresh = 1; s->lcd_done = 0;
        BD[p].port = mp; BD[p].unit = mu;
    }
    return MC_OK;
}

/* ---------------- request execution (io = 0: RAM only, may return MC_WOULDBLOCK without side effects) */
#define FD_PORT(fd) ((int)(fd) / MC_MAXFD)
#define FD_LOCAL(fd) ((int)(fd) % MC_MAXFD)

static int exec(job_t *j, int io) {
    uint32_t fno = j->fno;
    int port, rc;
    mcc_t *c;
    if (fno == 3 || fno == 4 || fno == 5 || fno == 6 || fno == 0xA) {   /* fd based */
        uint32_t fd = j->w[0];
        if (fd >= NPORT * MC_MAXFD) return MC_DENIED;
        port = FD_PORT(fd);
        busy[port] = 1;
        rc = session(port); c = P[port].card;
        if (!c) return MC_NOCARD;   /* port never had a card: no fd can be open on it */
        if (rc || c->fd[FD_LOCAL(fd)].used == 2) {   /* card gone or replaced under an open file */
            if (c->fd[FD_LOCAL(fd)].used) c->fd[FD_LOCAL(fd)].used = 0;
            return MC_NOCARD;
        }
        switch (fno) {
        case 3: return mcc_close(c, io, FD_LOCAL(fd));
        case 0xA: return mcc_flush(c, io, FD_LOCAL(fd));
        case 4: return mcc_seek(c, FD_LOCAL(fd), (int32_t)j->w[4], (int)j->w[5]);
        case 5: {
            uint32_t *sc = ptr(j->w[7]);
            if (sc) { sc[0] = 0; sc[1] = 0; }   /* no head/tail fix-up for the end function: data goes straight to dst */
            return mcc_read(c, FD_LOCAL(fd), ptr(j->w[6]), j->w[3]);
        }
        default: {   /* 6 write: inline head then tail */
            uint32_t hn = j->w[5] > 16 ? 16 : j->w[5], tn = j->w[3];
            int a = 0, b = 0;
            if (hn && (a = mcc_write(c, FD_LOCAL(fd), j->head, hn)) < 0) return a;
            if (tn && (b = mcc_write(c, FD_LOCAL(fd), ptr(j->w[6]), tn)) < 0) return b;
            return a + b;
        }
        }
    }
    if (fno == 0x10 || fno == 0x11 || fno == 1) { port = (int)j->w[1]; if (j->w[2] != 0 || port < 0 || port >= NPORT) return MC_NOCARD; }
    else { port = (int)j->w[0]; if (j->w[1] != 0 || port < 0 || port >= NPORT) return MC_NOCARD; }
    busy[port] = 1;
    if (session(port)) {
        if (fno == 1) { uint32_t *sc = ptr(j->w[7]); if (sc) { sc[0] = 0; sc[1] = 0; sc[0x90 / 4] = 0; } }
        return MC_NOCARD;
    }
    c = P[port].card;
    switch (fno) {
    case 1: {
        int type = 0, fr = 0, fm = 0; uint32_t *sc = ptr(j->w[7]);
        rc = mcc_getinfo(c, io, &type, &fr, &fm);
        if (rc == MC_WOULDBLOCK) return rc;
        if (rc == MC_NOCARD) { type = fr = fm = 0; }
        if (sc) { sc[0] = (uint32_t)type; sc[1] = (uint32_t)fr; sc[0x90 / 4] = (uint32_t)fm; }
        if (rc == MC_OK || rc == MC_NOFORMAT) {
            if (P[port].fresh) { P[port].fresh = 0; if (rc == MC_OK) rc = MC_CHANGED; }
            if (!P[port].lcd_done && io) {   /* first card access of a session (boot check, card inserted) */
                lcd_show(port, "card");
                P[port].lcd_done = 1; P[port].lcd_commits = c->commits;
            }
        }
        return rc;
    }
    case 2: {
        int fd = mcc_open(c, io, j->name, j->w[2]);
        return fd < 0 || (j->w[2] & 0x40) ? fd : port * MC_MAXFD + fd;
    }
    case 0xC: {
        char old[MC_NAMELEN + 2];
        rc = mcc_chdir(c, io, j->name, old);
        if (rc == MC_OK && j->w[4]) strcpy(ptr(j->w[4]), old);
        return rc;
    }
    case 0xD: return mcc_getdir(c, io, j->name, j->w[2], (int32_t)j->w[3], ptr(j->w[4]));
    case 0xE:
        if (j->w[2] & 0x10) return mcc_rename(c, io, j->name, (const char *)ptr(j->w[4]) + 0x20);
        return MC_OK;   /* attributes / times: not kept on the VMU */
    case 0xF: return mcc_delete(c, io, j->name);
    case 0x10: return mcc_format(c, io);
    case 0x11: return mcc_unformat(c, io);
    case 0x12: return 32;   /* free directory entries (unused by the game) */
    default: {
        static uint32_t told;
        if (!(told & (1u << (fno & 31)))) { told |= 1u << (fno & 31); printf("VMU: mcserv fno 0x%lx not implemented (-> 0)\n", (unsigned long)fno); }
        return 0;
    }
    }
}

static const char *fname(uint32_t f) {
    switch (f) { case 1: return "getinfo"; case 2: return "open"; case 3: return "close"; case 5: return "read"; case 6: return "write";
    case 0xA: return "flush"; case 0xC: return "chdir"; case 0xD: return "getdir"; case 0xF: return "delete"; case 0x10: return "format"; }
    return "op";
}

static void finish(job_t *j, int rc, int io) {
    wr(ptr(j->recv), 0, (uint32_t)rc);
    if (io) {
        uint64_t us = timer_us_gettime64() - j->t0;
        if (us > st_io_us_max) st_io_us_max = us;
        printf("VMU: %s %s -> %d, %lu ms (VMU r/w blocks %lu/%lu)\n", fname(j->fno), j->fno == 2 || (j->fno >= 0xC && j->fno <= 0xF) ? j->name : "",
               rc, (unsigned long)(us / 1000), (unsigned long)P[0].card->vfs.nreads, (unsigned long)P[0].card->vfs.nwrites);
    }
}

static void *worker(void *a) {
    (void)a;
    for (;;) {
        int got = sem_wait_timed(&work, 500) == 0;
        mutex_lock(&lock);
        mcc_set_time_ms((uint32_t)timer_ms_gettime64());
        if (got && qhead != qtail) {
            job_t *j = &queue[qhead & 1];
            uint32_t token = j->token;
            int rc = exec(j, 1);
            work_release();
            finish(j, rc, 1);
            lcd_after_save();
            qhead++;
            mutex_unlock(&lock);
            dc_sifrpc_complete(token);
            continue;
        }
        for (int p = 0; p < NPORT; p++)   /* abandoned changes (no icon.sys close) reach the VMU after 3 s idle */
            if (busy[p] && (busy[p] = P[p].card && P[p].card->mounted && mcc_dirty(P[p].card)) && !session(p)) {
                int rc = mcc_idle_commit(P[p].card, 1, (uint32_t)timer_ms_gettime64(), IDLE_COMMIT_MS);
                work_release();
                if (rc) printf("VMU: idle commit port %d -> %d\n", p, rc);
                lcd_after_save();
            }
        mutex_unlock(&lock);
    }
    return 0;
}

static void mc_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    job_t j; int rc, locked;
    (void)ssize;
    st_calls++;
    if (fno == 0xFE) {   /* Init: libmc requires mcserv >= 0x20A, mcman >= 0x20E */
        wr(recv, 0, 0); if (rsize >= 12) { wr(recv, 4, 0x20C); wr(recv, 8, 0x210); }
        return;
    }
    if (fno == 0x14 || fno == 0x15 || fno == 0x35) { wr(recv, 0, fno == 0x35 ? 0x210 : 0); return; }
    j.fno = fno; j.recv = (uint32_t)(uintptr_t)recv; j.t0 = timer_us_gettime64();
    for (int i = 0; i < 8; i++) j.w[i] = rd(send, i * 4);
    if (fno == 6) memcpy(j.head, (const char *)send + 0x20, 16);
    if (fno == 2 || (fno >= 0xC && fno <= 0xF) || fno == 0x12) { memcpy(j.name, (const char *)send + 0x14, 0x3FF); j.name[0x3FF] = 0; }
    else j.name[0] = 0;
    if (dc_sifrpc_defer && dc_sifrpc_complete) {
        /* RAM-only calls (most of them: open/read/write/seek of a loaded directory) complete at once; calls that
         * need VMU I/O go to the worker unless the caller made a blocking RPC (token 0). Jobs never overtake each
         * other: the fast path only runs with an empty queue. */
        locked = qhead == qtail && mutex_trylock(&lock) == 0;
        if (locked) {
            if (qhead == qtail) {
                mcc_set_time_ms((uint32_t)timer_ms_gettime64());
                rc = exec(&j, 0);
                if (rc != MC_WOULDBLOCK) { finish(&j, rc, 0); mutex_unlock(&lock); return; }
            }
            mutex_unlock(&lock);
        }
        j.token = dc_sifrpc_defer();
        if (j.token) {   /* deferred: the worker owns the call; libmc's end function runs at dc_sifrpc_complete */
            st_deferred++;
            while (qtail - qhead >= 2) thd_sleep(1);   /* libmc keeps one call in flight; never overwrite a job */
            queue[qtail & 1] = j;
            qtail++;
            sem_signal(&work);
            return;
        }
    }
    /* no deferral support, or a blocking RPC: do the I/O now, after any queued job */
    while (qhead != qtail) thd_sleep(1);
    mutex_lock(&lock);
    mcc_set_time_ms((uint32_t)timer_ms_gettime64());
    rc = exec(&j, 0);
    if (rc == MC_WOULDBLOCK) { st_sync_io++; rc = exec(&j, 1); work_release(); finish(&j, rc, 1); lcd_after_save(); }
    else finish(&j, rc, 0);
    mutex_unlock(&lock);
}

void dc_rpc_mc_stats(void) {
    const mcc_t *c0 = P[0].card, *c1 = P[1].card;   /* c1 is NULL until port 1 sees a card */
    printf("VMU: mcserv calls %lu deferred %lu blocking-io %lu max io %lu ms commits %lu/%lu loads %lu/%lu work %lu (no pool %lu) peak %lu B\n",
           (unsigned long)st_calls, (unsigned long)st_deferred, (unsigned long)st_sync_io, (unsigned long)(st_io_us_max / 1000),
           (unsigned long)c0->commits, (unsigned long)(c1 ? c1->commits : 0), (unsigned long)c0->loads, (unsigned long)(c1 ? c1->loads : 0),
           (unsigned long)st_work_calls, (unsigned long)st_work_fail, (unsigned long)st_work_peak);
}

void dc_rpc_mc_init(void) {
    for (int p = 0; p < NPORT; p++) { P[p].card = 0; P[p].mport = -1; P[p].fresh = 1; }
    { mcc_t *c = card_new(0); if (!c) { printf("VMU: no memory for the card state\n"); return; } card_init(0, c); }
    sem_init(&work, 0);
    maple_attach_callback(MAPLE_FUNC_MEMCARD, maple_cb, 0);
    maple_detach_callback(MAPLE_FUNC_MEMCARD, maple_cb, 0);
    {   /* VMU jobs: vmu_fs frames of 512-byte blocks and 256-entry tables, a few deep: 16 KiB instead of the KOS default
         * 32 KiB, canary-guarded (docs/MEMORY_FIT.md 21, i14); joinable as before */
        static const kthread_attr_t at = { .create_detached = false, .stack_size = 16384, .prio = PRIO_DEFAULT, .label = "mcserv" };
        dc_thd_create(&at, worker, 0);
    }
    dc_sifrpc_register(0x80000400u, mc_rpc, "mcserv");
}
