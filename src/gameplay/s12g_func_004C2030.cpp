#include "common.h"
extern "C" void func_0067ECC8(void* p, int v, int n);
extern "C" void func_000FD460(void* p, int a, int b, int c, int d);
extern "C" int func_000FD610(void* p);
extern "C" int func_000FD720(void* p);
extern "C" void* func_000FDA10(void* p, int a);
extern "C" void func_004C1300(void* s);
extern "C" void func_004C1FC0(void* s);
extern "C" void func_00345A40(void* a, void* b);
extern "C" void func_00348710(void* a, f32 x, f32 y, int b, int c, int d);
extern "C" void func_00348E40(void* a, f32 x, int b, int c);
extern "C" void func_00348BB0(void* a, f32 x, int b, int c);
extern "C" void* func_0047D8A0();
extern "C" int func_0047DAA0(void* p);
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* l);
extern "C" void func_00505020(void* p, int n);
extern "C" void func_002C4C60(void* p, int a, int b);
extern "C" u8 D_00873910;
extern "C" f32 D_0087272C, D_0087271C, D_00872720, D_00872724, D_00872728;
extern "C" s8 D_00872C2C;
extern "C" char* D_00873264;
extern "C" char D_00874A00[];
extern "C" char D_00898510[];
struct Obj { char pad[0xB4]; void* fB4; char pad2[0x18]; char fD0[0x10]; u16 lc; };
struct S { char pad[4]; Obj* o; };
static inline bool done(S* s, int off) { if (func_000FD610((char*)s->o + off) && func_000FD720((char*)s->o + off)) return true; return false; }
static inline char* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00898510);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
#define YIELD(n) do { y = 0; *lc = n; case n: if (y == 0) return 1; } while (0)
extern "C" int func_004C2030(S* s) {
    s8 y = 1;
    u16* lc = &s->o->lc;
    switch (*lc) {
    case 0:
        func_0067ECC8(s->o->fD0, 0, 0xC);
        func_000FD460((char*)s->o + 4, 0x12AA, 0xB, 0, 0);
        while (!done(s, 4)) YIELD(0x371);
        func_004C1300(s);
        func_000FD460((char*)s->o + 0x5C, 0x27, 0xB, 0, 0);
        while (!done(s, 0x5C)) YIELD(0x387);
        func_00345A40(s->o->fB4, (char*)s->o + 0x5C);
        {
            f32 v = 448.0f * D_0087272C;
            if (D_00873910) func_00348710(s->o->fB4, 0.0f, v, 0, 0, 1);
            else func_00348710(s->o->fB4, 256.0f, v, 0, 0, 1);
        }
        s8 r = func_0047DAA0(func_0047D8A0());
        if (!r) {
            func_00348E40(s->o->fB4, D_0087271C, 0, 0);
            func_00348BB0(s->o->fB4, D_00872720, 0, 0);
        } else {
            func_00348E40(s->o->fB4, D_00872724, 0, 0);
            func_00348BB0(s->o->fB4, D_00872728, 0, 0);
        }
        func_000FD460((char*)s->o + 0x88, 0x1273, 0xB, 0, 0);
        while (!done(s, 0x88)) YIELD(0x390);
        func_00505020(*(void**)(inst() + 0xC), 3);
        {
            int t = *(int*)((char*)func_000FDA10((char*)s->o + 0x88, 0) + 0x14);
            func_002C4C60(*(void**)(inst() + 4), 1, t);
        }
        for (;;) { func_004C1FC0(s); YIELD(0x39C); }
    }
    *lc = 0;
    return 3;
}
