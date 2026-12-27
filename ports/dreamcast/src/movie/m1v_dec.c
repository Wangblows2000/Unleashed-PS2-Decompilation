/* MPEG-1 video decoder, I/P pictures (see m1v_dec.h). Own implementation from ISO/IEC 11172-2. */
#include "m1v_dec.h"
#include "m1v_tables.h"
#include <string.h>

/* ---------------- VLC lookup tables (built at m1v_init) ---------------- */
#define T_LEN(e) ((e) >> 8)
/* they lie behind the frames in the decoder's own memory (m1v_mem_size), so they cost nothing while no movie plays */
static struct m1v_tab {
    uint32_t dct1[256], dct2[1024];
    uint16_t mba[2048], cbp[512], mv[1024], dcl[128], dcc[256];
} *tab;
#define t_mba (tab->mba)                /* 11-bit peek: value 1..33, 34 escape, 35 stuffing | len << 8 */
#define t_cbp (tab->cbp)          /* 9-bit peek */
#define t_mv (tab->mv)            /* 10-bit peek: magnitude 0..16 (sign bit follows) */
#define t_dcl (tab->dcl)          /* 7-bit peek */
#define t_dcc (tab->dcc)          /* 8-bit peek */
/* DCT coefficients: 16-bit peek v; v >= 0x400 -> t_dct1[v >> 8] (codes <= 8 bits), else t_dct2[v & 0x3FF] (10..16 bits).
 * entry: level | run << 8 | len << 16 | flags << 24 (len excludes the sign bit) */
#define DCT_EOB (1u << 24)
#define DCT_ESC (2u << 24)
#define t_dct1 (tab->dct1)
#define t_dct2 (tab->dct2)

static void vfill(uint16_t *t, int nbits, uint32_t code, int len, int val) {
    int sh = nbits - len;
    uint32_t base = code << sh, i;
    for (i = 0; i < (1u << sh); i++) t[base + i] = (uint16_t)(val | len << 8);
}
static void dfill(uint32_t code, int len, uint32_t e) {
    uint32_t i;
    e |= (uint32_t)len << 16;
    if (len <= 8) { for (i = 0; i < (1u << (8 - len)); i++) t_dct1[(code << (8 - len)) + i] = e; }
    else { uint32_t b = (code << (16 - len)) & 0x3FF; for (i = 0; i < (1u << (16 - len)); i++) t_dct2[b + i] = e; }
}
static void build_tables(void) {   /* a code that is none reads 0 */
    int i;
    memset(tab, 0, sizeof *tab);
    for (i = 0; i < 33; i++) vfill(t_mba, 11, m1v_mba_vlc[i][0], m1v_mba_vlc[i][1], i + 1);
    vfill(t_mba, 11, M1V_MBA_ESCAPE, 11, 34);
    vfill(t_mba, 11, M1V_MBA_STUFFING, 11, 35);
    for (i = 1; i < 64; i++) vfill(t_cbp, 9, m1v_cbp_vlc[i][0], m1v_cbp_vlc[i][1], i);
    for (i = 0; i < 17; i++) vfill(t_mv, 10, m1v_mv_vlc[i][0], m1v_mv_vlc[i][1], i);
    for (i = 0; i < 9; i++) vfill(t_dcl, 7, m1v_dcl_vlc[i][0], m1v_dcl_vlc[i][1], i);
    for (i = 0; i < 9; i++) vfill(t_dcc, 8, m1v_dcc_vlc[i][0], m1v_dcc_vlc[i][1], i);
    for (i = 0; i < M1V_DCT_N; i++) dfill(m1v_dct_vlc[i][0], m1v_dct_vlc[i][1], m1v_dct_level[i] | (uint32_t)m1v_dct_run[i] << 8);
    dfill(M1V_DCT_ESC_CODE, 6, DCT_ESC);
    dfill(M1V_DCT_EOB_CODE, 2, DCT_EOB);
}

