/* COLD.BIN page compression (integration17; dc_lzp.h): decoder and page reader.
 *
 * Why: a code page-in is one 32-sector GD-ROM read, ~39 ms per 64 KiB in flycast (g62: 18-21 page-ins/s at night, the
 * drive 82% busy, the CPU 76% idle waiting for it; flycast's drive: ~7.75 ms per command + ~0.92 ms per sector). Fewer
 * sectors per page-in = a shorter wait; the decode is short next to the read (docs/MEMORY_FIT.md section 12b). DEFLATE
 * pages (DCC1, section 12) were removed because inflate took ~21 ms per page; this codec is LZ4's sequence format with
 * no entropy stage, decoded with plain copies.
 *
 * Block format (LZ4 sequences, no frame, no end-of-block rules): token = literal length (high nibble) | match length - 4
 * (low nibble), 15 = continued by bytes until one < 255; the literals; then (unless the block ends after the literals)
 * a 16-bit little-endian offset (1..65535, into this page's output) and the match. Only page-local references.
 *
 * In place: the page's compressed sectors are read into the END of its own frame and decoded towards its start; the
 * frame is exactly 64 KiB (the next frame holds live code), so the decoder never writes past out + olen (exact copies,
 * no wild copy). The packer (src/mem/tools/coldlz.c) stores a page compressed only if every sequence that starts before
 * the block's last DC_LZP_SIDE bytes leaves its output below the next unread input byte; the decoder moves those last
 * bytes to a stack buffer before it reads them. No byte is overwritten before it is read; no 64 KiB staging buffer. */
#include "dc_lzp.h"
#include "../pvr/dc_stats.h"
#include <string.h>

/* forward copy, two bytes per step (each pair is loaded before it is stored): exact for d <= s (literals in place, the
 * output below the input) and for d >= s + 2 (matches with offset >= 2, the pattern repeats); library memcpy only for
 * long disjoint runs (flycast: 2.80 ms per page against 3.00 ms with memcpy / memmove for every copy) */
static inline void cpy2(uint8_t *d, const uint8_t *s, uint32_t n) {
    if (n & 1) *d++ = *s++;
    for (n >>= 1; n; n--) { uint8_t a = s[0], b = s[1]; d[0] = a; d[1] = b; d += 2; s += 2; }
}

int dc_lzp_decode(uint8_t *out, uint32_t olen, const uint8_t *in, uint32_t ilen, uint8_t *side) {
    uint8_t *op = out, *const oend = out + olen;
    const uint8_t *ip = in, *iend = in + ilen;
    const uint8_t *stop = side && ilen > DC_LZP_SIDE ? iend - DC_LZP_SIDE : NULL;
    if (side && !stop) { memcpy(side, in, ilen); ip = side; iend = side + ilen; }
    for (;;) {
        if (stop && ip >= stop) {   /* in place: the last input bytes to side before the output can reach them */
            uint32_t n = (uint32_t)(iend - ip);
            memcpy(side, ip, n); ip = side; iend = side + n; stop = NULL;
        }
        if (ip >= iend) break;
        uint32_t t = *ip++, L = t >> 4;
        if (L == 15) { uint32_t b; do { if (ip >= iend) return -1; b = *ip++; L += b; } while (b == 255); }
        if (L > (uint32_t)(iend - ip) || L > (uint32_t)(oend - op)) return -1;
        if (L >= 32 && (op + L <= ip || ip + L <= op)) memcpy(op, ip, L);   /* disjoint */
        else cpy2(op, ip, L);                                                /* short, or in place: op <= ip */
        op += L; ip += L;
        if (ip >= iend) break;              /* the block ends with literals */
        if (iend - ip < 2) return -1;
        uint32_t off = ip[0] | (uint32_t)ip[1] << 8, M = t & 15;
        ip += 2;
        if (M == 15) { uint32_t b; do { if (ip >= iend) return -1; b = *ip++; M += b; } while (b == 255); }
        M += 4;
        if (!off || off > (uint32_t)(op - out) || M > (uint32_t)(oend - op)) return -1;
        const uint8_t *m = op - off;
        if (off >= M && M >= 32) memcpy(op, m, M);
        else if (off >= 2) cpy2(op, m, M);  /* overlapping (off < M): the forward copy repeats the pattern */
        else memset(op, *m, M);             /* offset 1: a run of one byte */
        op += M;
    }
    return op == oend ? 0 : -1;
}

