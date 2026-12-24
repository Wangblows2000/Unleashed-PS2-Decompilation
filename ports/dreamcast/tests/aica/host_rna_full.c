/* Host test: the chunk queue of a remote ring (src/platform/dc_rna.c rmt_push) never loses a chunk, however small the chunks
 * are. The EE side is modelled per 64 B of the ring: free -> filled (DTR) -> at the IOP (SJX entry) -> free again (reply
 * line 0) or filled again (reply line 1). Every state change is checked, and a flush must bring all 16 KiB back.
 * Stubs and helpers: host_dtx_eq.c. Built and run with failing controls by host_rna_full.sh. */
#define main host_dtx_eq_main
#include "host_dtx_eq.c"
#undef main
#define UNIT 64u
#define NU (RING / UNIT)
#define CHK(c, ...) do { if (!(c)) { printf("host_rna_full: FAIL "); printf(__VA_ARGS__); printf("\n"); exit(1); } } while (0)
enum { FREE, FILLED, IOP };
static uint8_t st[NU]; static uint8_t *ee[2]; static uint32_t seqn[2], h_sj, h_ob, workp, back1, wrpos;
static struct { uint32_t off, len; } fl[4096]; static int nfl;          /* the EE's filled line, in order */
static const uint32_t iop[2] = { 0x00180000, 0x00190000 }, DL = WKLEN - 0x40;
static void put(uint32_t off, uint32_t len) {
    for (uint32_t u = off / UNIT; u < (off + len) / UNIT; u++) { CHK(st[u] == FREE, "chunk written over data at %#x", off); st[u] = FILLED; }
    fl[nfl].off = off; fl[nfl++].len = len;
}
static void send_pk(int d, uint32_t n) {
    W32(ee[d]) = n; W32(ee[d] + DL + 0x3C) = ++seqn[d];
    uint32_t desc[4] = { (uint32_t)(uintptr_t)ee[d], iop[d], WKLEN, 0 };
    dc_rna_setdma(desc, 1);
}
static void cmd(uint32_t c, uint32_t v) {
    uint8_t *e = ee[1] + 0x10;
    W32(e) = c; W32(e + 4) = h_ob; W32(e + 8) = v; W32(e + 12) = 0; send_pk(1, 1);
}
static void sjx_tick(void) {                       /* SJX send callback, IOP, receive callback */
    int n = nfl > 128 ? 128 : nfl;
    for (int i = 0; i < n; i++) {
        uint8_t *e = ee[0] + 0x10 + i * 16;
        W32(e) = 0x100; W32(e + 4) = h_sj; W32(e + 8) = workp + 0x100 + fl[i].off; W32(e + 12) = fl[i].len;
        for (uint32_t u = fl[i].off / UNIT; u < (fl[i].off + fl[i].len) / UNIT; u++) st[u] = IOP;
    }
    memmove(fl, fl + n, (size_t)(nfl - n) * sizeof fl[0]); nfl -= n;
    send_pk(0, (uint32_t)n);
    uint32_t rn = W32(ee[0]);
    for (uint32_t i = 0; i < rn; i++) {
        const uint8_t *e = ee[0] + 0x10 + i * 16;
        uint32_t off = W32(e + 8) - workp - 0x100, len = W32(e + 12);
        CHK(e[0] == 0 && e[1] <= 1 && off < RING && len && off + len <= RING, "bad reply entry %#x + %#x", off, len);
        for (uint32_t u = off / UNIT; u < (off + len) / UNIT; u++) { CHK(st[u] == IOP, "%#x came back twice", off); st[u] = e[1] ? FILLED : FREE; }
        if (e[1]) { fl[nfl].off = off; fl[nfl++].len = len; back1++; }
    }
}
static void flush_all(const char *what) {
    cmd(8, 1);
    for (int i = 0; i < 40; i++) sjx_tick();
    for (uint32_t u = 0; u < NU; u++) CHK(st[u] == FREE, "%s: ring %#x never came back", what, u * UNIT);
    cmd(8, 0);
}
/* DTR: up to want bytes at the write position, as far as they are free, not past the ring's end */
static int fill(uint32_t want) {
    uint32_t len = 0;
    while (len < want && wrpos + len < RING && st[(wrpos + len) / UNIT] == FREE) len += UNIT;
    if (len) { put(wrpos, len); wrpos = (wrpos + len) & (RING - 1); }
    return len != 0;
}
int main(void) {
    uint8_t *lo = mmap((void *)0x02000000, 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    CHK(lo != MAP_FAILED, "no low mapping");
    ee[0] = lo + 0x1000; ee[1] = lo + 0x4000; workp = 0x00100000;
    rpc1(0x422, 1, workp, 0x100, 0); h_sj = rpc1(0x400, 0x700000, 1, 1, 0x7A0000); h_ob = rpc1(0x408, 1, 0, 1, 0);
    for (uint32_t d = 0; d < 2; d++) rpc1(2, d, (uint32_t)(uintptr_t)ee[d], iop[d], WKLEN);
    rs = 1;
    for (uint32_t s = 0; s < NU; s++) {            /* 1. stopped, 64 B chunks, the wrap at every place in the queue */
        wrpos = s * UNIT;
        while (fill(UNIT)) if (rnd(4) == 0) sjx_tick();
        flush_all("64 B chunks");
    }
    for (int run = 0; run < 200; run++) {          /* 2. playing: small and large chunks, the cursor moving */
        cmd(2, 1);
        for (int i = 0; i < 400; i++) {
            for (uint32_t k = rnd(12); k; k--) fill(UNIT * (rnd(8) ? 1 : 1 + rnd(40)));
            for (int c = 48; c < 64; c++) cursor[c] += rnd(run & 1 ? 0x40 : 0x400);
            sjx_tick();
        }
        cmd(2, 0); flush_all("playing");
    }
    CHK(back1 == 0, "%u in-order chunks sent back", back1);
    for (int run = 0; run < 50; run++) {           /* 3. chunks out of address order: no tail to extend, sent back until there is room */
        for (uint32_t i = 0; i < NU; i++) put(((i * 37 + (uint32_t)run) % NU) * UNIT, UNIT);
        for (int i = 0; i < 5; i++) sjx_tick();
        flush_all("out of order");
    }
    CHK(back1 > 0, "the full queue was not reached");
    printf("host_rna_full: PASS\n");
    return 0;
}