/* ---------------- bit reader: cache holds `bits` valid bits, MSB-aligned ---------------- */
static inline void br_fill(m1v_dec *d) {
    while (d->bits <= 24) {
        uint32_t b = d->p < d->end ? *d->p++ : 0;
        d->cache |= b << (24 - d->bits);
        d->bits += 8;
    }
}
static inline uint32_t br_peek(const m1v_dec *d, int n) { return d->cache >> (32 - n); }   /* 1 <= n <= bits */
static inline void br_skip(m1v_dec *d, int n) { d->cache <<= n; d->bits -= n; }
static inline uint32_t br_get(m1v_dec *d, int n) { uint32_t v; br_fill(d); v = br_peek(d, n); br_skip(d, n); return v; }
static inline uint32_t br_get1(m1v_dec *d) { return br_get(d, 1); }
static void br_init(m1v_dec *d, const uint8_t *p, const uint8_t *end) { d->p = p; d->end = end; d->cache = 0; d->bits = 0; br_fill(d); }

long m1v_find_sc(const uint8_t *p, size_t n) {
    size_t i = 0;
    while (i + 3 < n) {
        if (p[i + 2] > 1) i += 3;
        else if (p[i + 2] == 1) { if (p[i] == 0 && p[i + 1] == 0) return (long)i; i += 3; }
        else i++;
    }
    return -1;
}

/* ---------------- IDCT: integer separable (LLM / IJG "islow" structure), 13-bit constants ---------------- */
#define CB 13
#define P1 2
#define DS(x, n) (((x) + (1 << ((n) - 1))) >> (n))
#define F0298 2446
#define F0390 3196
#define F0541 4433
#define F0765 6270
#define F0899 7373
#define F1175 9633
#define F1501 12299
#define F1847 15137
#define F1961 16069
#define F2053 16819
#define F2562 20995
#define F3072 25172
static inline int clip8(int v) { return (unsigned)v > 255 ? (v < 0 ? 0 : 255) : v; }

