/* EE DMAC chain walker / VIF stream test: links src/platform/dc_ps2hw.c with recording stubs for its consumers
 * (VU0/VU1 VIF code handlers, GS packet consumer, interrupt layer). Builds DMA chains in PS2 memory (MMU-mapped at
 * the original addresses like dc_psmem) and starts ch0/ch1 through the register interface the game uses.
 * Checks that every VIFcode reaches its consumer with its complete payload, also when the payload is in the next
 * DMA packet (TTE tag VIFcodes) or split across packets / FIFO writes.  "VIFTEST DONE <fails>". */
#include <kos.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
#include <arch/mmu.h>

static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---------------- recording stubs ---------------- */
#define LOGW 8192
static struct { uint32_t code, words, sum, first; int unit; } vlog[256];
static int nv;
static uint32_t gifw[LOGW]; static uint32_t ngifw, gif_calls;
volatile uint32_t dc_hwtrap_count;
static uint32_t cl[2] = { 1, 1 }, wl[2] = { 1, 1 };
static uint32_t payload(int u, uint32_t code) {      /* same lengths as dc_vu1.c */
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF;
    if (cmd >= 0x60) {
        uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, c = cl[u], w = wl[u] ? wl[u] : 1;
        uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1), reads = n;
        if (c < w) reads = (n / w) * c + ((n % w) < c ? (n % w) : c);
        return (reads * bits + 31) / 32;
    }
    if (cmd == 0x20) return 1;
    if (cmd == 0x30 || cmd == 0x31) return 4;
    if (cmd == 0x4A) return (num ? num : 256) * 2;
    return 0;
}
static int rec(int u, uint32_t code, const uint32_t *d, uint32_t avail) {
    uint32_t cmd = (code >> 24) & 0x7F, need = payload(u, code), n = need < avail ? need : avail, s = 0;
    if (cmd == 0x00 || cmd == 0x50 || cmd == 0x51) return -1;
    if (cmd == 0x01) { cl[u] = code & 0xFF; wl[u] = (code >> 8) & 0xFF; }
    for (uint32_t i = 0; i < n; i++) s = s * 31 + d[i];
    if (nv < 256) { vlog[nv].code = code; vlog[nv].words = n; vlog[nv].sum = s; vlog[nv].first = n ? d[0] : 0; vlog[nv].unit = u; nv++; }
    return (int)n;
}
int dc_vu1_vifcode(uint32_t code, const uint32_t *d, uint32_t avail) { return rec(1, code, d, avail); }
int dc_vu0_vifcode(uint32_t code, const uint32_t *d, uint32_t avail) { return rec(0, code, d, avail); }
void dc_vu1_init(void) {}
void dc_vu1_report(void) {}
/* dc_vu1.c's VIF1 code run over the recording stub: the same stop rules (DIRECT*, split payload, unhandled code) */
/* every packet by its codes (the whole-packet forms: tests/dma/walk_eq.c, against the real dc_vu1.c) */
void dc_vu1_call(uint32_t what) { (void)what; }
uint32_t dc_vu1_const(uint32_t code, const uint32_t *w, uint32_t *c, uint32_t *l) { (void)code; (void)w; (void)c; (void)l; return 0; }
uint32_t dc_vu1_packet(const uint32_t *w, uint32_t qwc, uint32_t *c, uint32_t *l) { (void)w; (void)qwc; (void)c; (void)l; return 0; }
uint32_t dc_vu1_tag_unpack(uint32_t code, const uint32_t *w, uint32_t qwc) { (void)code; (void)w; (void)qwc; return 0; }
void dc_vu1_prog_check(const uint32_t *w) { (void)w; }
void dc_vu1_mask_check(void) {}
void dc_vu1_ref_check(uint32_t flush, uint32_t code, const uint32_t *w, uint32_t qwc) { (void)flush; (void)code; (void)w; (void)qwc; }
uint32_t dc_nnmesh_run(const uint32_t *w, uint32_t nwords, unsigned *a, unsigned *b, unsigned *d, uint32_t *c, uint32_t *l) {   /* no native mesh packets here */
    (void)w; (void)a; (void)b; (void)d; (void)c; (void)l; return nwords;
}
uint32_t dc_vu1_vif1_run(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes,
                         uint32_t *c, uint32_t *l) {
    uint32_t left = nwords;
    while (left) {
        const uint32_t code = w[0], cmd = (code >> 24) & 0x7F;
        if (cmd == 0x50 || cmd == 0x51) break;
        const uint32_t dw = payload(1, code);
        if (dw >= left) break;
        if (rec(1, code, w + 1, dw) < 0 && cmd) break;
        vifcnt[cmd >= 0x60 ? 0x60 : cmd]++;
        if (cmd == 0x01) { *c = code & 0xFF; *l = (code >> 8) & 0xFF; }
        if (cmd >= 0x60) *ubytes += dw * 4; else if (cmd == 0x4A) *mbytes += dw * 4;
        w += 1 + dw; left -= 1 + dw;
    }
    return nwords - left;
}
/* EE view of the VU memories (dc_vumem.h; dc_vu1.c in the game): plain storage here */
static uint32_t vumem_stub[0x10000 / 4];
uint32_t *dc_vu_ee_ptr(uint32_t ea) { return &vumem_stub[(ea & 0xFFFF) >> 2]; }
void dc_gs_gif_stream(const uint64_t *p, uint32_t qwc) {
    gif_calls++;
    for (uint32_t i = 0; i < qwc * 4 && ngifw < LOGW; i++) gifw[ngifw++] = ((const uint32_t *)p)[i];
}
void dc_gs_pvr_report(void) {}
uint32_t gs_pvr_upl_run(const uint32_t *pic, uint32_t n) { (void)pic; (void)n; return 0; }   /* no upload packets: tag by tag */
void gs_pvr_regset(uint32_t p, const uint32_t *w) { (void)p; (void)w; }
void gs_pvr_regs(uint32_t lo, uint32_t rec) { (void)lo; (void)rec; }            /* no register records */
void gs_pvr_reg(uint32_t lo, uint32_t hi, uint32_t r) { (void)lo; (void)hi; (void)r; }
void gs_pvr_kept(uint32_t sum, uint32_t which) { (void)sum; (void)which; }
void dc_gs_pvr_priv_write(uint32_t a, const uint64_t *g) { (void)a; (void)g; }
void dc_ps2k_dmac_complete(int ch) { (void)ch; }
void dc_ps2k_dmac_unmask(void) { }
uint32_t dc_vblank_count(void) { return 0; }
uint32_t dc_ps2k_istat_read(void) { return 0; }
void dc_ps2k_istat_write(uint32_t v) { (void)v; }

