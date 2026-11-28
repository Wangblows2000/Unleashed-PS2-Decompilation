#include "common.h"
struct L { char pad[0x2C]; f32 z0, a, b, c, d, e, g0, g1, g2, g3, g4, g5, g6, g7, h, i0, i1; };
extern "C" void func_00265C10(void* l, s32 a, s32 b, int c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_008CF520(void* p, void* l);
extern "C" void func_003BF0A0(int unused, int t) {
    L l;
    func_00265C10(&l, 0x74, 0x20000012, t);
    l.a = 1.0f; l.b = 5.0f; l.c = 5.0f; l.h = 8.0f;
    l.d = 1.0f; l.e = 1.0f;
    l.z0 = 0.0f;
    l.g0 = 0.0f; l.g1 = 0.0f; l.g2 = 0.0f; l.g3 = 0.0f; l.g4 = 0.0f; l.g5 = 0.0f; l.g6 = 0.0f; l.g7 = 0.0f;
    l.i1 = 0.0f; l.i0 = 0.0f;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0x1140);
    if (z.q) func_008CF520(z.q, &l);
}