/* blk (natural order) -> out residual/pixels; blk is cleared */
static void idct8x8(int16_t *blk, int16_t *out) {
    int32_t ws[64], *w;
    int c;
    for (c = 0; c < 8; c++) {
        int16_t *i = blk + c;
        int32_t t0, t1, t2, t3, t10, t11, t12, t13, z1, z2, z3, z4, z5;
        w = ws + c;
        if ((i[8] | i[16] | i[24] | i[32] | i[40] | i[48] | i[56]) == 0) {
            int32_t dc = i[0] * (1 << P1);
            w[0] = w[8] = w[16] = w[24] = w[32] = w[40] = w[48] = w[56] = dc;
            i[0] = 0;
            continue;
        }
        z2 = i[16]; z3 = i[48];
        z1 = (z2 + z3) * F0541;
        t2 = z1 - z3 * F1847;
        t3 = z1 + z2 * F0765;
        z2 = i[0]; z3 = i[32];
        t0 = (z2 + z3) * (1 << CB);
        t1 = (z2 - z3) * (1 << CB);
        t10 = t0 + t3; t13 = t0 - t3; t11 = t1 + t2; t12 = t1 - t2;
        t0 = i[56]; t1 = i[40]; t2 = i[24]; t3 = i[8];
        z1 = t0 + t3; z2 = t1 + t2; z3 = t0 + t2; z4 = t1 + t3;
        z5 = (z3 + z4) * F1175;
        t0 *= F0298; t1 *= F2053; t2 *= F3072; t3 *= F1501;
        z1 *= -F0899; z2 *= -F2562; z3 *= -F1961; z4 *= -F0390;
        z3 += z5; z4 += z5;
        t0 += z1 + z3; t1 += z2 + z4; t2 += z2 + z3; t3 += z1 + z4;
        w[0] = DS(t10 + t3, CB - P1); w[56] = DS(t10 - t3, CB - P1);
        w[8] = DS(t11 + t2, CB - P1); w[48] = DS(t11 - t2, CB - P1);
        w[16] = DS(t12 + t1, CB - P1); w[40] = DS(t12 - t1, CB - P1);
        w[24] = DS(t13 + t0, CB - P1); w[32] = DS(t13 - t0, CB - P1);
        i[0] = i[8] = i[16] = i[24] = i[32] = i[40] = i[48] = i[56] = 0;
    }
    for (c = 0; c < 8; c++) {
        int32_t t0, t1, t2, t3, t10, t11, t12, t13, z1, z2, z3, z4, z5;
        int16_t *o = out + c * 8;
        w = ws + c * 8;
        if ((w[1] | w[2] | w[3] | w[4] | w[5] | w[6] | w[7]) == 0) {
            int16_t v = (int16_t)DS(w[0], P1 + 3);
            o[0] = o[1] = o[2] = o[3] = o[4] = o[5] = o[6] = o[7] = v;
            continue;
        }
        z2 = w[2]; z3 = w[6];
        z1 = (z2 + z3) * F0541;
        t2 = z1 - z3 * F1847;
        t3 = z1 + z2 * F0765;
        t0 = (w[0] + w[4]) * (1 << CB);
        t1 = (w[0] - w[4]) * (1 << CB);
        t10 = t0 + t3; t13 = t0 - t3; t11 = t1 + t2; t12 = t1 - t2;
        t0 = w[7]; t1 = w[5]; t2 = w[3]; t3 = w[1];
        z1 = t0 + t3; z2 = t1 + t2; z3 = t0 + t2; z4 = t1 + t3;
        z5 = (z3 + z4) * F1175;
        t0 *= F0298; t1 *= F2053; t2 *= F3072; t3 *= F1501;
        z1 *= -F0899; z2 *= -F2562; z3 *= -F1961; z4 *= -F0390;
        z3 += z5; z4 += z5;
        t0 += z1 + z3; t1 += z2 + z4; t2 += z2 + z3; t3 += z1 + z4;
        o[0] = (int16_t)DS(t10 + t3, CB + P1 + 3); o[7] = (int16_t)DS(t10 - t3, CB + P1 + 3);
        o[1] = (int16_t)DS(t11 + t2, CB + P1 + 3); o[6] = (int16_t)DS(t11 - t2, CB + P1 + 3);
        o[2] = (int16_t)DS(t12 + t1, CB + P1 + 3); o[5] = (int16_t)DS(t12 - t1, CB + P1 + 3);
        o[3] = (int16_t)DS(t13 + t0, CB + P1 + 3); o[4] = (int16_t)DS(t13 - t0, CB + P1 + 3);
    }
}
static void blk_put(m1v_dec *d, int last, uint8_t *dst, int stride) {
    int16_t r[64];
    int y, x;
    if (last == 0) {   /* DC only */
        int v = clip8(DS(d->blk[0], 3));
        uint32_t w4 = (uint32_t)v * 0x01010101u;
        d->blk[0] = 0;
        for (y = 0; y < 8; y++, dst += stride) { ((uint32_t *)dst)[0] = w4; ((uint32_t *)dst)[1] = w4; }
        d->st.dc_only++;
        return;
    }
    idct8x8(d->blk, r);
    for (y = 0; y < 8; y++, dst += stride) for (x = 0; x < 8; x++) dst[x] = (uint8_t)clip8(r[y * 8 + x]);
}
static void blk_add(m1v_dec *d, int last, uint8_t *dst, int stride) {
    int16_t r[64];
    int y, x;
    if (last == 0) {
        int v = DS(d->blk[0], 3);
        d->blk[0] = 0;
        d->st.dc_only++;
        for (y = 0; y < 8; y++, dst += stride) for (x = 0; x < 8; x++) dst[x] = (uint8_t)clip8(dst[x] + v);
        return;
    }
    idct8x8(d->blk, r);
    for (y = 0; y < 8; y++, dst += stride) for (x = 0; x < 8; x++) dst[x] = (uint8_t)clip8(dst[x] + r[y * 8 + x]);
}

/* ---------------- motion compensation (forward only, MPEG-1 half-pel) ---------------- */
/* SWAR: 4 pixels per 32-bit word (little-endian). Rows are read with aligned loads + shifts (the SH-4 has no
 * unaligned loads); destination blocks are always 4-byte aligned. */
