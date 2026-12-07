/* VU1 runtime: VU1 data memory, VIF1 register/UNPACK/MPG/MSCAL, translated-program dispatch, XGKICK. See dc_vu1.h. */
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"

dc_vu1_t dc_vu1;
dc_vu1_stats_t dc_vu1_stats;

static struct {
    uint32_t cl, wl, mode, offset, base, itops;       /* STCYCL, STMOD, OFFSET, BASE, ITOP (latched for next MSCAL) */
    uint32_t tops_cur, dbf;                           /* TOPS (buffer receiving FLG=1 unpacks), DBF */
    uint32_t mask, row[4], col[4];
} vif;
static uint16_t seg_at[2048];                         /* micro addr -> index into dc_vu1_progs, 0xFFFF = none */
#define SEG_NONE 0xFFFFu

void dc_vu1_init(void) {
    memset(&dc_vu1, 0, sizeof(dc_vu1));
    memset(&vif, 0, sizeof(vif));
    vif.cl = vif.wl = 1;
    memset(seg_at, 0xFF, sizeof(seg_at));
    dc_vu1.vf[0][3] = 1.0f;
}

/* ---------------------------------------------------------------- program table */
static int find_prog(uint32_t key) {
    int lo = 0, hi = (int)dc_vu1_nprogs - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (dc_vu1_progs[mid].key == key) return mid;
        if (dc_vu1_progs[mid].key < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
static uint32_t hash_chunk(uint32_t addr, const uint32_t *w, uint32_t nwords) {
    uint32_t h = (0x811C9DC5u ^ addr) * 0x01000193u;
    for (uint32_t i = 0; i < nwords; i++) h = (h ^ w[i]) * 0x01000193u;
    return h;
}
static void seg_clear_chunk(int idx) {
    const dc_vu1_prog_t *p = &dc_vu1_progs[idx];
    for (uint32_t k = 0; k < p->num; k++) { uint32_t a = (p->addr + k) & 0x7FF; if (seg_at[a] == idx) seg_at[a] = SEG_NONE; }
}
static void mpg(uint32_t imm, const uint32_t *w, uint32_t nwords) {
    uint32_t n = nwords / 2, addr = imm & 0xFFFF;
    dc_vu1_stats.mpg++;
    for (uint32_t k = 0; k < n; k++) {                /* invalidate every translated chunk this upload overwrites */
        uint16_t s = seg_at[(addr + k) & 0x7FF];
        if (s != SEG_NONE) seg_clear_chunk(s);
    }
    int idx = find_prog(hash_chunk(addr, w, nwords));
    if (idx < 0) { dc_vu1_stats.mpg_unknown++; dc_vu1_stats.last_unknown_key = hash_chunk(addr, w, nwords); return; }
    for (uint32_t k = 0; k < n; k++) seg_at[(addr + k) & 0x7FF] = (uint16_t)idx;
}

/* ---------------------------------------------------------------- execution */
static inline uint32_t fpscr_enter(void) {
#ifdef __SH4__
    uint32_t o, n; __asm__ volatile("sts fpscr,%0" : "=r"(o));
    n = o | 1u | (1u << 18);                          /* RM=round-to-zero (VU truncates), DN=flush denormals */
    __asm__ volatile("lds %0,fpscr" : : "r"(n));
    return o;
#else
    return 0;
#endif
}
static inline void fpscr_leave(uint32_t o) {
#ifdef __SH4__
    __asm__ volatile("lds %0,fpscr" : : "r"(o));
#else
    (void)o;
#endif
}

void dc_vu1_run(uint32_t pc) {
    uint32_t fp = fpscr_enter();
    dc_vu1_stats.runs++;
    for (int guard = 0; guard < 1000000; guard++) {
        uint16_t s = seg_at[pc & 0x7FF];
        if (s == SEG_NONE) { dc_vu1_stats.dispatch_miss++; dc_vu1_stats.last_miss_key = 0; dc_vu1_stats.last_miss_pc = pc; break; }
        int rc = dc_vu1_progs[s].fn(&dc_vu1, pc);
        if (rc == -1) break;
        if (rc == -2) { dc_vu1_stats.dispatch_miss++; dc_vu1_stats.last_miss_key = dc_vu1_progs[s].key; dc_vu1_stats.last_miss_pc = dc_vu1.miss_pc; break; }
        pc = (uint32_t)rc;
    }
    fpscr_leave(fp);
}

static void start_program(uint32_t pc) {              /* MSCAL/MSCNT/MSCALF: latch TOP/ITOP, flip the double buffer */
    dc_vu1.tops = vif.tops_cur;
    dc_vu1.itop = vif.itops;
    vif.dbf ^= 1;
    vif.tops_cur = (vif.base + (vif.dbf ? vif.offset : 0)) & 0x3FF;
    dc_vu1_stats.mscal++;
    dc_vu1_run(pc);
}

/* ---------------------------------------------------------------- GIF kick */
void dc_vu1_xgkick(dc_vu1_t *v, uint32_t a) {
    uint32_t start = a & 0x3FF, total = 0, cur = start;
    dc_vu1_stats.xgkick++;
    for (int g = 0; g < 1024; g++) {
        uint64_t t0 = v->mem[cur & 0x3FF].q[0];
        uint32_t nloop = t0 & 0x7FFF, eop = (t0 >> 15) & 1, flg = (t0 >> 58) & 3, nreg = (t0 >> 60) & 15, d;
        if (!nreg) nreg = 16;
        d = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
        total += 1 + d; cur += 1 + d;
        if (eop || total >= 1024) break;
    }
    if (total > 1024) total = 1024;
    if (start + total <= 1024) dc_gif_stream(&v->mem[start].q[0], total);
    else {                                            /* wraps the 16 KiB memory */
        uint32_t first = 1024 - start;
        dc_gif_stream(&v->mem[start].q[0], first);
        dc_gif_stream(&v->mem[0].q[0], total - first);
    }
}

/* ---------------------------------------------------------------- UNPACK */
static void unpack(uint32_t code, const uint32_t *data, uint32_t avail_words) {
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
    uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, masked = (cmd >> 4) & 1, usn = (imm >> 14) & 1, flg = (imm >> 15) & 1;
    uint32_t cl = vif.cl, wl = vif.wl ? vif.wl : 1, addr = imm & 0x3FF;
    uint32_t nelem = vn + 1, bits = (32u >> vl) * nelem;
    if (vl == 3) { nelem = 4; bits = 16; }
    if (flg) addr = (addr + vif.tops_cur) & 0x3FF;
    if (!num) num = 256;
    dc_vu1_stats.unpack++;
    const uint8_t *src = (const uint8_t *)data;
    uint32_t bitpos = 0, srcbits = avail_words * 32;
    for (uint32_t i = 0; i < num; i++) {
        uint32_t j, g;
        if (cl >= wl) { g = i / wl; j = i % wl; } else { g = i / wl; j = i % wl; }
        uint32_t dst = (addr + (cl >= wl ? g * cl + j : i)) & 0x3FF;
        uint32_t d[4] = { 0, 0, 0, 0 };
        int have = !(cl < wl && j >= cl);
        if (have && bitpos + bits <= srcbits) {
            uint32_t v[4] = { 0, 0, 0, 0 };
            if (vl == 3) {
                uint32_t p = src[bitpos / 8] | (src[bitpos / 8 + 1] << 8);
                v[0] = (p & 31) << 3; v[1] = ((p >> 5) & 31) << 3; v[2] = ((p >> 10) & 31) << 3; v[3] = (p >> 15) << 7;
            } else {
                for (uint32_t e = 0; e < nelem; e++) {
                    uint32_t o = bitpos / 8 + e * (4u >> vl), x;
                    if (vl == 0) x = src[o] | (src[o + 1] << 8) | (src[o + 2] << 16) | ((uint32_t)src[o + 3] << 24);
                    else if (vl == 1) { x = src[o] | (src[o + 1] << 8); if (!usn) x = (uint32_t)(int32_t)(int16_t)x; }
                    else { x = src[o]; if (!usn) x = (uint32_t)(int32_t)(int8_t)x; }
                    v[e] = x;
                }
                if (vn == 0) v[1] = v[2] = v[3] = v[0];
            }
            memcpy(d, v, sizeof(d));
            bitpos += bits;
        }
        if (vif.mode && have) {                       /* offset / difference modes add ROW */
            for (int c = 0; c < 4; c++) { d[c] += vif.row[c]; if (vif.mode == 2) vif.row[c] = d[c]; }
        }
        dc_vq_t *q = &dc_vu1.mem[dst];
        uint32_t jj = j > 3 ? 3 : j;
        for (int c = 0; c < 4; c++) {
            uint32_t m = masked ? (vif.mask >> (2 * (4 * jj + c))) & 3 : 0;
            if (m == 0) q->u[c] = d[c];
            else if (m == 1) q->u[c] = vif.row[c];
            else if (m == 2) q->u[c] = vif.col[jj];
            /* m == 3: write-protect */
        }
    }
}

/* ---------------------------------------------------------------- VIF code dispatcher */
int dc_vu1_vifcode(uint32_t code, const uint32_t *data, uint32_t avail) {
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
    if (cmd >= 0x60) {
        uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, cl = vif.cl, wl = vif.wl ? vif.wl : 1;
        uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1), reads = n;
        if (cl < wl) reads = (n / wl) * cl + ((n % wl) < cl ? (n % wl) : cl);
        uint32_t words = (reads * bits + 31) / 32;
        if (words > avail) words = avail;
        unpack(code, data, words);
        return (int)words;
    }
    switch (cmd) {
    case 0x01: vif.cl = imm & 0xFF; vif.wl = (imm >> 8) & 0xFF; return 0;
    case 0x02: vif.offset = imm & 0x3FF; return 0;
    case 0x03: vif.base = imm & 0x3FF; return 0;
    case 0x04: vif.itops = imm & 0x3FF; return 0;
    case 0x05: vif.mode = imm & 3; return 0;
    case 0x06: case 0x07: case 0x10: case 0x11: case 0x13: return 0;     /* MSKPATH3, MARK, FLUSHE, FLUSH, FLUSHA */
    case 0x14: case 0x15: start_program(imm); return 0;                   /* MSCAL, MSCALF */
    case 0x17: start_program(dc_vu1.tpc); return 0;                       /* MSCNT */
    case 0x20: if (avail < 1) return 0; vif.mask = data[0]; return 1;
    case 0x30: if (avail < 4) return 0; memcpy(vif.row, data, 16); return 4;
    case 0x31: if (avail < 4) return 0; memcpy(vif.col, data, 16); return 4;
    case 0x4A: {
        uint32_t n = (num ? num : 256) * 2;
        if (n > avail) n = avail & ~1u;
        mpg(imm, data, n);
        return (int)n;
    }
    default: return -1;                                                   /* NOP, DIRECT*, anything else: caller */
    }
}
