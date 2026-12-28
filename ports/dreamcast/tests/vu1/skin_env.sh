#!/bin/bash
# tests/vu1/skin_env.sh [dc_strip.c [dc_skin_sh4.c]]: host test of the environment-mapped part's lights (dc_strip.c u_env) and entries (dc_skin_e2, dc_skin_e12): the C text cut out of
# the source, the SH-4 loops run instruction by instruction, random parts of one-bone and two-bone vertices with and without matrices a bone.  nl and the map's u v against the sums in
# double, the entries against plain copies (bit for bit), nothing written past the end but what the loops may.  Controls (must FAIL): BREAK=blend, BREAK=lift, BREAK=fog, BREAK=step.
set -e
cd "$(dirname "$0")/../.."
S=${1:-src/platform/dc_strip.c}; K=${2:-src/platform/dc_skin_sh4.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
python3 - "$K" > $T/asm.h <<'P'
import re, sys
t = open(sys.argv[1]).read(); print('static const char *const ASM[] = {')
for f in 'dc_skin_nl dc_skin_v1 dc_skin_v2 dc_skin_e dc_skin_e2 dc_skin_e12'.split():
    b = t[t.index('"_%s:\\n"' % f):]; b = b[:b.index('END(' + f + ')')]
    print('"!%s",' % f); [print('"%s",' % x.replace('\\t', ' ')) for x in re.findall(r'"\s*([^"]*?)\\n"', b)[1:] if x.strip() and '.align' not in x]
print('0 };')
P
{ cat <<'C'
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <string>
#include <vector>
#include <map>
#define NI static __attribute__((noinline))
#define AI static inline
#define UW 6u
#define DC_NM1_UMAX 128u
#include "asm.h"
typedef struct { uint16_t nb, nu, nr, words; } dc_nm1_part_t; typedef struct { uint8_t a, b; uint16_t n; } dc_nm1_run_t;
typedef struct { float p[3]; int16_t n[3]; uint16_t w; } dc_nm1_sk_t; typedef struct { uint16_t o; int16_t uv[2]; } dc_nm1_ev_t; typedef struct { float ua, ub, va, vb; } dc_vu1_ta_t;
static const dc_nm1_run_t *dc_nm1_runs(const dc_nm1_part_t *p) { return (const dc_nm1_run_t *)((const uint32_t *)(p + 1) + p->nb); }
/* ---- the machine */
static float XM[16]; static uint32_t R[16], fpul, T_; static union { float f[16]; uint32_t u[16]; } F;
typedef struct { int op, a, b, m; } in_t;   /* m: operand forms */
struct I { std::string op; std::vector<std::string> a; };
static std::map<std::string, std::vector<I>> code;
static void load(void) {
    std::string cur;
    for (const char *const *p = ASM; *p; p++) {
        std::string l = *p; if (l[0] == '!') { cur = l.substr(1); continue; }
        I i; size_t k = l.find_first_of(" \t"); i.op = l.substr(0, k); if (k != std::string::npos) { std::string r = l.substr(l.find_first_not_of(" \t", k)); size_t c = r.find(','); i.a.push_back(r.substr(0, c)); if (c != std::string::npos) i.a.push_back(r.substr(c + 1)); }
        code[cur].push_back(i);
    }
}
static int num(const std::string &s) { size_t k = s.find_first_of("0123456789"); return atoi(s.c_str() + k); }
static uint32_t addr(const std::string &s, int size, int pre) { const int r = num(s); if (s[1] == '-') { R[r] -= size; return R[r]; } const uint32_t a = R[r]; (void)pre; if (s.back() == '+') R[r] += size; return a; }
static void go(const char *f, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t s0 = 0, uint32_t s1 = 0, uint32_t s2 = 0) {
    static uint32_t stack[64] __attribute__((aligned(32)));
    const std::vector<I> &c = code[f]; int sz = 0; size_t pc = 0, lab = 0, back = ~(size_t)0, ret = 0; uint32_t save[7]; float fs[4];
    for (int i = 0; i < 7; i++) R[8 + i] = save[i] = 0x1000u + i; for (int i = 0; i < 4; i++) F.f[12 + i] = fs[i] = 77.0f + i;
    R[4] = a0; R[5] = a1; R[6] = a2; R[7] = a3; stack[40] = s0; stack[41] = s1; stack[42] = s2; R[15] = (uint32_t)(uintptr_t)(stack + 40);
    for (long steps = 0; steps < 100000; steps++) {
        if (pc >= c.size()) { printf("%s: ran off its end\n", f); exit(1); }
        const I &i = c[pc]; const std::string &o = i.op; size_t next = pc + 1; bool br = false;
#define A i.a[0]
#define B i.a[1]
        if (o == "1:") lab = pc;
        else if (o == "nop" || o == "pref") ;
        else if (o == "fschg") sz ^= 1;
        else if (o == "rts") { ret = 1; }
        else if (o == "bf/s") { if (!T_) br = true; else { pc = next; continue; } }
        else if (o == "dt") { R[num(A)]--; T_ = R[num(A)] == 0; }
        else if (o == "add") { if (A[0] == '#') R[num(B)] += (uint32_t)atoi(A.c_str() + 1); else R[num(B)] += R[num(A)]; }
        else if (o == "extu.w") R[num(B)] = R[num(A)] & 0xFFFF;
        else if (o == "shll16") R[num(A)] <<= 16;
        else if (o == "shll8") R[num(A)] <<= 8;
        else if (o == "lds") fpul = R[num(A)];
        else if (o == "float") F.f[num(B)] = (float)(int32_t)fpul;
        else if (o == "fldi0") F.f[num(A)] = 0.0f;
        else if (o == "fldi1") F.f[num(A)] = 1.0f;
        else if (o == "fadd") F.f[num(B)] += F.f[num(A)];
        else if (o == "fsub") F.f[num(B)] -= F.f[num(A)];
        else if (o == "fmul") F.f[num(B)] *= F.f[num(A)];
        else if (o == "fmac") { size_t k = B.find(','); if (A != "fr0") exit(2); F.f[num(B.substr(k + 1))] += F.f[0] * F.f[num(B.substr(0, k))]; }
        else if (o == "fabs") F.f[num(A)] = fabsf(F.f[num(A)]);
        else if (o == "fsrra") F.f[num(A)] = 1.0f / sqrtf(F.f[num(A)]);
        else if (o == "fipr") { const float *x = F.f + num(A), *y = F.f + num(B); F.f[num(B) + 3] = x[0] * y[0] + x[1] * y[1] + x[2] * y[2] + x[3] * y[3]; }
        else if (o == "ftrv") { float *v = F.f + num(B), r[4]; for (int j = 0; j < 4; j++) r[j] = XM[j] * v[0] + XM[4 + j] * v[1] + XM[8 + j] * v[2] + XM[12 + j] * v[3]; memcpy(v, r, 16); }
        else if (o == "movca.l") *(uint32_t *)(uintptr_t)addr(B, 4, 0) = R[0];
        else if (o == "mov") { if (A[0] == '#') R[num(B)] = (uint32_t)atoi(A.c_str() + 1); else R[num(B)] = R[num(A)]; }
        else if (o == "mov.w") { R[num(B)] = (uint32_t)(int32_t)*(int16_t *)(uintptr_t)addr(A, 2, 0); }
        else if (o == "mov.l") { if (A[0] == '@') { const uint32_t x = *(uint32_t *)(uintptr_t)addr(A, 4, 0); R[num(B)] = x; } else { const uint32_t x = R[num(A)]; *(uint32_t *)(uintptr_t)addr(B, 4, 1) = x; } }
        else if (o == "fmov" || o == "fmov.s") {
            const int n = sz + 1;
            if (A[0] == '@') { const uint32_t a = addr(A, 4 * n, 0); if (a & (4 * n - 1)) { printf("%s: address\n", f); exit(1); } memcpy(F.f + num(B), (void *)(uintptr_t)a, 4 * n); }
            else if (B[0] == '@') { const uint32_t a = addr(B, 4 * n, 1); if (a & (4 * n - 1)) { printf("%s: address\n", f); exit(1); } memcpy((void *)(uintptr_t)a, F.f + num(A), 4 * n); }
            else memcpy(F.f + num(B), F.f + num(A), 4 * n);
        } else { printf("%s: %s?\n", f, o.c_str()); exit(1); }
        if (back != ~(size_t)0) { next = back; back = ~(size_t)0; }        /* the delay slot is done */
        if (br) back = lab;
        if (ret == 2) break;
        if (ret) ret = 2;
        pc = next;
    }
    bool ok = !sz && R[15] == (uint32_t)(uintptr_t)(stack + 40);
    for (int i = 0; i < 7; i++) ok &= R[8 + i] == save[i]; for (int i = 0; i < 4; i++) ok &= F.f[12 + i] == fs[i];
    if (!ok) { printf("%s: registers not as they were\n", f); exit(1); }
}
#define P_(x) ((uint32_t)(uintptr_t)(x))
static void dc_strip_xm(const float *m) { memcpy(XM, m, 64); }
/* (the loops over runs: tests/sh4/skin_runs.sh proves them; here their sums) */
static void xf(const float *m, const int16_t *n, float w, float *o) { for (int j = 0; j < 3; j++) o[j] = m[j] * n[0] + m[4 + j] * n[1] + m[8 + j] * n[2] + m[12 + j] * w; }
static void dc_skin_n1(const int16_t *r, float *l, const dc_nm1_run_t *q, uint32_t nr, const float *m) {
    for (; nr--; q++) for (int i = 0; i < q->n; i++, r += 10, l += 3) { xf(m + 16 * q->a, r, 1, l); for (int j = 0; j < 3; j++) l[j] += fabsf(l[j]); } }
static void dc_skin_n2(const int16_t *r, float *l, const dc_nm1_run_t *q, uint32_t nr, const float *m, const float *w1) {
    for (; nr--; q++) for (int i = 0; i < q->n; i++, r += 10, l += 3) { float a[3], b[3]; xf(m + 16 * q->a, r, 0, a); xf(m + 16 * q->b, r, 0, b); const float w = (uint16_t)r[3] * *w1;
        for (int j = 0; j < 3; j++) l[j] = a[j] + (b[j] - a[j]) * w; const float s = 1.0f / sqrtf(l[0] * l[0] + l[1] * l[1] + l[2] * l[2]); for (int j = 0; j < 3; j++) l[j] *= s; } }
static void dc_skin_nl(float *l, uint32_t n) { go("dc_skin_nl", P_(l), n, 0, 0); }
static void dc_skin_v1(const int16_t *r, uint32_t *w, uint32_t n, const float *ab) { go("dc_skin_v1", P_(r), P_(w), n, P_(ab)); }
static void dc_skin_v2(const float *l, uint32_t *w, uint32_t n, const float *ab) { go("dc_skin_v2", P_(l), P_(w), n, P_(ab)); }
static void ta_movca(uint32_t *d, uint32_t v) { for (int i = 0; i < 8; i++) d[i] = v ^ 0x5A5A5A5Au; }
static float iroot(float x) { return 1.0f / sqrtf(x); }
static float nl[3 * (DC_NM1_UMAX + 2)] __attribute__((aligned(32))); static struct { float E[16], L[16], b[16 * 28], up[2]; } SE __attribute__((aligned(32))); static float lb[16 * 28] __attribute__((aligned(32)));
static uint32_t U_[8 + UW * (DC_NM1_UMAX + 2)] __attribute__((aligned(32))), U2[UW * (DC_NM1_UMAX + 2)] __attribute__((aligned(32)));
#define U (U_ + 8)
static const dc_nm1_part_t *part;
C
sed -n '/^AI void fresh(/,/^}/p; /^AI uint32_t u_ones(/,/^}/p; /^NI void u_env(/,/^}/p' $S
cat <<'C'
static double rnd(double a, double b) { return a + (b - a) * (rand() / (double)RAND_MAX); }
static void rot(float *m) { double q[4], s = 0; for (int i = 0; i < 4; i++) { q[i] = rnd(-1, 1); s += q[i] * q[i]; } s = 1 / sqrt(s + 1e-9); for (int i = 0; i < 4; i++) q[i] *= s;
    const double w = q[0], x = q[1], y = q[2], z = q[3], r[9] = { 1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w), 2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y) };
    for (int j = 0; j < 3; j++) { for (int i = 0; i < 3; i++) m[4 * j + i] = (float)r[3 * j + i]; m[4 * j + 3] = 0; } m[12] = m[13] = m[14] = 0; m[15] = 1; }