static inline void row_words(const uint8_t *src, uint32_t *out, int nw) {
    const uint32_t *w = (const uint32_t *)((uintptr_t)src & ~(uintptr_t)3);
    int sh = (int)((uintptr_t)src & 3) * 8, k;
    uint32_t a;
    if (!sh) { for (k = 0; k < nw; k++) out[k] = w[k]; return; }
    a = w[0];
    for (k = 0; k < nw; k++) { uint32_t b = w[k + 1]; out[k] = (a >> sh) | (b << (32 - sh)); a = b; }
}
static inline uint32_t avg2(uint32_t a, uint32_t b) { return (a | b) - (((a ^ b) & 0xFEFEFEFEu) >> 1); }   /* (a+b+1)>>1 */
static inline uint32_t avg4(uint32_t a, uint32_t b, uint32_t c, uint32_t d) {                         /* (a+b+c+d+2)>>2 */
    uint32_t lo = (a & 0x03030303u) + (b & 0x03030303u) + (c & 0x03030303u) + (d & 0x03030303u) + 0x02020202u;
    uint32_t hi = ((a >> 2) & 0x3F3F3F3Fu) + ((b >> 2) & 0x3F3F3F3Fu) + ((c >> 2) & 0x3F3F3F3Fu) + ((d >> 2) & 0x3F3F3F3Fu);
    return hi + ((lo >> 2) & 0x03030303u);
}
static void mc_put(uint8_t *dst, const uint8_t *src, int stride, int n, int hx, int hy) {
    uint32_t A[4], B[4], C[4], D[4], *o;
    int nw = n >> 2, y, k;
    switch (hx | hy << 1) {
    case 0:
        for (y = 0; y < n; y++, dst += stride, src += stride) row_words(src, (uint32_t *)dst, nw);
        break;
    case 1:
        for (y = 0; y < n; y++, dst += stride, src += stride) {
            row_words(src, A, nw); row_words(src + 1, B, nw);
            for (o = (uint32_t *)dst, k = 0; k < nw; k++) o[k] = avg2(A[k], B[k]);
        }
        break;
    case 2:
        row_words(src, A, nw);
        for (y = 0; y < n; y++, dst += stride, src += stride) {
            row_words(src + stride, B, nw);
            for (o = (uint32_t *)dst, k = 0; k < nw; k++) { o[k] = avg2(A[k], B[k]); A[k] = B[k]; }
        }
        break;
    default:
        row_words(src, A, nw); row_words(src + 1, B, nw);
        for (y = 0; y < n; y++, dst += stride, src += stride) {
            row_words(src + stride, C, nw); row_words(src + stride + 1, D, nw);
            for (o = (uint32_t *)dst, k = 0; k < nw; k++) { o[k] = avg4(A[k], B[k], C[k], D[k]); A[k] = C[k]; B[k] = D[k]; }
        }
        break;
    }
}
static inline int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
/* predict macroblock (mbx, mby) of cur from ref with luma vector (mvx, mvy) in half-pels */
static void mc_mb(m1v_dec *d, int mbx, int mby, int mvx, int mvy) {
    const m1v_frame *ref = &d->fr[d->cur ^ 1], *cur = &d->fr[d->cur];
    int ys = d->mbw * 16, cs = d->mbw * 8, W = d->mbw * 16, H = d->mbh * 16;
    int hx = mvx & 1, hy = mvy & 1;
    int sx = clampi(mbx * 16 + (mvx >> 1), 0, W - 16 - hx), sy = clampi(mby * 16 + (mvy >> 1), 0, H - 16 - hy);
    int cx = mvx / 2, cy = mvy / 2, chx = cx & 1, chy = cy & 1;
    int csx = clampi(mbx * 8 + (cx >> 1), 0, W / 2 - 8 - chx), csy = clampi(mby * 8 + (cy >> 1), 0, H / 2 - 8 - chy);
    mc_put(cur->y + mby * 16 * ys + mbx * 16, ref->y + sy * ys + sx, ys, 16, hx, hy);
    mc_put(cur->cb + mby * 8 * cs + mbx * 8, ref->cb + csy * cs + csx, cs, 8, chx, chy);
    mc_put(cur->cr + mby * 8 * cs + mbx * 8, ref->cr + csy * cs + csx, cs, 8, chx, chy);
}

