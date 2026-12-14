/* VMU save backend helpers: LZSS codec, CRC-32, CRC-16 (see vmu_util.h). Portable C (host + SH-4). */
#include "vmu_util.h"
#include <stdlib.h>
#include <string.h>

#define WIN 4096
#define MINM 3
#define MAXM (18 + 255)          /* v1 stream: longest match */
#define MAXL (MAXM + 65535)        /* long stream: ext byte 255 + u16 */
#define GOOD 4096                  /* a match this long ends the candidate search */
#define HBITS 12
_Static_assert(VMU_LZ_WORK == sizeof(int32_t) * ((1 << HBITS) + WIN), "VMU_LZ_WORK");

/* The 32 KiB of match tables (VMU_LZ_WORK) live only for the call (saves are rare; docs/MEMORY_FIT.md #7). Without memory for
 * them the result is 0, the same as "compression does not pay": the caller stores the body raw. */
static size_t lz_compress(const uint8_t *in, size_t n, uint8_t *out, size_t cap, int32_t *head, int32_t *prev, int lng) {
    size_t ip = 0, op = 0, ctl = 0, maxm = lng ? MAXL : MAXM;
    int bit = 8;
    for (int i = 0; i < (1 << HBITS); i++) head[i] = -1;
    while (ip < n) {
        size_t best = 0, boff = 0;
        if (bit == 8) {   /* new control byte */
            if (op >= cap) return 0;
            ctl = op++; out[ctl] = 0; bit = 0;
        }
        if (ip + MINM <= n) {
            unsigned h = ((in[ip] << 8) ^ (in[ip + 1] << 4) ^ in[ip + 2]) & ((1 << HBITS) - 1);
            int32_t cand = head[h];
            int chain = 48;
            size_t lim = n - ip < maxm ? n - ip : maxm;
            while (cand >= 0 && ip - (size_t)cand <= WIN && chain--) {
                const uint8_t *c = in + cand;
                if (c[best] == in[ip + best] && c[0] == in[ip]) {
                    size_t l = 0;
                    while (l < lim && c[l] == in[ip + l]) l++;
                    if (l > best) { best = l; boff = ip - (size_t)cand; if (l == lim || l >= GOOD) break; }
                }
                {
                    int32_t nx = prev[cand & (WIN - 1)];
                    if (nx >= cand) break;   /* slot reused by a newer position: chain ends */
                    cand = nx;
                }
            }
        }
        if (best >= MINM) {
            size_t need = best < 18 ? 2 : lng && best >= MAXM ? 5 : 3;
            if (op + need > cap) return 0;
            out[ctl] |= (uint8_t)(1u << bit);
            out[op++] = (uint8_t)(boff - 1);
            out[op++] = (uint8_t)((((boff - 1) >> 8) << 4) | (best >= 18 ? 15 : best - 3));
            if (need == 3) out[op++] = (uint8_t)(best - 18);
            else if (need == 5) { out[op++] = 255; out[op++] = (uint8_t)(best - MAXM); out[op++] = (uint8_t)((best - MAXM) >> 8); }
        } else {
            best = 1;
            if (op + 1 > cap) return 0;
            out[op++] = in[ip];
        }
        bit++;
        for (size_t k = 0; k < best; k++, ip++) {   /* every consumed position joins its hash chain */
            if (ip + MINM <= n) {
                unsigned h = ((in[ip] << 8) ^ (in[ip + 1] << 4) ^ in[ip + 2]) & ((1 << HBITS) - 1);
                prev[ip & (WIN - 1)] = head[h];
                head[h] = (int32_t)ip;
            }
        }
    }
    return op < cap ? op : 0;
}
size_t vmu_lz_compress_ws(const uint8_t *in, size_t n, uint8_t *out, size_t cap, void *work, int lng) {
    /* head[h]: newest absolute position per hash, -1 = none; prev[p % WIN]: older position with the same hash */
    int32_t *head = work;
    return lz_compress(in, n, out, cap, head, head + (1 << HBITS), lng);
}
size_t vmu_lz_compress(const uint8_t *in, size_t n, uint8_t *out, size_t cap, int lng) {
    void *w = malloc(VMU_LZ_WORK);
    size_t r;
    if (!w) return 0;
    r = vmu_lz_compress_ws(in, n, out, cap, w, lng);
    free(w);
    return r;
}

int vmu_lz_decompress(const uint8_t *in, size_t n, uint8_t *out, size_t outlen, int lng) {
    size_t ip = 0, op = 0;
    while (op < outlen) {
        uint8_t ctl;
        if (ip >= n) return -1;
        ctl = in[ip++];
        for (int b = 0; b < 8 && op < outlen; b++) {
            if (ctl & (1u << b)) {
                size_t off, len;
                if (ip + 2 > n) return -1;
                off = ((size_t)in[ip] | ((size_t)(in[ip + 1] >> 4) << 8)) + 1;
                len = (in[ip + 1] & 15u) + 3;
                ip += 2;
                if (len == 18) {
                    if (ip >= n) return -1;
                    if (lng && in[ip] == 255) {
                        if (ip + 3 > n) return -1;
                        len = MAXM + in[ip + 1] + ((size_t)in[ip + 2] << 8); ip += 3;
                    } else len += in[ip++];
                }
                if (off > op || len > outlen - op) return -1;
                for (size_t k = 0; k < len; k++, op++) out[op] = out[op - off];
            } else {
                if (ip >= n) return -1;
                out[op++] = in[ip++];
            }
        }
    }
    return ip == n ? 0 : -1;
}

uint32_t vmu_crc32(uint32_t crc, const void *p, size_t n) {
    static const uint32_t t[16] = {
        0x00000000, 0x1DB71064, 0x3B6E20C8, 0x26D930AC, 0x76DC4190, 0x6B6B51F4, 0x4DB26158, 0x5005713C,
        0xEDB88320, 0xF00F9344, 0xD6D6A3E8, 0xCB61B38C, 0x9B64C2B0, 0x86D3D2D4, 0xA00AE278, 0xBDBDF21C };
    const uint8_t *b = p;
    crc = ~crc;
    while (n--) {
        crc ^= *b++;
        crc = (crc >> 4) ^ t[crc & 15];
        crc = (crc >> 4) ^ t[crc & 15];
    }
    return ~crc;
}

uint16_t vmu_crc16(uint16_t crc, const void *p, size_t n) {
    const uint8_t *b = p;
    while (n--) {
        crc ^= (uint16_t)(*b++ << 8);
        for (int i = 0; i < 8; i++) crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
    }
    return crc;
}
