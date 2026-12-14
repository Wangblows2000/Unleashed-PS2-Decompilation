/* COLD.BIN packer (integration17): the plain .cold image (coldpack.py) -> "CLZ1" pages (src/mem/dc_lzp.h).
 * Host tool, built by the Makefile (cc -O2). usage: coldlz PLAIN OUT
 * Each 64 KiB page is LZ-compressed on its own (LZ4 sequence format: hash chains, the smaller of a lazy and an optimal
 * parse) and kept only if it saves at least one sector and is safe in place: inplace_ok (no sequence before the last
 * DC_LZP_SIDE input bytes writes output at or past its next unread input byte), then the SH-4 decoder itself
 * (src/mem/dc_lzp.c) run on the reader's frame layout (block at the end of a poisoned 64 KiB frame with guard bytes
 * after it: exact output, guard intact) and out of place. Otherwise the page is stored plain (32 sectors).
 * Prints the ratio. Deterministic: same input, same output. */
#define DC_LZP_HOST 1
#include "../dc_lzp.c"
#include <stdio.h>
#include <stdlib.h>

#define PAGE DC_LZP_PAGE
#define HB 16
#define DEPTH 512
#define NICE 192   /* a match this long ends the search (runs of one byte or pattern: no quadratic chain walks) */
static int32_t head[1 << HB], prev_[PAGE];

static uint32_t h4(const uint8_t *p) { uint32_t v = p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; return (v * 2654435761u) >> (32 - HB); }

typedef struct { uint8_t *b; uint32_t n; } outb;
static void put(outb *o, uint8_t c) { o->b[o->n++] = c; }
static void putlen(outb *o, uint32_t v) { while (v >= 255) { put(o, 255); v -= 255; } put(o, (uint8_t)v); }

/* longest match for position i among earlier positions (hash chain), at least 4 bytes */
static uint32_t best(const uint8_t *s, uint32_t n, uint32_t i, uint32_t *off) {
    uint32_t bl = 0;
    if (i + 4 > n) return 0;
    int32_t j = head[h4(s + i)];
    for (int d = 0; j >= 0 && d < DEPTH; d++, j = prev_[j]) {
        uint32_t l = 0;
        while (i + l < n && s[j + l] == s[i + l]) l++;
        if (l > bl) { bl = l; *off = i - (uint32_t)j; if (i + l == n || l >= NICE) break; }
    }
    return bl >= 4 ? bl : 0;
}
static void ins(const uint8_t *s, uint32_t n, uint32_t i) {
    if (i + 4 > n) return;
    uint32_t h = h4(s + i); prev_[i] = head[h]; head[h] = (int32_t)i;
}
static void emit(outb *o, const uint8_t *lit, uint32_t L, uint32_t M, uint32_t off) {   /* M = 0: literals only */
    uint32_t ml = M ? M - 4 : 0;
    put(o, (uint8_t)((L >= 15 ? 15 : L) << 4 | (ml >= 15 ? 15 : ml)));
    if (L >= 15) putlen(o, L - 15);
    memcpy(o->b + o->n, lit, L); o->n += L;
    if (!M) return;
    put(o, (uint8_t)off); put(o, (uint8_t)(off >> 8));
    if (ml >= 15) putlen(o, ml - 15);
}
/* optimal parse under the LZ4 byte cost (a literal 1 byte, its run's token and length bytes when a run starts / grows
 * past 15; a match 3 bytes + its length bytes), matches from the hash chains (every length 4..longest; a match of
 * NICE or more bytes: lengths 4..NICE-1 and the whole match, and no match search inside it) */