/* ---------------- block decode ---------------- */
/* returns last zigzag index written (0 = DC only), -1 on error */
static int dec_block(m1v_dec *d, int comp, int intra) {
    int16_t *blk = d->blk;
    const uint8_t *q = intra ? d->intra_q : d->nonintra_q;
    int i, qs = d->qscale, last = 0;
    if (intra) {
        int size, diff = 0;
        uint16_t e;
        br_fill(d);
        if (comp < 4) e = t_dcl[br_peek(d, 7)]; else e = t_dcc[br_peek(d, 8)];
        if (!T_LEN(e)) return -1;
        br_skip(d, T_LEN(e));
        size = e & 0xFF;
        if (size) {
            diff = (int)br_get(d, size);
            if (!(diff & (1 << (size - 1)))) diff -= (1 << size) - 1;
        }
        {
            int pi = comp < 4 ? 0 : comp - 3;
            d->dc_pred[pi] += diff;
            blk[0] = (int16_t)(d->dc_pred[pi] * 8);
        }
        i = 0;
    } else {
        i = -1;
        br_fill(d);
        if (br_peek(d, 1)) {   /* first coefficient "1s": run 0, level +-1 */
            int lev, v;
            br_skip(d, 1);
            lev = br_peek(d, 1) ? -1 : 1;
            br_skip(d, 1);
            v = ((2 + 1) * qs * q[0]) >> 4;
            if (!(v & 1)) v -= 1;
            blk[0] = (int16_t)(lev < 0 ? -v : v);
            i = 0;
        }
    }
    for (;;) {
        uint32_t v, e;
        int run, lev, a, val, pos;
        br_fill(d);
        v = br_peek(d, 16);
        e = v >= 0x400 ? t_dct1[v >> 8] : t_dct2[v & 0x3FF];
        if (!(e >> 16)) return -1;
        br_skip(d, (e >> 16) & 31);
        if (e & DCT_EOB) break;
        if (e & DCT_ESC) {
            br_fill(d);
            run = (int)br_get(d, 6);
            lev = (int)br_get(d, 8);
            if (lev == 0) lev = (int)br_get(d, 8);
            else if (lev == 128) lev = (int)br_get(d, 8) - 256;
            else if (lev > 128) lev -= 256;
        } else {
            run = (e >> 8) & 0xFF;
            lev = e & 0xFF;
            if (br_get1(d)) lev = -lev;
        }
        i += run + 1;
        if (i > 63) return -1;
        pos = m1v_zigzag[i];
        a = lev < 0 ? -lev : lev;
        if (intra) val = (a * qs * q[pos]) >> 3;
        else val = ((2 * a + 1) * qs * q[pos]) >> 4;
        if (!(val & 1) && val) val -= 1;
        if (lev < 0) { if (val > 2048) val = 2048; val = -val; }
        else if (val > 2047) val = 2047;
        blk[pos] = (int16_t)val;
        last = i;
    }
    d->st.blocks++;
    /* "DC only" means only position 0 can be nonzero */
    return (last == 0 && (intra || i <= 0)) ? 0 : (last ? last : 1);
}

/* ---------------- macroblocks / slices ---------------- */
static void emit_rows(m1v_dec *d, int upto) {
    while (d->rows_done < upto) {
        if (d->emit && d->row_cb) d->row_cb(d->row_ctx, d, &d->fr[d->cur], d->rows_done);
        d->rows_done++;
    }
}
/* MBs in [d->next_mb, upto) were not coded: P -> copy from the reference (zero vector), I -> left as is */
static void skip_mbs(m1v_dec *d, int upto) {
    while (d->next_mb < upto) {
        int a = d->next_mb, mbx = a % d->mbw, mby = a / d->mbw;
        emit_rows(d, mby);
        if (d->ptype == 2) mc_mb(d, mbx, mby, 0, 0);
        d->st.skipped_mbs++;
        d->next_mb++;
    }
}
static int mv_comp(m1v_dec *d, int pred) {
    uint16_t e;
    int code, delta, rs = d->fcode - 1, f, val;
    br_fill(d);
    e = t_mv[br_peek(d, 10)];
    if (!T_LEN(e)) return pred;
    br_skip(d, T_LEN(e));
    code = e & 0xFF;
    if (!code) return pred;
    if (br_get1(d)) code = -code;
    delta = (((code < 0 ? -code : code) - 1) << rs) + (rs ? (int)br_get(d, rs) : 0) + 1;
    if (code < 0) delta = -delta;
    f = 1 << rs;
    val = pred + delta;
    if (val > 16 * f - 1) val -= 32 * f;
    else if (val < -16 * f) val += 32 * f;
    return val;
}