static void mul(const float *a, const float *b, float *o, float s) {   /* o = a b, b's 3 x 3 alone, times s; a's fourth column */
    for (int j = 0; j < 3; j++) for (int i = 0; i < 4; i++) { double t = 0; for (int k = 0; k < 3; k++) t += (double)a[4 * k + i] * b[4 * j + k]; o[4 * j + i] = (float)(t * s); }
    for (int i = 0; i < 4; i++) o[12 + i] = a[12 + i]; }
int main(void) {
    load(); srand(1); double wl = 0, wu = 0; long nv = 0, two = 0, bad = 0;
    static uint32_t pb[2 + 64]; static dc_nm1_sk_t rec[DC_NM1_UMAX + 8]; static float rb[16 * 28] __attribute__((aligned(32)));
    static uint32_t D[3][8 * 260] __attribute__((aligned(32))); static dc_nm1_ev_t ev[264];
    for (int t = 0; t < (getenv("CASES") ? atoi(getenv("CASES")) : 1000); t++) {
        dc_nm1_part_t *p = (dc_nm1_part_t *)pb; dc_nm1_run_t *q = (dc_nm1_run_t *)(p + 1); p->nb = 0; p->nr = 0; p->nu = 0;
        const int n1 = rand() % 4, n2 = n1 ? rand() % 4 : 1 + rand() % 4, m = rand() % 5 != 0;
        for (int i = 0; i < n1 + n2; i++) { const int n = 1 + rand() % (i & 1 ? 5 : 16); q[i].a = (uint8_t)(rand() % 28); q[i].b = i < n1 ? q[i].a : (uint8_t)((q[i].a + 1 + rand() % 27) % 28); q[i].n = (uint16_t)n; p->nr++; p->nu = (uint16_t)(p->nu + n); }
        part = p; float L[16]; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) { L[4 * j + i] = i == 3 ? (float)(j == 3) : (float)rnd(-1, 1); SE.L[4 * j + i] = i > 1 ? (float)(i == 3 && j == 3) : (float)rnd(-1, 1); }
        for (int i = 0; i < 2; i++) { SE.up[i] = 2.0f; SE.L[12 + i] += 2.0f; }
        for (int b = 0; b < 28; b++) { rot(rb + 16 * b); mul(L, rb + 16 * b, lb + 16 * b, 1 / 32767.0f); mul(SE.L, rb + 16 * b, SE.b + 16 * b, 1 / 32767.0f); for (int i = 0; i < 12; i++) rb[16 * b + i] /= 1.0f; }
        for (uint32_t i = 0; i < DC_NM1_UMAX + 8; i++) { float o[16]; rot(o); for (int j = 0; j < 3; j++) { rec[i].n[j] = (int16_t)(o[j] * 32767); rec[i].p[j] = 1e9f; } rec[i].w = (uint16_t)rand(); }
        dc_vu1_ta_t k = { (float)rnd(.2, 1), (float)rnd(-1, 1), (float)rnd(.2, 1), (float)rnd(-1, 1) };
        for (uint32_t i = 0; i < UW * (DC_NM1_UMAX + 2); i++) { U[i] = (uint32_t)rand() * 5u; if (i / UW > p->nu) U2[i] = 0xABCD0000u + i; }
        u_env(rec, m ? SE.b : NULL, m ? lb : NULL, rb, L, &k);
        uint32_t v = 0;
        for (int i = 0; i < n1 + n2; i++) for (int j = 0; j < q[i].n; j++, v++) {
            double n[3], w = rec[v].w / 65535.0; const float *a = rb + 16 * q[i].a, *b = rb + 16 * q[i].b; if (i < n1) w = 0; else two++;
            for (int c = 0; c < 3; c++) { double x = 0, y = 0; for (int e = 0; e < 3; e++) { x += (double)a[4 * e + c] * rec[v].n[e]; y += (double)b[4 * e + c] * rec[v].n[e]; } n[c] = x + (y - x) * w; }
            double s = i < n1 && m ? 1 / 32767.0 : 1 / sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]); if (i >= n1 && s > 1 / 3000.0) continue;   /* (two bones that all but cancel each other: rounding) */
            for (int c = 0; c < 3; c++) { double x = L[12 + c]; for (int e = 0; e < 3; e++) x += L[4 * e + c] * n[e] * s; x = x > 0 ? 2 * x : 0; const double d = fabs(x - nl[3 * v + c]); wl = d > wl ? d : wl; }
            for (int c = 0; c < 2; c++) { double x = SE.L[12 + c] - 2.0; for (int e = 0; e < 3; e++) x += SE.L[4 * e + c] * n[e] * s; x = c ? x * k.va + k.vb : x * k.ua + k.ub; float g; memcpy(&g, U2 + UW * v + 2 + c, 4); const double d = fabs(x - g); wu = d > wu ? d : wu; }
        }
        nv += v; for (uint32_t i = UW * (p->nu + 2); i < UW * (DC_NM1_UMAX + 2); i++) bad += U2[i] != 0xABCD0000u + i;
        /* the entries */
        for (uint32_t i = 0; i < UW * (DC_NM1_UMAX + 2); i++) U2[i] = (uint32_t)rand() * 3u;
        const uint32_t n = 1 + (uint32_t)rand() % 256; static float uv[4]; for (int i = 0; i < 4; i++) uv[i] = (float)(i & 1 ? rnd(-1, 1) : rnd(0, .001));
        for (uint32_t i = 0; i < 264; i++) { ev[i].o = i < n ? (uint16_t)(24 * (rand() % DC_NM1_UMAX)) : 0; ev[i].uv[0] = (int16_t)rand(); ev[i].uv[1] = (int16_t)rand(); }
        memset(D, 0x11, sizeof D); const uint32_t off = P_(U2) - P_(U);
        go("dc_skin_e2", P_(ev), P_(U), P_(D[0]), n, off); go("dc_skin_e12", P_(ev), P_(U), P_(D[1]), n, P_(D[2]), off, P_(uv));
        for (uint32_t i = 0; i < 260; i++) {
            uint32_t e1[8], e2[8]; memset(e1, 0x11, 32); memset(e2, 0x11, 32);
            if (i < n) { const uint32_t *a = U + ev[i].o / 4, *b = U2 + ev[i].o / 4; float f[2] = { (float)ev[i].uv[0] * uv[0], (float)ev[i].uv[1] * uv[2] }; f[0] += uv[1]; f[1] += uv[3];
                memcpy(e1, a, 16); memcpy(e1 + 4, f, 8); e1[6] = a[4]; e1[7] = a[5]; memcpy(e2, a, 16); memcpy(e2 + 4, b + 2, 12); e2[7] = a[5]; }
            bad += memcmp(e1, D[1] + 8 * i, 32) != 0; bad += memcmp(e2, D[0] + 8 * i, 32) != 0; bad += memcmp(e2, D[2] + 8 * i, 32) != 0;
        }
    }
    const int ok = !bad && wl < 4e-5 && wu < 4e-5 && two > 1000;
    printf("skin_env: %ld vertices (%ld of two bones), lights within %.1e, u v within %.1e, %ld entries off: %s\n", nv, two, wl, wu, bad, ok ? "PASS" : "FAIL"); return !ok;
}
C
} > $T/t.cpp
sed -i 's/const float ab\[4\] = {\(.*\)};\(.*\)/static float ab[4]; { const float t_[4] = {\1}; memcpy(ab, t_, 16); }/' $T/t.cpp   # (the machine's addresses have 32 bits: not the host's stack)
case "$BREAK" in
  "") ;;
  blend) sed -i 's/(b\[j\] - a\[j\]) \* w; const/0; const/' $T/t.cpp;;
  lift) sed -i 's/k->vb - SE.up\[1\] \* k->va/k->vb/' $T/t.cpp;;
  fog) python3 - $T/asm.h <<'P'
import sys; p = sys.argv[1]; t = open(p).read(); i = t.index('"!dc_skin_e12"'); j = t.index('mov.l\tr9,@r8', i); t = t[:j] + 'nop' + t[j + 12:]; open(p, 'w').write(t)
P
  ;;
  step) sed -i 's/w += UW \* q\[i\].n/w += 3 * q[i].n/' $T/t.cpp;;
  *) echo "BREAK=$BREAK?"; exit 2;;
esac
g++ -O1 -w -fpermissive -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -I$T -o $T/t $T/t.cpp
$T/t