static uint32_t cost_[PAGE + 1], from_[PAGE + 1], moff_[PAGE + 1], lrun_[PAGE + 1];
static uint32_t lenbytes(uint32_t v) { return v >= 15 ? 1 + (v - 15) / 255 : 0; }
static uint32_t compress_opt(const uint8_t *s, uint32_t n, uint8_t *dst) {
    for (int k = 0; k < (1 << HB); k++) head[k] = -1;
    for (uint32_t i = 0; i <= n; i++) cost_[i] = 0xFFFFFFFFu;
    cost_[0] = 0; lrun_[0] = 0;
    uint32_t skip = 0;
    for (uint32_t i = 0; i < n; i++) {
        if (cost_[i] != 0xFFFFFFFFu) {
            /* literal: one byte, plus a token when a run starts, plus a length byte at 15 and every 255 more */
            uint32_t r = lrun_[i], c = cost_[i] + 1 + (r == 0) + (lenbytes(r + 1) > lenbytes(r));
            if (c < cost_[i + 1]) { cost_[i + 1] = c; from_[i + 1] = i; moff_[i + 1] = 0; lrun_[i + 1] = r + 1; }
            if (i + 4 <= n && i >= skip) {
                int32_t j = head[h4(s + i)];
                uint32_t bestl = 0;
                for (int d = 0; j >= 0 && d < DEPTH; d++, j = prev_[j]) {
                    uint32_t l = 0;
                    while (i + l < n && s[j + l] == s[i + l]) l++;
                    if (l <= bestl || l < 4) continue;
                    for (uint32_t m = bestl < 4 ? 4 : bestl + 1; m <= l; m++) {
                        if (m >= NICE && m < l) m = l;
                        /* the match ends the run: its token was counted with the run (r > 0) or is counted here */
                        uint32_t mc = cost_[i] + (r == 0) + 2 + lenbytes(m - 4);
                        if (mc < cost_[i + m]) { cost_[i + m] = mc; from_[i + m] = i; moff_[i + m] = i - (uint32_t)j; lrun_[i + m] = 0; }
                    }
                    bestl = l;
                    if (l >= NICE) { skip = i + l; break; }
                    if (i + l == n) break;
                }
            }
        }
        ins(s, n, i);
    }
    /* walk back: steps (literal or match) into sequences */
    static uint32_t st[PAGE + 1]; uint32_t ns = 0;
    for (uint32_t i = n; i > 0; i = from_[i]) st[ns++] = i;
    outb o = { dst, 0 };
    uint32_t pos = 0, a = 0;
    while (ns) {
        uint32_t e = st[--ns];
        if (moff_[e]) { emit(&o, s + a, pos - a, e - pos, moff_[e]); a = e; }
        pos = e;
    }
    if (a < n || !o.n) emit(&o, s + a, n - a, 0, 0);
    return o.n;
}
static uint32_t compress(const uint8_t *s, uint32_t n, uint8_t *dst) {
    outb o = { dst, 0 };
    for (int k = 0; k < (1 << HB); k++) head[k] = -1;
    uint32_t i = 0, a = 0;   /* a: first pending literal */
    while (i < n) {
        uint32_t off = 0, l = best(s, n, i, &off);
        if (l) {   /* lazy: a longer match one byte later wins */
            uint32_t off2 = 0, l2;
            ins(s, n, i);
            l2 = best(s, n, i + 1, &off2);
            if (l2 > l + 1) { i++; continue; }
            emit(&o, s + a, i - a, l, off);
            for (uint32_t k = 1; k < l; k++) ins(s, n, i + k);
            i += l; a = i;
        } else { ins(s, n, i); i++; }
    }
    if (a < n || !o.n) emit(&o, s + a, n - a, 0, 0);
    return o.n;
}

/* in-place safety of one block, from its sequence positions alone (the decoder's order: token, length bytes, literals,
 * offset, length bytes, match): output [0, op) and input [ip, PAGE) in one 64 KiB frame; once fewer than DC_LZP_SIDE
 * input bytes remain at a sequence start the decoder reads them from its side buffer (no constraint after that).
 * Each literal copy needs op <= ip (a forward copy downwards), each match must end at or below the next unread byte (or be
 * the block's last sequence). */