static void dec_slice(m1v_dec *d, int row) {
    int addr = row * d->mbw - 1, total = d->mbw * d->mbh, first = 1;
    int ys = d->mbw * 16, cs = d->mbw * 8;
    if (row >= d->mbh) { d->st.errors++; return; }
    d->qscale = (int)br_get(d, 5);
    while (br_get1(d)) br_get(d, 8);
    d->dc_pred[0] = d->dc_pred[1] = d->dc_pred[2] = 128;
    d->mvp_x = d->mvp_y = 0;
    d->st.slices++;
    for (;;) {
        int incr = 0, type, mbx, mby, cbp, b, mvx = 0, mvy = 0;
        uint16_t e;
        m1v_frame *cur;
        br_fill(d);
        if (br_peek(d, 23) == 0) break;   /* next start code / end of data */
        for (;;) {
            br_fill(d);
            e = t_mba[br_peek(d, 11)];
            if (!T_LEN(e)) { d->st.errors++; return; }
            br_skip(d, T_LEN(e));
            if ((e & 0xFF) == 35) continue;
            if ((e & 0xFF) == 34) { incr += 33; continue; }
            incr += e & 0xFF;
            break;
        }
        if (first) {
            addr += incr;
            first = 0;
            if (addr < d->next_mb || addr >= total) { d->st.errors++; return; }
            skip_mbs(d, addr);   /* gap before this slice */
        } else {
            if (incr > 1) {
                if (d->ptype != 2 || addr + incr >= total) { d->st.errors++; return; }
                d->next_mb = addr + 1;
                skip_mbs(d, addr + incr);
                d->dc_pred[0] = d->dc_pred[1] = d->dc_pred[2] = 128;
                d->mvp_x = d->mvp_y = 0;
            }
            addr += incr;
            if (addr >= total) { d->st.errors++; return; }
        }
        mbx = addr % d->mbw; mby = addr / d->mbw;
        emit_rows(d, mby);
        /* macroblock_type: 1 quant, 2 forward MV, 4 pattern, 8 intra */
        br_fill(d);
        if (d->ptype == 1) {
            if (br_peek(d, 1)) { br_skip(d, 1); type = 8; }
            else if (br_peek(d, 2) == 1) { br_skip(d, 2); type = 9; }
            else { d->st.errors++; return; }
        } else {
            uint32_t v = br_peek(d, 6);
            if (v & 0x20) { br_skip(d, 1); type = 6; }
            else if (v & 0x10) { br_skip(d, 2); type = 4; }
            else if (v & 0x08) { br_skip(d, 3); type = 2; }
            else if ((v >> 1) == 3) { br_skip(d, 5); type = 8; }
            else if ((v >> 1) == 2) { br_skip(d, 5); type = 7; }
            else if ((v >> 1) == 1) { br_skip(d, 5); type = 5; }
            else if (v == 1) { br_skip(d, 6); type = 9; }
            else { d->st.errors++; return; }
        }
        if (type & 1) d->qscale = (int)br_get(d, 5);
        cur = &d->fr[d->cur];
        if (type & 8) {
            d->mvp_x = d->mvp_y = 0;
            for (b = 0; b < 6; b++) {
                int last = dec_block(d, b, 1);
                uint8_t *dst;
                int st;
                if (last < 0) { d->st.errors++; return; }
                if (b < 4) { dst = cur->y + (mby * 16 + (b >> 1) * 8) * ys + mbx * 16 + (b & 1) * 8; st = ys; }
                else { dst = (b == 4 ? cur->cb : cur->cr) + mby * 8 * cs + mbx * 8; st = cs; }
                blk_put(d, last, dst, st);
            }
        } else {
            d->dc_pred[0] = d->dc_pred[1] = d->dc_pred[2] = 128;
            if (type & 2) {
                d->mvp_x = mv_comp(d, d->mvp_x);
                d->mvp_y = mv_comp(d, d->mvp_y);
                mvx = d->fullpel ? d->mvp_x * 2 : d->mvp_x;
                mvy = d->fullpel ? d->mvp_y * 2 : d->mvp_y;
            } else {
                d->mvp_x = d->mvp_y = 0;
            }
            mc_mb(d, mbx, mby, mvx, mvy);
            cbp = 0;
            if (type & 4) {
                br_fill(d);
                e = t_cbp[br_peek(d, 9)];
                if (!T_LEN(e)) { d->st.errors++; return; }
                br_skip(d, T_LEN(e));
                cbp = e & 0xFF;
            }
            for (b = 0; b < 6; b++) {
                int last;
                uint8_t *dst;
                int st;
                if (!(cbp & (32 >> b))) continue;
                last = dec_block(d, b, 0);
                if (last < 0) { d->st.errors++; return; }
                if (b < 4) { dst = cur->y + (mby * 16 + (b >> 1) * 8) * ys + mbx * 16 + (b & 1) * 8; st = ys; }
                else { dst = (b == 4 ? cur->cb : cur->cr) + mby * 8 * cs + mbx * 8; st = cs; }
                blk_add(d, last, dst, st);
            }
        }
        d->st.mbs++;
        d->next_mb = addr + 1;
    }
}