extern void dc_hw_w32(uint32_t a, uint64_t v);
extern void dc_hw_w128(uint32_t a, uint64_t lo, uint64_t hi);
extern void dc_ps2hw_report(void);

/* ---------------- chain builder (PS2 addresses, mapped at 0x00600000 like dc_psmem's window) ---------------- */
#define PS2 0x00600000u
static uint32_t *W(uint32_t a) { return (uint32_t *)(uintptr_t)a; }
static void tag(uint32_t a, uint32_t id, uint32_t qwc, uint32_t addr, uint32_t v0, uint32_t v1) {
    W(a)[0] = (id << 28) | qwc; W(a)[1] = addr; W(a)[2] = v0; W(a)[3] = v1;
}
static uint32_t sum(const uint32_t *d, uint32_t n) { uint32_t s = 0; for (uint32_t i = 0; i < n; i++) s = s * 31 + d[i]; return s; }
static void reset(void) { nv = 0; ngifw = 0; gif_calls = 0; }
static void kick_chain(int ch, uint32_t tadr, int tte) {
    uint32_t b = 0x10008000u + ch * 0x1000u;
    dc_hw_w32(b + 0x30, tadr);
    dc_hw_w32(b, 0x100 | (1 << 2) | (tte << 6) | 1);   /* STR, chain mode, TTE, DIR=from memory */
}
static int find(uint32_t cmdmask_code, int u) { for (int i = 0; i < nv; i++) if ((vlog[i].code >> 24 & 0x7F) == cmdmask_code && vlog[i].unit == u) return i; return -1; }

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    uint8_t *mem = memalign(1 << 20, 1 << 20);
    mmu_init_basic();
    mmu_page_map_static(PS2, (uint32_t)mem & 0x1FFFFFFFu, PAGE_SIZE_1M, MMU_ALL_RDWR, true);
    printf("VIFTEST START\n");
    uint32_t data = PS2 + 0x10000;
    for (uint32_t i = 0; i < 4096; i++) W(data)[i] = 0x1000 + i * 7;

    /* 1. TTE ref + UNPACK V4-32 x4: payload (16 words) is the ref packet */
    reset();
    tag(PS2, 3, 4, data, 0x01000101, 0x6C040000);
    tag(PS2 + 16, 7, 0, 0, 0, 0);
    kick_chain(1, PS2, 1);
    int k = find(0x6C, 1);
    CHECK("tte_ref_unpack", k >= 0 && vlog[k].words == 16 && vlog[k].sum == sum(W(data), 16), "found %d words %lu", k, k >= 0 ? (unsigned long)vlog[k].words : 0ul);
    CHECK("tte_ref_unpack_nobad", nv == 2, "%d codes reached the VU (payload parsed as VIFcodes?)", nv);

    /* 2. TTE ref + DIRECT 3 qw: the 3 ref qwords reach the GIF */
    reset();
    tag(PS2, 3, 3, data, 0, 0x50000003);
    tag(PS2 + 16, 7, 0, 0, 0, 0);
    kick_chain(1, PS2, 1);
    CHECK("tte_ref_direct", ngifw == 12 && sum(gifw, 12) == sum(W(data), 12), "gif words %lu", (unsigned long)ngifw);

    /* 3. UNPACK payload split over two cnt packets (4 words + 12 words) */
    reset();
    uint32_t p = PS2 + 0x100;
    tag(p, 1, 2, 0, 0, 0);                       /* cnt, 2 qw: NOP NOP NOP UNPACK | 4 data words */
    W(p + 16)[0] = 0; W(p + 16)[1] = 0; W(p + 16)[2] = 0; W(p + 16)[3] = 0x6C040000;
    for (int i = 0; i < 4; i++) W(p + 32)[i] = 0x5000 + i;
    tag(p + 48, 1, 3, 0, 0, 0);                  /* cnt, 3 qw: 12 more data words */
    for (int i = 0; i < 12; i++) W(p + 64)[i] = 0x5004 + i;
    tag(p + 112, 7, 0, 0, 0, 0);
    kick_chain(1, p, 0);
    uint32_t exp[16]; for (int i = 0; i < 16; i++) exp[i] = 0x5000 + i;
    k = find(0x6C, 1);
    CHECK("split_unpack", k >= 0 && vlog[k].words == 16 && vlog[k].sum == sum(exp, 16), "found %d words %lu", k, k >= 0 ? (unsigned long)vlog[k].words : 0ul);

    /* 4. DIRECT 4 qw split over two packets (cnt 1 qw code + 2 qw, then cnt 2 qw) */
    reset();
    p = PS2 + 0x400;
    tag(p, 1, 3, 0, 0, 0);
    W(p + 16)[0] = 0; W(p + 16)[1] = 0; W(p + 16)[2] = 0; W(p + 16)[3] = 0x50000004;
    for (int i = 0; i < 8; i++) W(p + 32)[i] = 0x7000 + i;
    tag(p + 64, 1, 2, 0, 0, 0);
    for (int i = 0; i < 8; i++) W(p + 80)[i] = 0x7008 + i;
    tag(p + 112, 7, 0, 0, 0, 0);
    kick_chain(1, p, 0);
    uint32_t expd[16]; for (int i = 0; i < 16; i++) expd[i] = 0x7000 + i;
    CHECK("split_direct", ngifw == 16 && sum(gifw, 16) == sum(expd, 16) && nv == 0, "gif words %lu codes %d", (unsigned long)ngifw, nv);

    /* 5. MPG 8 instructions (16 words) split 6 + 10 words; VIF0 TTE path (ch0) with UNPACK V4-16 */
    reset();
    p = PS2 + 0x800;
    tag(p, 1, 2, 0, 0, 0);
    W(p + 16)[0] = 0; W(p + 16)[1] = 0x4A080000;   /* NOP, MPG num=8 at 0 */
    for (int i = 0; i < 6; i++) W(p + 16)[2 + i] = 0x9000 + i;
    tag(p + 48, 1, 3, 0, 0, 0);
    for (int i = 0; i < 10; i++) W(p + 64)[i] = 0x9006 + i;
    W(p + 64)[10] = 0; W(p + 64)[11] = 0;
    tag(p + 112, 7, 0, 0, 0, 0);
    kick_chain(1, p, 0);
    uint32_t expm[16]; for (int i = 0; i < 16; i++) expm[i] = 0x9000 + i;
    k = find(0x4A, 1);
    CHECK("split_mpg", k >= 0 && vlog[k].words == 16 && vlog[k].sum == sum(expm, 16), "found %d words %lu", k, k >= 0 ? (unsigned long)vlog[k].words : 0ul);
    reset();
    tag(PS2 + 0xC00, 3, 4, data, 0x01000101, 0x6D080000);   /* VIF0: UNPACK V4-16 x8 = 16 words (4 qw) from ref */
    tag(PS2 + 0xC10, 7, 0, 0, 0, 0);
    kick_chain(0, PS2 + 0xC00, 1);
    k = find(0x6D, 0);
    CHECK("vif0_tte_unpack", k >= 0 && vlog[k].words == 16 && vlog[k].sum == sum(W(data), 16), "found %d", k);

    /* 6. VIF1 FIFO writes (128-bit stores to 0x10005000): UNPACK V4-32 x3 (12 words) over 4 qword writes */
    reset();
    uint32_t f[16] = { 0, 0, 0, 0x6C030000 };
    for (int i = 0; i < 12; i++) f[4 + i] = 0xB000 + i;
    for (int q = 0; q < 4; q++)
        dc_hw_w128(0x10005000u, f[q * 4] | (uint64_t)f[q * 4 + 1] << 32, f[q * 4 + 2] | (uint64_t)f[q * 4 + 3] << 32);
    k = find(0x6C, 1);
    CHECK("fifo_split_unpack", k >= 0 && vlog[k].words == 12 && vlog[k].sum == sum(f + 4, 12), "found %d words %lu", k, k >= 0 ? (unsigned long)vlog[k].words : 0ul);

    /* 7. call / ret + next chain delivering GIF data on ch2 (PATH3) in order */
    reset();
    p = PS2 + 0x2000;
    tag(p, 5, 1, p + 0x100, 0, 0);           /* call: 1 qw, then sub at +0x100 */
    for (int i = 0; i < 4; i++) W(p + 16)[i] = 0xC000 + i;
    tag(p + 0x100, 6, 1, 0, 0, 0);           /* ret: 1 qw */
    for (int i = 0; i < 4; i++) W(p + 0x110)[i] = 0xC004 + i;
    tag(p + 32, 2, 1, p + 0x200, 0, 0);      /* next -> +0x200 */
    for (int i = 0; i < 4; i++) W(p + 48)[i] = 0xC008 + i;
    tag(p + 0x200, 7, 1, 0, 0, 0);           /* end with 1 qw */
    for (int i = 0; i < 4; i++) W(p + 0x210)[i] = 0xC00C + i;
    kick_chain(2, p, 0);
    uint32_t expg[16]; for (int i = 0; i < 16; i++) expg[i] = 0xC000 + i;
    CHECK("gif_call_ret_next", ngifw == 16 && !memcmp(gifw, expg, 64), "gif words %lu first %lx", (unsigned long)ngifw, (unsigned long)gifw[0]);

    /* 8. normal mode (MADR/QWC) on ch2 */
    reset();
    dc_hw_w32(0x1000A010u, data); dc_hw_w32(0x1000A020u, 5); dc_hw_w32(0x1000A000u, 0x101);
    CHECK("gif_normal", ngifw == 20 && sum(gifw, 20) == sum(W(data), 20), "gif words %lu", (unsigned long)ngifw);

    dc_ps2hw_report();
    printf("VIFTEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    for (;;) thd_sleep(100);
    return 0;
}