static int inplace_ok(const uint8_t *blk, uint32_t cs, uint32_t olen) {
    uint32_t ip = PAGE - cs, op = 0, stop = cs > DC_LZP_SIDE ? PAGE - DC_LZP_SIDE : ip;
    const uint8_t *b = blk - ip;   /* b[x] = the byte at frame position x */
    while (ip < stop) {
        uint32_t t = b[ip++], L = t >> 4, M = t & 15, c;
        if (L == 15) do { if (ip >= PAGE) return 0; c = b[ip++]; L += c; } while (c == 255);
        if (op > ip || L > PAGE - ip) return 0;
        op += L; ip += L;
        if (ip >= PAGE) break;
        if (PAGE - ip < 2) return 0;
        ip += 2;
        if (M == 15) do { if (ip >= PAGE) return 0; c = b[ip++]; M += c; } while (c == 255);
        op += M + 4;
        if ((op > ip && ip < PAGE) || op > olen) return 0;   /* a block-final match may overwrite read input */
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: coldlz PLAIN OUT\n"); return 2; }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 1; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *img = malloc((size_t)sz + PAGE);
    if (sz <= 0 || !img || fread(img, 1, (size_t)sz, f) != (size_t)sz) { fprintf(stderr, "coldlz: read %s\n", argv[1]); return 1; }
    fclose(f);
    uint32_t np = (uint32_t)((sz + PAGE - 1) / PAGE), hs = (uint32_t)((sizeof(dc_lzp_hdr) + np * sizeof(dc_lzp_ent) + 2047) / 2048);
    dc_lzp_ent *ent = calloc(np, sizeof *ent);
    uint8_t **blk = calloc(np, sizeof *blk);
    uint8_t *cbuf = malloc(PAGE * 2), *frame = malloc(PAGE + 64), side[DC_LZP_SIDE];
    uint32_t sct = hs, raw = 0, plain_sct = 0, fail_inplace = 0, nosave = 0, nopt = 0;
    for (uint32_t p = 0; p < np; p++) {
        uint32_t len = (uint32_t)(sz - (long)p * PAGE < PAGE ? sz - (long)p * PAGE : PAGE), pn = (len + 2047) / 2048;
        const uint8_t *src = img + (size_t)p * PAGE;
        uint32_t cs = compress(src, len, cbuf), cs2 = compress_opt(src, len, cbuf + PAGE);
        if (cs2 < cs) { memcpy(cbuf, cbuf + PAGE, cs2); cs = cs2; nopt++; }
        uint32_t cn = (cs + 2047) / 2048;
        int ok = cn < pn;
        if (!ok) nosave++;
        if (ok) {   /* the reader's layout: the block at the frame's end, decoded in place */
            memset(frame, 0xA5, PAGE + 64);
            memcpy(frame + PAGE - cs, cbuf, cs);
            ok = inplace_ok(cbuf, cs, len) && dc_lzp_decode(frame, len, frame + PAGE - cs, cs, side) == 0
                 && !memcmp(frame, src, len);
            for (uint32_t k = PAGE; k < PAGE + 64; k++) if (frame[k] != 0xA5) { fprintf(stderr, "coldlz: page %u: write past the frame\n", p); return 1; }
            if (!ok) fail_inplace++;
            /* and out of place (the decoder's checks on a clean buffer) */
            if (ok) { uint8_t *o2 = malloc(PAGE); ok = dc_lzp_decode(o2, len, cbuf, cs, NULL) == 0 && !memcmp(o2, src, len); free(o2); }
        }
        ent[p].sct = sct;
        if (ok) {
            ent[p].info = cs;
            blk[p] = calloc(cn, 2048);
            memcpy(blk[p] + cn * 2048 - cs, cbuf, cs);   /* front padding: the block ends at the last sector's end */
            sct += cn;
        } else {
            ent[p].info = len | DC_LZP_RAW;
            blk[p] = calloc(pn, 2048);
            memcpy(blk[p], src, len);
            sct += pn; raw++;
        }
        plain_sct += pn;
    }
    char tmp[4096]; snprintf(tmp, sizeof tmp, "%s.tmp", argv[2]);
    FILE *o = fopen(tmp, "wb");
    if (!o) { perror(tmp); return 1; }
    uint8_t *hdr = calloc(hs, 2048);
    dc_lzp_hdr h = { DC_LZP_MAGIC, (uint32_t)sz, np, hs };
    memcpy(hdr, &h, sizeof h); memcpy(hdr + sizeof h, ent, np * sizeof *ent);
    fwrite(hdr, 2048, hs, o);
    for (uint32_t p = 0; p < np; p++) {
        uint32_t n = ent[p].info & DC_LZP_RAW ? ((ent[p].info & ~DC_LZP_RAW) + 2047) / 2048 : (ent[p].info + 2047) / 2048;
        fwrite(blk[p], 2048, n, o);
    }
    if (fclose(o) != 0 || rename(tmp, argv[2]) != 0) { perror(argv[2]); return 1; }
    printf("coldlz: %u pages, %u plain (%u save no sector, %u not in place), %u optimal-parse; %u -> %u sectors (%.2fx), %s\n",
           np, raw, nosave, fail_inplace, nopt, plain_sct, sct - hs, (double)plain_sct / (sct - hs), argv[2]);
    return 0;
}