/* ---------------- headers / API ---------------- */
static int parse_seq(m1v_dec *d, int *w, int *h, int *rate) {
    int i;
    *w = (int)br_get(d, 12);
    *h = (int)br_get(d, 12);
    br_get(d, 4);
    *rate = (int)br_get(d, 4);
    br_get(d, 18); br_get(d, 1); br_get(d, 10); br_get(d, 1);
    if (br_get1(d)) for (i = 0; i < 64; i++) d->intra_q[m1v_zigzag[i]] = (uint8_t)br_get(d, 8);
    else memcpy(d->intra_q, m1v_default_intra_q, 64);
    if (br_get1(d)) for (i = 0; i < 64; i++) d->nonintra_q[m1v_zigzag[i]] = (uint8_t)br_get(d, 8);
    else memset(d->nonintra_q, 16, 64);
    return (*w > 0 && *h > 0) ? 0 : -1;
}

int m1v_probe(const uint8_t *p, size_t n, int *w, int *h, int *rate) {
    m1v_dec t;
    size_t pos = 0;
    for (;;) {
        long o = m1v_find_sc(p + pos, n - pos);
        if (o < 0) return -1;
        pos += (size_t)o;
        if (p[pos + 3] == 0xB3) break;
        pos += 4;
    }
    memset(&t, 0, sizeof t);
    br_init(&t, p + pos + 4, p + n);
    return parse_seq(&t, w, h, rate);
}

size_t m1v_mem_size(int w, int h) {
    size_t mbw = (size_t)(w + 15) / 16, mbh = (size_t)(h + 15) / 16;
    return 2 * (mbw * mbh * 384) + 64 + sizeof *tab;   /* + alignment and the aligned over-read of row_words at the plane end */
}

int m1v_init(m1v_dec *d, int w, int h, void *mem) {
    uint8_t *m = (uint8_t *)(((uintptr_t)mem + 31) & ~(uintptr_t)31);
    size_t ysz, csz;
    int k;
    memset(d, 0, sizeof *d);
    d->width = w; d->height = h;
    d->mbw = (w + 15) / 16; d->mbh = (h + 15) / 16;
    ysz = (size_t)d->mbw * d->mbh * 256; csz = ysz / 4;
    for (k = 0; k < 2; k++) {
        d->fr[k].y = m; m += ysz;
        d->fr[k].cb = m; m += csz;
        d->fr[k].cr = m; m += csz;
        memset(d->fr[k].y, 16, ysz);
        memset(d->fr[k].cb, 128, csz * 2);
    }
    tab = (struct m1v_tab *)(m + 32);        /* + 32: the over-read at the last plane's end */
    build_tables();
    memcpy(d->intra_q, m1v_default_intra_q, 64);
    memset(d->nonintra_q, 16, 64);
    return 0;
}