#ifndef DC_LZP_HOST
#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>
#include <arch/timer.h>

dc_lzp_stats_t dc_lzp_stats;
static dc_lzp_ent *idx;               /* NULL: the plain image */
static uint32_t npg, psize;

static uint32_t page_len(uint32_t p) { return psize - p * DC_LZP_PAGE < DC_LZP_PAGE ? psize - p * DC_LZP_PAGE : DC_LZP_PAGE; }
static uint32_t page_sct(uint32_t p) { return idx ? idx[p].sct : p * (DC_LZP_PAGE / 2048); }
static uint32_t page_nsct(uint32_t p) { return ((idx ? idx[p].info & ~DC_LZP_RAW : page_len(p)) + 2047) / 2048; }
static int page_raw(uint32_t p) { return !idx || (idx[p].info & DC_LZP_RAW); }

static int rd(const dc_disc_file *f, uint32_t sct, uint32_t nsct, void *buf, int urgent) {
    dc_disc_req r;
    memset(&r, 0, sizeof r);
    r.lba = f->lba + sct; r.nsct = nsct; r.buf = buf;
    if (dc_disc_submit(&r, urgent) == 0) return dc_disc_wait(&r);
    return dc_disc_read(f, sct, nsct, buf);   /* no reader thread: synchronous path */
}

int dc_lzp_open(const dc_disc_file *f, uint32_t plain_size) {
    free(idx); idx = NULL; npg = (plain_size + DC_LZP_PAGE - 1) / DC_LZP_PAGE; psize = plain_size;
    if (f->size == plain_size) return 0;   /* the plain image */
    uint8_t *b = memalign(32, 2048);
    if (!b || f->size < 2048 || dc_disc_read(f, 0, 1, b) != 0) { free(b); return -1; }
    dc_lzp_hdr h;
    memcpy(&h, b, sizeof h);
    if (h.magic != DC_LZP_MAGIC || h.plain_size != plain_size || h.npages != npg || !h.hdr_sct
        || h.hdr_sct * 2048u < sizeof h + npg * sizeof *idx || h.hdr_sct > 8) { free(b); return -1; }
    if (h.hdr_sct > 1) {
        free(b);
        if (!(b = memalign(32, h.hdr_sct * 2048u)) || dc_disc_read(f, 0, h.hdr_sct, b) != 0) { free(b); return -1; }
    }
    idx = malloc(npg * sizeof *idx);
    if (idx) memcpy(idx, b + sizeof h, npg * sizeof *idx);
    free(b);
    if (!idx) return -1;
    /* pages back to back from the header on, each within a frame, the last one inside the file */
    uint32_t s = h.hdr_sct;
    for (uint32_t p = 0; p < npg; p++) {
        uint32_t cs = idx[p].info & ~DC_LZP_RAW;
        if (idx[p].sct != s || !cs || cs > page_len(p) || ((idx[p].info & DC_LZP_RAW) && cs != page_len(p))) break;
        s += page_nsct(p);
        if (p == npg - 1 && s * 2048u <= ((f->size + 2047) & ~2047u)) return 1;
    }
    free(idx); idx = NULL;
    return -1;
}

static int decode(uint32_t p, uint8_t *frame, const uint8_t *in, uint8_t *side) {
    uint32_t cs = idx[p].info, len = page_len(p);
    uint64_t t0 = (DC_STAT_NS() / 1000);
    if (dc_lzp_decode(frame, len, in, cs, side) != 0) { printf("cold: lzp: page %lu corrupt\n", (unsigned long)p); return -1; }
    dc_lzp_stats.dec_us += (uint32_t)((DC_STAT_NS() / 1000) - t0);
    dc_lzp_stats.pages++;
    return 0;
}

