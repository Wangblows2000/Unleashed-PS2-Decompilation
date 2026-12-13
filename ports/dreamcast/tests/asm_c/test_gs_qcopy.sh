#!/bin/sh
# Host check of src/game/asm_c/gs_qcopy_00538210.cpp against the EE semantics of the original loop (lq / sq: the
# whole 16-byte qword at (address & ~15) is read, then written; qword count = (s[0] & 0x7FFF) + 1): random counts,
# source / destination overlaps in both directions at qword and word distances, 16- and 4-byte aligned pointers.
# usage (from ports/dreamcast): sh tests/asm_c/test_gs_qcopy.sh
set -e
T=$(mktemp -d)
cat > $T/t.cpp <<'EOF'
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef uint32_t u32; typedef int32_t s32;
static u32 *g_d, *g_end; static int g_alloc;
extern "C" u32 *func_005371A0(s32 a) { if (a != 0) abort(); g_alloc++; return g_d; }
extern "C" void func_005371B0(u32 *e) { g_end = e; }
extern "C" void func_00538210(u32 *s);
static void ref(uint8_t *mem, uintptr_t s, uintptr_t d, u32 **end) {   /* EE: lw count; lq / sq per qword */
    u32 n; memcpy(&n, mem + s, 4); n = (n & 0x7FFF) + 1;
    uintptr_t ps = s & ~(uintptr_t)15, pd = d & ~(uintptr_t)15;
    for (u32 k = 0; k < n; k++) { uint8_t q[16]; memcpy(q, mem + ps + 16 * k, 16); memcpy(mem + pd + 16 * k, q, 16); }
    *end = (u32 *)(d + 16 * n);
}
int main() {
    enum { N = 1 << 16 };
    static uint8_t __attribute__((aligned(16))) A[N], B[N];
    srand(5381); long checks = 0;
    for (int it = 0; it < 30000; it++) {
        for (int k = 0; k < N; k += 4) { u32 r = (u32)rand() * 2654435761u + (u32)k; memcpy(A + k, &r, 4); }
        u32 cnt = (u32)(rand() % 64); if (it % 7 == 0) cnt = (u32)(rand() % 600);
        uintptr_t s = 16 * (uintptr_t)(rand() % 1024) + 4 * (uintptr_t)(rand() % 4 == 0 ? rand() % 4 : 0) + 8192;
        long off = (rand() % 3 == 0) ? (long)(rand() % 129) - 64 : (long)(rand() % 2048) * 16 - 16384;
        if (rand() % 4 == 0) off = off - off % 16 + 4 * (rand() % 4);
        long dl = (long)s + off; if (dl < 4096) continue;
        uintptr_t d = (uintptr_t)dl;
        if (d < 4096 || d + 16 * (cnt + 2) + 16 > N || s + 16 * (cnt + 2) + 16 > N) continue;
        u32 w = (u32)rand() << 15 ^ cnt; memcpy(A + s, &w, 4); cnt = (w & 0x7FFF) + 1;
        if (s + 16 * (cnt + 1) > N || d + 16 * (cnt + 1) > N) continue;
        memcpy(B, A, N);
        u32 *re; ref(B, s, d, &re);
        g_d = (u32 *)(A + d); g_alloc = 0; func_00538210((u32 *)(A + s));
        if (g_alloc != 1 || memcmp(A, B, N) || (uintptr_t)g_end - (uintptr_t)A != (uintptr_t)re) {
            printf("MISMATCH it %d s %#lx d %#lx n %u\n", it, (unsigned long)s, (unsigned long)d, cnt); return 1;
        }
        checks++;
    }
    printf("gs_qcopy: %ld checks, 0 mismatches\n", checks);
    return 0;
}
EOF
g++ -O1 -o $T/t $T/t.cpp src/game/asm_c/gs_qcopy_00538210.cpp
$T/t
rm -rf $T
