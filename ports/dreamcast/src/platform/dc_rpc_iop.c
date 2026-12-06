/* Native servers for the IOP system RPCs the EE kernel libraries call: FILEIO 0x80000001, IOP heap 0x80000003,
 * LOADFILE 0x80000006 (see dc_sifrpc.h). Client protocol verified from the original EE code (SLUS_218.46):
 *  FILEIO (open 0x65D770, close 0x65DA00, lseek 0x65DB78, read 0x65DDB8, write 0x65E028, getstat 0x65F358,
 *  init 0x65D270; fno 0=open 1=close 2=read 3=write 4=lseek 12=getstat 255=init). Every call sends
 *   +0 sema id (<0: async, -id), +4 EE ptr for the int result, +8 result size (4), then per-fno args:
 *   open +0xC flags +0x10 mode +0x14 path[1024]; close +0xC fd; read/write +0xC fd +0x10 buf +0x14 size;
 *   lseek +0xC fd +0x10 off +0x14 whence; getstat +0xC stat* +0x10 path.
 *  The reply buffer (recv, 4 bytes) must be non-zero = request accepted (client else returns -0xB). Completion
 *  on the IOP is a SIF command (0x80000011, handler 0x65CD38) that memcpy()s the result to +4 and calls
 *  iSignalSema(id) (async: only clears the client's pending table 0x77BF88). Server is synchronous, so
 *  complete() does exactly that inline; the client's WaitSema then returns at once. */
#include "dc_sifrpc.h"
#include "dc_disc.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

uint32_t ps2_syscall(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0);

#define W32(p) (*(volatile int32_t *)(uintptr_t)(p))
#define EE(p)  ((void *)(uintptr_t)(p))
enum { E_NOENT = 2, E_IO = 5, E_BADF = 9, E_MFILE = 24, E_NODEV = 19, E_ROFS = 30, E_INVAL = 22, E_NOSYS = 88 };

/* ---- completion (emulates the IOP's SIF completion command) ---- */
static void complete(const uint8_t *send, int32_t res) {
    int32_t id = W32(send);
    if (id >= 0) {
        W32(W32(send + 4)) = res;                 /* result size is always 4 */
        ps2_syscall(-0x43, (uint32_t)id, 0, 0, 0, 0);   /* iSignalSema */
    } else {                                      /* async: clear the pending entry (client table, 32 ints) */
        volatile int32_t *t = (volatile int32_t *)(uintptr_t)0x77BF88;
        for (int i = 0; i < 32; i++) if (t[i] == -id) { t[i] = -1; break; }
    }
}

/* ---- FILEIO ---- */
typedef struct { dc_disc_file f; uint32_t pos; uint8_t used; } fd_t;
static fd_t fds[8];
static uint8_t bounce[2048] __attribute__((aligned(32)));
static char npath[160];
static int nmiss;

/* "cdrom0:\PS2ROOT\DIR\FILE;1" -> "DIR\FILE" (disc root = PS2ROOT contents, see tools/make_gdi.py). 1 ok, 0 other device. */
static int norm(const char *s) {
    const char *c = s; size_t n = 0;
    while (*c && *c != ':' && c - s < 16) c++;
    if (*c == ':') {
        if (strncasecmp(s, "cdrom", 5) != 0) return 0;
        s = c + 1;
    }
    while (*s == '\\' || *s == '/') s++;
    if (!strncasecmp(s, "PS2ROOT", 7) && (s[7] == '\\' || s[7] == '/' || !s[7])) { s += 7; while (*s == '\\' || *s == '/') s++; }
    while (*s && *s != ';' && n < sizeof npath - 1) npath[n++] = *s++;
    npath[n] = 0;
    return 1;
}