int m1v_decode(m1v_dec *d, const uint8_t *p, size_t n, int emit) {
    size_t pos = 0;
    int active = 0, skip = 0, got = 0;
    for (;;) {
        long o = m1v_find_sc(p + pos, n - pos), nx;
        size_t s, ue;
        int code;
        if (o < 0) break;
        s = pos + (size_t)o;
        code = p[s + 3];
        nx = s + 4 < n ? m1v_find_sc(p + s + 4, n - s - 4) : -1;
        ue = nx < 0 ? n : s + 4 + (size_t)nx;
        br_init(d, p + s + 4, p + ue);
        if (code == 0xB3) {
            int w, h, r;
            if (parse_seq(d, &w, &h, &r) || (w + 15) / 16 != d->mbw || (h + 15) / 16 != d->mbh) { d->st.errors++; return -1; }
            d->rate_code = r; d->have_seq = 1;
        } else if (code == 0x00) {
            if (active) break;   /* caller passed more than one picture: stop before the second */
            d->temporal_ref = (int)br_get(d, 10);
            d->ptype = (int)br_get(d, 3);
            br_get(d, 16);
            if (d->ptype == 2 || d->ptype == 3) { d->fullpel = (int)br_get1(d); d->fcode = (int)br_get(d, 3); }
            if (d->ptype == 3) br_get(d, 4);
            if (d->ptype < 1 || d->ptype > 2 || (d->ptype == 2 && (!d->have_ref || d->fcode < 1))) {
                if (d->ptype == 3) d->st.skipped_b++; else d->st.errors++;
                skip = 1;
            } else {
                active = 1;
                d->next_mb = 0; d->rows_done = 0;
                d->emit = emit;
            }
        } else if (code >= 0x01 && code <= 0xAF) {
            if (active && !skip) dec_slice(d, code - 1);
        } else if (code == 0xB2) {   /* user data: the dummy-movie marker */
            static const char mk[] = "DCMV:video-only";
            if (ue - (s + 4) >= sizeof mk - 1 && !memcmp(p + s + 4, mk, sizeof mk - 1)) d->video_only = 1;
        }
        pos = ue;
        if (pos >= n) break;
    }
    if (active) {
        skip_mbs(d, d->mbw * d->mbh);
        emit_rows(d, d->mbh);
        d->st.pics++;
        if (d->ptype == 1) d->st.ipics++; else d->st.ppics++;
        d->cur ^= 1;
        d->have_ref = 1;
        got = 1;
    }
    return got;
}

#ifdef M1V_BENCH
/* Per-primitive timing for tests/movie (ns per call, caller's clock): full IDCT + put, DC-only put,
 * half-pel MC 16x16 (fullpel aligned / h / hv), and VLC decode of a coded block. */
void m1v_microbench(m1v_dec *d, uint64_t (*clk_ns)(void), uint32_t out[6]) {
    static const int16_t sample[8] = { 120, -35, 22, 9, -14, 6, -3, 2 };
    uint8_t *dst = d->fr[d->cur].y, *src = d->fr[d->cur ^ 1].y;
    int ys = d->mbw * 16, i, k;
    uint64_t t;
    const int N = 4000;
    t = clk_ns();
    for (i = 0; i < N; i++) { for (k = 0; k < 8; k++) d->blk[m1v_zigzag[k * 3]] = sample[k]; blk_put(d, 9, dst + 64, ys); }
    out[0] = (uint32_t)((clk_ns() - t) / N);
    t = clk_ns();
    for (i = 0; i < N; i++) { d->blk[0] = 800; blk_put(d, 0, dst + 64, ys); }
    out[1] = (uint32_t)((clk_ns() - t) / N);
    t = clk_ns();
    for (i = 0; i < N; i++) mc_put(dst + 16 * ys + 32, src + 16 * ys + 32, ys, 16, 0, 0);
    out[2] = (uint32_t)((clk_ns() - t) / N);
    t = clk_ns();
    for (i = 0; i < N; i++) mc_put(dst + 16 * ys + 32, src + 16 * ys + 33, ys, 16, 1, 0);
    out[3] = (uint32_t)((clk_ns() - t) / N);
    t = clk_ns();
    for (i = 0; i < N; i++) mc_put(dst + 16 * ys + 32, src + 16 * ys + 33, ys, 16, 1, 1);
    out[4] = (uint32_t)((clk_ns() - t) / N);
    t = clk_ns();
    for (i = 0; i < N; i++) { int16_t r[64]; for (k = 0; k < 8; k++) d->blk[m1v_zigzag[k * 3]] = sample[k]; idct8x8(d->blk, r); }
    out[5] = (uint32_t)((clk_ns() - t) / N);
}
#endif
