#include "common.h"
extern "C" void func_002178B0(void* p, const char* s);
extern "C" void func_00217920(void* p, const char* s);
extern "C" void func_003DE460(void* p, u8 v);
extern "C" void func_003DE680(void* p);
extern "C" char D_007F4A68[];
extern "C" char D_007F4A78[];
extern "C" const u8 D_00871EF8 __attribute__((section(".sdata")));
extern "C" u8 D_00871EFC;
struct S { char pad[0x4FC]; char sub[0x8E8 - 0x4FC]; int f8E8; char p2[0x910 - 0x8EC]; int f910; char p3[0x92C - 0x914]; int f92C; };
static inline void set(S* s, int n, u8 v) {
    s->f8E8 = s->f910;
    s->f910 = n;
    func_003DE460(s, v);
}
extern "C" void func_003DE250(S* s) {
    int lim = s->f92C - 4;
    if (lim <= 0) return;
    int n = s->f910 + 1;
    if (n >= lim) {
        n = lim;
        func_002178B0(s->sub, D_007F4A68);
    } else {
        func_00217920(s->sub, D_007F4A78);
    }
    if (n != s->f910) {
        set(s, n, D_00871EF8);
        if (D_00871EFC) func_003DE680(s);
    }
}