static int do_read(fd_t *f, uint8_t *dst, uint32_t n) {
    uint32_t done = 0;
    if (f->pos >= f->f.size) return 0;
    if (n > f->f.size - f->pos) n = f->f.size - f->pos;
    if (f->pos & 2047) {                          /* head */
        uint32_t o = f->pos & 2047, c = 2048 - o;
        if (c > n) c = n;
        if (dc_disc_read(&f->f, f->pos >> 11, 1, bounce)) return -E_IO;
        memcpy(dst, bounce + o, c); done = c;
    }
    if ((n - done) >= 2048) {                     /* whole sectors straight into the EE buffer */
        uint32_t cnt = (n - done) >> 11;
        if (dc_disc_read(&f->f, (f->pos + done) >> 11, cnt, dst + done)) return -E_IO;
        done += cnt << 11;
    }
    if (done < n) {                               /* tail */
        if (dc_disc_read(&f->f, (f->pos + done) >> 11, 1, bounce)) return -E_IO;
        memcpy(dst + done, bounce, n - done); done = n;
    }
    f->pos += done;
    return (int)done;
}

static void fileio(uint32_t fno, void *sendv, uint32_t ssize, void *recv, uint32_t rsize) {
    const uint8_t *s = sendv;
    int32_t r = -E_NOSYS;
    (void)ssize;
    if (rsize >= 4) W32(recv) = 1;                /* accepted */
    switch (fno) {
    case 255:                                     /* init: reply = {iop-side id, multi-buffer flag (2 = IOP picks idx)} */
        if (rsize >= 8) { W32(recv) = 0; W32((uintptr_t)recv + 4) = 0; }
        return;                                   /* no completion, no sema */
    case 0: {                                     /* open(path, flags, mode) */
        uint32_t fl = (uint32_t)W32(s + 0xC);
        int i, dev = norm((const char *)s + 0x14);
        if (!dev) { r = -E_NODEV; printf("FIO: open '%s': no such device\n", (const char *)s + 0x14); break; }
        if (fl & (2 | 0x100 | 0x200 | 0x400)) { r = -E_ROFS; printf("FIO: open '%s' flags %x: disc is read-only\n", (const char *)s + 0x14, (unsigned)fl); break; }
        for (i = 0; i < 8 && fds[i].used; i++) ;
        if (i == 8) { r = -E_MFILE; break; }
        if (dc_disc_open(npath, &fds[i].f)) {
            r = -E_NOENT;
            if (nmiss++ < 64) printf("FIO: no DC file for '%s' (-> '%s')\n", (const char *)s + 0x14, npath);
            break;
        }
        fds[i].used = 1; fds[i].pos = 0; r = i + 3;
        break;
    }
    case 1: case 2: case 4: {                     /* close / read / lseek on fd at +0xC */
        int i = W32(s + 0xC) - 3;
        if (i < 0 || i >= 8 || !fds[i].used) { r = -E_BADF; break; }
        if (fno == 1) { fds[i].used = 0; r = 0; }
        else if (fno == 2) r = do_read(&fds[i], EE(W32(s + 0x10)), (uint32_t)W32(s + 0x14));
        else {
            int32_t off = W32(s + 0x10), wh = W32(s + 0x14);
            int64_t np = wh == 0 ? off : wh == 1 ? (int64_t)fds[i].pos + off : wh == 2 ? (int64_t)fds[i].f.size + off : -1;
            if (np < 0 || np > 0x7FFFFFFF) r = -E_INVAL; else { fds[i].pos = (uint32_t)np; r = (int32_t)np; }
        }
        break;
    }
    case 3: r = -E_ROFS; printf("FIO: write fd %d refused (read-only)\n", (int)W32(s + 0xC)); break;
    case 12: {                                    /* getstat(path, stat*): sce_stat 64 bytes {mode,attr,size,...} */
        dc_disc_file f;
        if (!norm((const char *)s + 0x10)) { r = -E_NODEV; break; }
        if (dc_disc_open(npath, &f)) { r = -E_NOENT; break; }
        memset(EE(W32(s + 0xC)), 0, 64);
        W32(W32(s + 0xC)) = 0x2000 | 0x4 | 0x20 | 0x100;   /* regular file, read-only */
        W32(W32(s + 0xC) + 8) = (int32_t)f.size;
        r = 0;
        break;
    }
    default: printf("FIO: fno %u not implemented\n", (unsigned)fno); break;
    }
    complete(s, r);
}

