/* sh4run [-a] [-m] [-q] ELF: runs a static little-endian SH-4 program without an emulator, for host tests of assembly kernels. Integer and single-precision instructions as GCC -m4-single writes them; FMOV pairs (SZ), denormals as zero (DN, as KOS
 * sets it). Memory: 16 MB at 0x8C000000 and 16 MB at 0 (the game's fixed addresses). No MMU, cache, interrupts, double precision, FTRV / FIPR / FSRRA / FSCA (approximations the hardware does not specify): an unknown
 * opcode stops with its address; with -a FTRV, FIPR and FSRRA are the rounded exact values: for tests that ask for no particular last bits. with -m MOVCA.L fills the other seven words of its line with garbage, as a miss may. trapa #0: r4 = character out; trapa #1: exit r4; trapa #2: r0 = instructions run so far; trapa #3: what stc sr gives = r4.
 * An instruction behind a delayed branch that is a branch itself stops too.
 * -q: data goes through an operand cache (16 KB, direct mapped, copy back; OCBI, OCBP, OCBWB, MOVCA.L with rubbish in the rest of its line; P2 past it) and 0xE0000000 .. 0xE3FFFFFF are the
 * store queues, sent by PREF. trapa #4: the megabyte at r4 of them leads to r5; trapa #6: r4 = an interrupt's handler (0: none), taken at random moments with SR.IMASK 0; trapa #5: its end. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define BASE 0x8C000000u
#define SIZE 0x01000000u
static uint8_t *mem; static uint32_t r[16], pc, pr, mach, macl, gbr, fpul, T, fpscr = 0x40001, sr = 0x40000000; static uint64_t n;
static union { float f[16]; uint32_t u[16]; } F, X;
static void die(const char *w) { fprintf(stderr, "sh4run: %s at pc %08x after %llu instructions\n", w, pc, (unsigned long long)n); exit(3); }
static uint8_t *ram(uint32_t a, uint32_t al) { const uint32_t p = a < SIZE ? a + SIZE : (a & 0x1FFFFFFFu) - (BASE & 0x1FFFFFFFu); if (p >= 2 * SIZE - 8 || a < 4096) { fprintf(stderr, "address %08x: ", a); die("bad address"); } if (a & (al - 1)) die("unaligned"); return mem + p; }
static int qc; static uint32_t sq[16], sqw[64]; static struct { uint32_t tag, v, dirty; uint8_t d[32], o[32]; } C[512];
static uint8_t *line(uint32_t a) { return ram((a & 0x1FFFFFE0u) | 0x80000000u, 4); }
static int hit(uint32_t a) { const uint32_t i = a >> 5 & 511; return C[i].v && C[i].tag == (a & 0x1FFFFFE0u); }
static void wb(uint32_t i) { if (C[i].v && (C[i].dirty || memcmp(C[i].d, C[i].o, 32))) { memcpy(line(C[i].tag), C[i].d, 32); memcpy(C[i].o, C[i].d, 32); C[i].dirty = 0; } }
static void get(uint32_t a, int movca) { const uint32_t i = a >> 5 & 511; if (hit(a)) return; wb(i); C[i].v = 1; C[i].tag = a & 0x1FFFFFE0u; C[i].dirty = movca; if (movca) memset(C[i].d, 0xBA, 32); else memcpy(C[i].d, line(a), 32); memcpy(C[i].o, C[i].d, 32); }
static uint8_t *at(uint32_t a, uint32_t al) {
    if (a >> 26 == 0x38) { if (a & (al - 1)) die("unaligned"); return (uint8_t *)sq + (a & 63); }
    if (!qc || a < SIZE || a >> 29 == 5) return ram(a, al);
    ram(a, al); get(a, 0); return C[a >> 5 & 511].d + (a & 31);
}
static void cop(uint32_t a, int k) {                   /* k: 8 PREF, 9 OCBI, 10 OCBP, 11 OCBWB, 12 MOVCA.L */
    if (a >> 26 == 0x38) { if (k != 8) die("cache instruction on a store queue"); const uint32_t w = sqw[a >> 20 & 63]; if (!w) die("PREF: no way out of the store queue"); memcpy(ram(w | (a & 0xFFFE0u), 4), sq + (a >> 2 & 8), 32); return; }
    if (!qc) return;
    if (k == 12) get(a, 1);
    if (k == 8 || k == 12 || !hit(a)) return;
    if (k != 9) wb(a >> 5 & 511);
    if (k != 11) C[a >> 5 & 511].v = 0;
}
#define R8(a) (*at(a, 1))
#define R16(a) (*(uint16_t *)at(a, 2))
#define R32(a) (*(uint32_t *)at(a, 4))
#define S fpscr & 0x100000
static float dn(float f) { union { float f; uint32_t u; } v = { f }; if (!(v.u & 0x7F800000u)) v.u &= 0x80000000u; return v.f; }
static void fput(int i, float f) { union { float f; uint32_t u; } v = { dn(f) }; if (v.f != v.f) v.u = 0x7FBFFFFFu; F.u[i] = v.u; }
static uint32_t *fr(int i) { return &F.u[i]; }
static void ld(int d, uint32_t a) { if (S) { uint32_t *p = d & 1 ? &X.u[d - 1] : &F.u[d]; at(a, 8); p[0] = R32(a); p[1] = R32(a + 4); } else *fr(d) = R32(a); }
static void st(int s, uint32_t a) { if (S) { uint32_t *p = s & 1 ? &X.u[s - 1] : &F.u[s]; at(a, 8); R32(a) = p[0]; R32(a + 4) = p[1]; } else R32(a) = *fr(s); }
static int approx, poison, iret; static uint32_t irqh; static uint32_t dq, dm;
static void step(int slot);
static void delay(uint32_t to) { pc += 2; step(1); pc = to; }
static void step(int slot) {
    const uint16_t o = *(uint16_t *)ram(pc, 2); const int a = o >> 8 & 15, b = o >> 4 & 15, d4 = o & 15; const uint32_t i8 = (int32_t)(int8_t)o; n++;
#define BR if (slot) die("branch in a delay slot")
    const uint32_t p = pc;
    switch (o >> 12) {
    case 0:
        switch (o & 15) {
        case 2: if ((o & 0xF0) == 0x00) r[a] = sr; else if (b == 1) r[a] = gbr; else die("stc"); break;
        case 3: if (b == 0) { BR; const uint32_t t = p + 4 + r[a]; pr = p + 4; delay(t); return; } if (b == 2) { BR; delay(p + 4 + r[a]); return; }
                if (b == 12) { if (poison) for (int k = 0; k < 8; k++) R32((r[a] & ~31u) + 4 * k) = 0xDEAD0000u + n % 65521; cop(r[a], 12); R32(r[a]) = r[0]; break; }
                if (b >= 8 && b <= 11) { cop(r[a], b); break; }
                die("0x3");
        case 4: R8(r[a] + r[0]) = r[b]; break; case 5: R16(r[a] + r[0]) = r[b]; break; case 6: R32(r[a] + r[0]) = r[b]; break;
        case 7: macl = r[a] * r[b]; break;
        case 8: if (o == 0x0008) T = 0; else if (o == 0x0018) T = 1; else if (o == 0x0028) mach = macl = 0; else die("0x8"); break;
        case 9: if (o == 0x0009) break; if (o == 0x0019) { dq = dm = T = 0; break; } if (b == 2) { r[a] = T; break; } die("0x9");
        case 10: if (b == 0) r[a] = mach; else if (b == 1) r[a] = macl; else if (b == 2) r[a] = pr; else if (b == 5) r[a] = fpul; else if (b == 6) r[a] = fpscr; else die("sts"); break;
        case 11: if (o == 0x000B) { BR; delay(pr); return; } die("0xB");
        case 12: r[a] = (int8_t)R8(r[b] + r[0]); break; case 13: r[a] = (int16_t)R16(r[b] + r[0]); break; case 14: r[a] = R32(r[b] + r[0]); break;
        default: die("opcode 0");
        } break;
    case 1: R32(r[a] + d4 * 4) = r[b]; break;
    case 2:
        switch (d4) {
        case 0: R8(r[a]) = r[b]; break; case 1: R16(r[a]) = r[b]; break; case 2: R32(r[a]) = r[b]; break;
        case 4: { const uint32_t v = r[b]; r[a] -= 1; R8(r[a]) = v; break; } case 5: { const uint32_t v = r[b]; r[a] -= 2; R16(r[a]) = v; break; } case 6: { const uint32_t v = r[b]; r[a] -= 4; R32(r[a]) = v; break; }
        case 7: dq = r[a] >> 31; dm = r[b] >> 31; T = dq ^ dm; break;
        case 8: T = !(r[a] & r[b]); break; case 9: r[a] &= r[b]; break; case 10: r[a] ^= r[b]; break; case 11: r[a] |= r[b]; break;
        case 13: r[a] = r[a] >> 16 | r[b] << 16; break; case 14: macl = (r[a] & 0xFFFF) * (r[b] & 0xFFFF); break; case 15: macl = (int16_t)r[a] * (int16_t)r[b]; break;
        default: die("opcode 2");
        } break;
    case 3:
        switch (d4) {
        case 0: T = r[a] == r[b]; break; case 2: T = r[a] >= r[b]; break; case 3: T = (int32_t)r[a] >= (int32_t)r[b]; break;
        case 4: { const uint32_t q = dq, m = r[b]; dq = r[a] >> 31; r[a] = r[a] << 1 | T; uint32_t c; if (q == dm) { c = r[a] < m; r[a] -= m; } else { const uint32_t t = r[a]; r[a] += m; c = r[a] < t; }
                  dq = dq ^ dm ^ c; T = dq == dm; break; }
        case 5: { const uint64_t m = (uint64_t)r[a] * r[b]; mach = m >> 32; macl = m; break; } case 6: T = r[a] > r[b]; break; case 7: T = (int32_t)r[a] > (int32_t)r[b]; break;
        case 8: r[a] -= r[b]; break; case 10: { const uint64_t v = (uint64_t)r[a] - r[b] - T; r[a] = v; T = v >> 32 & 1; break; } case 12: r[a] += r[b]; break;
        case 13: { const int64_t m = (int64_t)(int32_t)r[a] * (int32_t)r[b]; mach = m >> 32; macl = m; break; } case 14: { const uint64_t v = (uint64_t)r[a] + r[b] + T; r[a] = v; T = v >> 32; break; }
        default: die("opcode 3");
        } break;
    case 4:
        if (d4 == 12) { const int32_t s = r[b]; r[a] = s >= 0 ? r[a] << (s & 31) : (s & 31) ? (uint32_t)((int32_t)r[a] >> (32 - (s & 31))) : (uint32_t)((int32_t)r[a] >> 31); break; }
        if (d4 == 13) { const int32_t s = r[b]; r[a] = s >= 0 ? r[a] << (s & 31) : (s & 31) ? r[a] >> (32 - (s & 31)) : 0; break; }
        switch (o & 0xFF) {
        case 0x00: case 0x20: T = r[a] >> 31; r[a] <<= 1; break; case 0x01: T = r[a] & 1; r[a] >>= 1; break; case 0x21: T = r[a] & 1; r[a] = (int32_t)r[a] >> 1; break;
        case 0x04: T = r[a] >> 31; r[a] = r[a] << 1 | T; break; case 0x05: T = r[a] & 1; r[a] = r[a] >> 1 | T << 31; break;
        case 0x24: { const uint32_t t = r[a] >> 31; r[a] = r[a] << 1 | T; T = t; break; } case 0x25: { const uint32_t t = r[a] & 1; r[a] = r[a] >> 1 | T << 31; T = t; break; }
        case 0x08: r[a] <<= 2; break; case 0x18: r[a] <<= 8; break; case 0x28: r[a] <<= 16; break; case 0x09: r[a] >>= 2; break; case 0x19: r[a] >>= 8; break; case 0x29: r[a] >>= 16; break;
        case 0x10: T = --r[a] == 0; break; case 0x11: T = (int32_t)r[a] >= 0; break; case 0x15: T = (int32_t)r[a] > 0; break;
        case 0x0B: BR; { const uint32_t t = r[a]; pr = p + 4; delay(t); return; } case 0x2B: BR; { delay(r[a]); return; }
        case 0x0A: mach = r[a]; break; case 0x1A: macl = r[a]; break; case 0x2A: pr = r[a]; break; case 0x5A: fpul = r[a]; break; case 0x6A: fpscr = r[a]; break; case 0x1E: gbr = r[a]; break; case 0x0E: sr = r[a]; break;
#define PUSH(x) r[a] -= 4; R32(r[a]) = x; break
#define POP(x) x = R32(r[a]); r[a] += 4; break
        case 0x02: PUSH(mach); case 0x12: PUSH(macl); case 0x22: PUSH(pr); case 0x52: PUSH(fpul); case 0x62: PUSH(fpscr);
        case 0x06: POP(mach); case 0x16: POP(macl); case 0x26: POP(pr); case 0x56: POP(fpul); case 0x66: POP(fpscr);
        default: die("opcode 4");
        } break;
    case 5: r[a] = R32(r[b] + d4 * 4); break;
    case 6:
        switch (d4) {
        case 0: r[a] = (int8_t)R8(r[b]); break; case 1: r[a] = (int16_t)R16(r[b]); break; case 2: r[a] = R32(r[b]); break; case 3: r[a] = r[b]; break;
        case 4: { const uint32_t v = (int8_t)R8(r[b]); r[b] += 1; r[a] = v; break; } case 5: { const uint32_t v = (int16_t)R16(r[b]); r[b] += 2; r[a] = v; break; } case 6: { const uint32_t v = R32(r[b]); r[b] += 4; r[a] = v; break; }
        case 7: r[a] = ~r[b]; break; case 8: r[a] = (r[b] & 0xFFFF0000u) | (r[b] >> 8 & 0xFF) | (r[b] & 0xFF) << 8; break; case 9: r[a] = r[b] >> 16 | r[b] << 16; break;
        case 10: { const uint64_t v = 0ull - r[b] - T; r[a] = v; T = v >> 32 & 1; break; } case 11: r[a] = -r[b]; break;
        case 12: r[a] = r[b] & 0xFF; break; case 13: r[a] = r[b] & 0xFFFF; break; case 14: r[a] = (int8_t)r[b]; break; case 15: r[a] = (int16_t)r[b]; break;
        } break;
    case 7: r[a] += i8; break;
    case 8:
        switch (a) {
        case 0: R8(r[b] + d4) = r[0]; break; case 1: R16(r[b] + d4 * 2) = r[0]; break; case 4: r[0] = (int8_t)R8(r[b] + d4); break; case 5: r[0] = (int16_t)R16(r[b] + d4 * 2); break;
        case 8: T = r[0] == i8; break;
        case 9: BR; if (T) { pc = p + 4 + i8 * 2; return; } break; case 11: BR; if (!T) { pc = p + 4 + i8 * 2; return; } break;
        case 13: BR; { const uint32_t t = T; delay(t ? p + 4 + i8 * 2 : p + 4); return; } case 15: BR; { const uint32_t t = T; delay(!t ? p + 4 + i8 * 2 : p + 4); return; }
        default: die("opcode 8");
        } break;
    case 9: r[a] = (int16_t)R16(p + 4 + (o & 0xFF) * 2); break;
    case 10: BR; delay(p + 4 + (uint32_t)((int32_t)((uint32_t)o << 20) >> 20) * 2); return;
    case 11: BR; pr = p + 4; delay(p + 4 + (uint32_t)((int32_t)((uint32_t)o << 20) >> 20) * 2); return;
    case 12:
        switch (a) {
        case 3: if ((o & 0xFF) == 0) putchar(r[4]); else if ((o & 0xFF) == 1) { fflush(stdout); exit(r[4]); } else if ((o & 0xFF) == 2) r[0] = n; else if ((o & 0xFF) == 3) sr = r[4]; else if ((o & 0xFF) == 4) sqw[r[4] >> 20 & 63] = r[5] & 0xFFF00000u; else if ((o & 0xFF) == 5) iret = 1; else if ((o & 0xFF) == 6) irqh = r[4]; else die("trapa"); break;
        case 7: r[0] = (p & ~3u) + 4 + (o & 0xFF) * 4; break; case 8: T = !(r[0] & o & 0xFF); break; case 9: r[0] &= o & 0xFF; break; case 10: r[0] ^= o & 0xFF; break; case 11: r[0] |= o & 0xFF; break;
        default: die("opcode C");
        } break;
    case 13: r[a] = R32((p & ~3u) + 4 + (o & 0xFF) * 4); break;
    case 14: r[a] = i8; break;
    case 15: {
        const float x = dn(F.f[a]), y = dn(F.f[b]);
        if (fpscr & 0x80000) die("double precision");
        switch (d4) {
        case 0: fput(a, x + y); break; case 1: fput(a, x - y); break; case 2: fput(a, x * y); break; case 3: fput(a, x / y); break;
        case 4: T = x == y; break; case 5: T = x > y; break;
        case 6: ld(a, r[b] + r[0]); break; case 7: st(b, r[a] + r[0]); break; case 8: ld(a, r[b]); break; case 9: ld(a, r[b]); r[b] += S ? 8 : 4; break;
        case 10: st(b, r[a]); break; case 11: r[a] -= S ? 8 : 4; st(b, r[a]); break;
        case 12: if (S) { const uint32_t *s = b & 1 ? &X.u[b - 1] : &F.u[b]; uint32_t *d = a & 1 ? &X.u[a - 1] : &F.u[a]; const uint32_t u = s[0], v = s[1]; d[0] = u; d[1] = v; } else F.u[a] = F.u[b]; break;
        case 14: fput(a, (float)fmaf(dn(F.f[0]), y, x)); break;
        case 13:
            switch (b) {
            case 0: F.u[a] = fpul; break; case 1: fpul = F.u[a]; break; case 2: fput(a, (float)(int32_t)fpul); break;
            case 3: fpul = x != x ? 0x80000000u : x >= 2147483648.0f ? 0x7FFFFFFFu : x <= -2147483648.0f ? 0x80000000u : (uint32_t)(int32_t)x; break;
            case 4: F.u[a] ^= 0x80000000u; break; case 5: F.u[a] &= 0x7FFFFFFFu; break; case 6: fput(a, sqrtf(x)); break;
            case 7: if (!approx) die("fsrra"); fput(a, (float)(1.0 / sqrt((double)x))); break;
            case 14: { if (!approx) die("fipr"); const int d = a & 12, s = (a & 3) * 4; double v = 0; for (int k = 0; k < 4; k++) v += (double)dn(F.f[d + k]) * dn(F.f[s + k]); fput(d + 3, (float)v); break; }
            case 8: F.u[a] = 0; break; case 9: F.u[a] = 0x3F800000u; break;
            case 15: if (o == 0xF3FD) { fpscr ^= 0x100000; break; } if (o == 0xFBFD) { const uint32_t c = fpscr ^ 0x200000; fpscr = c; typeof(F) t; memcpy(&t, &F, 64); memcpy(&F, &X, 64); memcpy(&X, &t, 64); break; } if (approx && (a & 3) == 1) { const int d = a & 12; float w[4]; for (int k = 0; k < 4; k++) { double v = 0; for (int j = 0; j < 4; j++) v += (double)dn(X.f[4 * j + k]) * dn(F.f[d + j]); w[k] = (float)v; } for (int k = 0; k < 4; k++) fput(d + k, w[k]); break; } die("opcode FxFD");
            default: die("opcode FD");
            } break;
        default: die("opcode F");
        } break; }
    }
    pc = p + 2;
}
int main(int ac, char **av) {
    int q = 0, in = 0; uint32_t seed = 12345;
    struct { uint32_t r[16], pc, pr, mach, macl, gbr, fpul, T, fpscr, sr; typeof(F) f, x; } k;
    if (ac > 2 && !strcmp(av[1], "-a")) { approx = 1; av++; ac--; }
    if (ac > 2 && !strcmp(av[1], "-m")) { poison = 1; av++; ac--; }
    if (ac > 2 && !strcmp(av[1], "-q")) { q = 1; av++; ac--; }
    if (ac < 2) return 2;
    FILE *f = fopen(av[1], "rb"); if (!f) { perror(av[1]); return 2; }
    static uint8_t e[1 << 24]; const size_t z = fread(e, 1, sizeof e, f); fclose(f);
    mem = calloc(2, SIZE); if (z < 52 || memcmp(e, "\177ELF\1\1", 6)) { fprintf(stderr, "sh4run: no 32-bit little-endian ELF\n"); return 2; }
    const uint32_t ph = *(uint32_t *)(e + 28), pn = *(uint16_t *)(e + 44); pc = *(uint32_t *)(e + 24);
    for (uint32_t i = 0; i < pn; i++) { const uint32_t *h = (uint32_t *)(e + ph + 32 * i); if (h[0] == 1 && h[4] && h[2] >= BASE)   /* not the default script's .stack */  { at(h[2], 1); at(h[2] + h[5], 1); memcpy(at(h[2], 1), e + h[1], h[4]); } }
    r[15] = BASE + SIZE - 4096; pr = 0;
    qc = q;
    for (;;) {
        step(0);
        if (in && iret) { memcpy(r, k.r, sizeof r); pc = k.pc; pr = k.pr; mach = k.mach; macl = k.macl; gbr = k.gbr; fpul = k.fpul; T = k.T; fpscr = k.fpscr; sr = k.sr; F = k.f; X = k.x; in = iret = 0; }
        if (!irqh || in || (sr & 0xF0) || (seed = seed * 1103515245u + 12345u) >> 16 & 1023) continue;
        memcpy(k.r, r, sizeof r); k.pc = pc; k.pr = pr; k.mach = mach; k.macl = macl; k.gbr = gbr; k.fpul = fpul; k.T = T; k.fpscr = fpscr; k.sr = sr; k.f = F; k.x = X; in = 1; pc = irqh; r[15] -= 256;
    }
}