/* where a page's sectors go: a plain page straight into place, a compressed one at the frame's end */
static uint8_t *page_dst(uint32_t page, uint8_t *fr) { return page_raw(page) ? fr : fr + DC_LZP_PAGE - page_nsct(page) * 2048; }
uint32_t dc_lzp_packed(uint32_t page) { return page < npg && !page_raw(page) ? page_nsct(page) : 0; }
void (*dc_lzp_got)(uint32_t page, const uint8_t *data, uint32_t bytes);
int dc_lzp_page_finish(uint32_t page, void *frame) {
    if (dc_lzp_got && !page_raw(page)) dc_lzp_got(page, page_dst(page, frame), page_nsct(page) * 2048);
    dc_lzp_stats.sct += page_nsct(page); dc_lzp_stats.plain_sct += (page_len(page) + 2047) / 2048;
    return dc_lzp_page_unpack(page, frame);
}
int dc_lzp_page_unpack(uint32_t page, void *frame) {
    uint8_t *fr = frame;
    uint32_t len = page_len(page), nsct = page_nsct(page), end = len;
    if (page_raw(page)) { dc_lzp_stats.raw++; end = nsct * 2048; }
    else {
        uint8_t side[DC_LZP_SIDE] __attribute__((aligned(4)));
        if (decode(page, fr, fr + DC_LZP_PAGE - idx[page].info, side) != 0) return -1;
    }
    if (end < DC_LZP_PAGE) memset(fr + end, 0, DC_LZP_PAGE - end);
    return (int)nsct;
}
int dc_lzp_page_submit(const dc_disc_file *f, uint32_t page, void *frame, dc_disc_req *r) {
    if (page >= npg) return -1;
    memset(r, 0, sizeof *r);
    r->lba = f->lba + page_sct(page); r->nsct = page_nsct(page); r->buf = page_dst(page, frame); r->opt = 1;   /* (a read-ahead) */
    return dc_disc_submit(r, DC_DISC_AHEAD);
}
int dc_lzp_read_page(const dc_disc_file *f, uint32_t page, void *frame, int urgent) {
    if (page >= npg || rd(f, page_sct(page), page_nsct(page), page_dst(page, frame), urgent) != 0) return -1;
    return dc_lzp_page_finish(page, frame);
}

uint32_t dc_lzp_read_pages(const dc_disc_file *f, uint32_t first, uint32_t n, uint8_t *stage, uint32_t stage_size,
                           uint8_t *frame, void (*put)(uint32_t page, const uint8_t *data, void *u), void *u) {
    uint32_t done = 0, cap = stage_size / 2048;
    if (first >= npg) return 0;
    if (n > npg - first) n = npg - first;
    while (done < n) {
        uint32_t p0 = first + done, k = 0, ns = 0;
        while (done + k < n && ns + page_nsct(p0 + k) <= cap) ns += page_nsct(p0 + k++);   /* contiguous on disc */
        if (!k || dc_disc_read(f, page_sct(p0), ns, stage) != 0) return done;
        const uint8_t *b = stage;
        for (uint32_t i = 0; i < k; i++) {
            uint32_t p = p0 + i, len = page_len(p), pn = page_nsct(p);
            dc_lzp_stats.sct += pn; dc_lzp_stats.plain_sct += (len + 2047) / 2048;
            if (page_raw(p) && len == DC_LZP_PAGE) { dc_lzp_stats.raw++; put(p, b, u); b += pn * 2048; continue; }
            if (page_raw(p)) { memcpy(frame, b, len); dc_lzp_stats.raw++; }
            else if (decode(p, frame, b + pn * 2048 - idx[p].info, NULL) != 0) return done + i;
            if (len < DC_LZP_PAGE) memset(frame + len, 0, DC_LZP_PAGE - len);
            put(p, frame, u);
            b += pn * 2048;
        }
        done += k;
    }
    return done;
}
#endif