/* ---- IOP heap: bookkeeping only, no IOP RAM exists. Nothing reads the "memory" back (the game never calls
 * the heap functions; only sceSifInitIopHeap, replaced in dc_ps2iop.c). LoadIopHeap cannot work -> -1 loudly. */
#define HEAP_LO 0x00100000u
#define HEAP_HI 0x00200000u
static struct { uint32_t a, n; } hb[16];
static uint32_t heap_alloc(uint32_t n) {
    uint32_t cand = HEAP_LO;
    n = (n + 63) & ~63u;
    if (!n) return 0;
    for (int pass = 0; pass < 17; pass++) {       /* candidate = HEAP_LO or end of a block; first fit */
        int ok = cand + n <= HEAP_HI;
        for (int i = 0; ok && i < 16; i++) if (hb[i].n && cand < hb[i].a + hb[i].n && hb[i].a < cand + n) ok = 0;
        if (ok) { for (int i = 0; i < 16; i++) if (!hb[i].n) { hb[i].a = cand; hb[i].n = n; return cand; } return 0; }
        cand = pass < 16 && hb[pass].n ? hb[pass].a + hb[pass].n : cand;
    }
    return 0;
}
static void iopheap(uint32_t fno, void *sendv, uint32_t ssize, void *recv, uint32_t rsize) {
    uint32_t a = ssize >= 4 ? (uint32_t)W32(sendv) : 0;
    int32_t r = -1;
    if (fno == 1) r = (int32_t)heap_alloc(a);
    else if (fno == 2) {
        r = -1;
        for (int i = 0; i < 16; i++) if (hb[i].n && hb[i].a == a) { hb[i].n = 0; r = 0; }
    } else printf("IOPHEAP: fno %u not supported (no IOP RAM)\n", (unsigned)fno);
    if (rsize >= 4) W32(recv) = r;
}

/* ---- LOADFILE: IOP modules are native services (dc_ps2iop.c); ids here start at 0x100 to stay distinct from
 * dc_sceSifLoadModule ids. ELF loading (game overlays) is not supported. Game's LoadModule is replaced at
 * 0x6615E8, so these only serve direct clients. */
static void loadfile(uint32_t fno, void *sendv, uint32_t ssize, void *recv, uint32_t rsize) {
    static int32_t next = 0x100;
    int32_t r0 = 0;
    (void)sendv; (void)ssize;
    switch (fno) {
    case 255: break;
    case 6: case 7: case 9: r0 = next++; printf("LOADFILE: fno %u -> native module id %d\n", (unsigned)fno, (int)r0); break;
    case 8: case 10: break;                       /* stop / unload: nothing to do */
    case 2: case 3: r0 = -1; printf("LOADFILE: LoadElf/overlay (fno %u) NOT SUPPORTED\n", (unsigned)fno); break;
    default: r0 = -1; printf("LOADFILE: fno %u NOT SUPPORTED\n", (unsigned)fno); break;
    }
    if (rsize >= 4) W32(recv) = r0;
    if (rsize >= 8) W32((uintptr_t)recv + 4) = 0;
    if (rsize >= 16) { W32((uintptr_t)recv + 8) = 0; W32((uintptr_t)recv + 12) = 0; }
}

void dc_rpc_cri_init(void) {
    dc_sifrpc_register(0x80000001u, fileio, "FILEIO");
    dc_sifrpc_register(0x80000003u, iopheap, "IOPHEAP");
    dc_sifrpc_register(0x80000006u, loadfile, "LOADFILE");
}
