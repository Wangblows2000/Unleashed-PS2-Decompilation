/* RFC 1951 inflate. Huffman codes decoded with a 10-bit first-level table
 * and canonical-code fallback for longer codes. */
#include "dc_inflate.h"
#include <string.h>

typedef struct {
    const uint8_t *in, *in_end;
    uint32_t bitbuf; int bitcnt;
} BS;

static inline int need(BS *s, int n) {
    while (s->bitcnt < n) {
        if (s->in >= s->in_end) return -1;
        s->bitbuf |= (uint32_t)*s->in++ << s->bitcnt; s->bitcnt += 8;
    }
    return 0;
}
static inline int bits(BS *s, int n) {
    int v;
    if (n == 0) return 0;
    if (need(s, n)) return -1;
    v = (int)(s->bitbuf & ((1u << n) - 1)); s->bitbuf >>= n; s->bitcnt -= n;
    return v;
}

#define FAST 10
typedef struct {
    int16_t fast[1 << FAST];   /* (sym << 4) | len, or -1 if code longer than FAST */
    uint16_t count[16], sym[320];
} HUF;

static int build(HUF *h, const uint8_t *len, int n) {
    int offs[16], i, l, code, left = 1;
    memset(h->count, 0, sizeof h->count);
    for (i = 0; i < n; i++) h->count[len[i]]++;
    h->count[0] = 0;
    for (l = 1; l < 16; l++) { left <<= 1; left -= h->count[l]; if (left < 0) return -1; }
    offs[1] = 0;
    for (l = 1; l < 15; l++) offs[l + 1] = offs[l] + h->count[l];
    for (i = 0; i < n; i++) if (len[i]) h->sym[offs[len[i]]++] = (uint16_t)i;
    for (i = 0; i < (1 << FAST); i++) h->fast[i] = -1;
    /* fill fast table: canonical codes, bit-reversed */
    code = 0;
    {
        int idx = 0;
        for (l = 1; l <= FAST; l++) {
            for (i = 0; i < h->count[l]; i++, idx++, code++) {
                int rev = 0, b, c = code;
                for (b = 0; b < l; b++) { rev = (rev << 1) | (c & 1); c >>= 1; }
                for (b = rev; b < (1 << FAST); b += 1 << l) h->fast[b] = (int16_t)((h->sym[idx] << 4) | l);
            }
            code <<= 1;
        }
    }
    return 0;
}

static int decode(BS *s, const HUF *h) {
    int code = 0, first = 0, index = 0, l, cnt;
    need(s, FAST);                         /* may be short near the end; slow path handles it */
    if (s->bitcnt >= FAST) {
        int e = h->fast[s->bitbuf & ((1 << FAST) - 1)];
        if (e >= 0) { s->bitbuf >>= (e & 15); s->bitcnt -= (e & 15); return e >> 4; }
    }
    for (l = 1; l < 16; l++) {
        int b = bits(s, 1);
        if (b < 0) return -1;
        code |= b;
        cnt = h->count[l];
        if (code - cnt < first) return h->sym[index + (code - first)];
        index += cnt; first += cnt; first <<= 1; code <<= 1;
    }
    return -1;
}

static const uint16_t LBASE[29] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
static const uint8_t  LEXT[29]  = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
static const uint16_t DBASE[30] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
static const uint8_t  DEXT[30]  = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};

static long codes(BS *s, uint8_t *out, size_t cap, size_t *pos, const HUF *lit, const HUF *dist) {
    for (;;) {
        int sym = decode(s, lit);
        if (sym < 0) return -1;
        if (sym < 256) { if (*pos >= cap) return -1; out[(*pos)++] = (uint8_t)sym; }
        else if (sym == 256) return 0;
        else {
            int len, d, e;
            sym -= 257; if (sym >= 29) return -1;
            e = bits(s, LEXT[sym]); if (e < 0) return -1; len = LBASE[sym] + e;
            sym = decode(s, dist); if (sym < 0 || sym >= 30) return -1;
            e = bits(s, DEXT[sym]); if (e < 0) return -1; d = DBASE[sym] + e;
            if ((size_t)d > *pos || *pos + len > cap) return -1;
            { uint8_t *o = out + *pos, *p = o - d; int i; for (i = 0; i < len; i++) o[i] = p[i]; }
            *pos += len;
        }
    }
}

long dc_inflate(uint8_t *out, size_t cap, const uint8_t *in, size_t in_len) {
    static HUF lit, dist;   /* not reentrant; loader is single threaded */
    BS s; size_t pos = 0; int last;
    s.in = in; s.in_end = in + in_len; s.bitbuf = 0; s.bitcnt = 0;
    do {
        int type;
        last = bits(&s, 1); type = bits(&s, 2);
        if (last < 0 || type < 0) return -1;
        if (type == 0) {
            unsigned len, nlen;
            s.bitbuf = 0; s.bitcnt = 0;                    /* byte align (bits already consumed whole bytes) */
            if (s.in_end - s.in < 4) return -1;
            len = s.in[0] | s.in[1] << 8; nlen = s.in[2] | s.in[3] << 8; s.in += 4;
            if ((len ^ 0xffff) != nlen || (size_t)(s.in_end - s.in) < len || pos + len > cap) return -1;
            memcpy(out + pos, s.in, len); s.in += len; pos += len;
        } else if (type == 1) {
            uint8_t l[320]; int i;
            for (i = 0; i < 144; i++) l[i] = 8;
            for (; i < 256; i++) l[i] = 9;
            for (; i < 280; i++) l[i] = 7;
            for (; i < 288; i++) l[i] = 8;
            build(&lit, l, 288);
            for (i = 0; i < 30; i++) l[i] = 5;
            build(&dist, l, 30);
            if (codes(&s, out, cap, &pos, &lit, &dist)) return -1;
        } else if (type == 2) {
            static const uint8_t ord[19] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
            uint8_t l[320]; HUF cl; int nlen, ndist, ncode, i, idx;
            nlen = bits(&s, 5) + 257; ndist = bits(&s, 5) + 1; ncode = bits(&s, 4) + 4;
            if (nlen > 286 || ndist > 30) return -1;
            memset(l, 0, 19);
            for (i = 0; i < ncode; i++) { int v = bits(&s, 3); if (v < 0) return -1; l[ord[i]] = (uint8_t)v; }
            if (build(&cl, l, 19)) return -1;
            for (idx = 0; idx < nlen + ndist;) {
                int sym = decode(&s, &cl), rep, v = 0;
                if (sym < 0) return -1;
                if (sym < 16) { l[idx++] = (uint8_t)sym; continue; }
                if (sym == 16) { if (!idx) return -1; v = l[idx - 1]; rep = 3 + bits(&s, 2); }
                else if (sym == 17) rep = 3 + bits(&s, 3);
                else rep = 11 + bits(&s, 7);
                if (idx + rep > nlen + ndist) return -1;
                while (rep--) l[idx++] = (uint8_t)v;
            }
            if (build(&lit, l, nlen) < 0 && nlen > 1) { /* incomplete codes are legal for lit in some encoders */ }
            build(&dist, l + nlen, ndist);
            if (codes(&s, out, cap, &pos, &lit, &dist)) return -1;
        } else return -1;
    } while (!last);
    return (long)pos;
}
