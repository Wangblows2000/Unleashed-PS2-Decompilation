#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_008771D0;
extern W19B D_0087FD80;
extern W19M* D_00872C64;
extern s8 D_00872C54;
extern "C" void func_000D2F60(W19M* m);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" s32 func_000D3110(W19M* m, s32 a);
struct W19T { u32 d[4]; };
extern W19T D_0075ADA0;
struct W19S { u8 p[0x11C]; void* f11C; };
struct CC_DisplayerBase { u32 d[11]; CC_DisplayerBase(W19S* s, s32 a, W19T* t); };
static inline W19M* W19Inst() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_0087FD80);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    return D_00872C64;
}
extern "C" void func_0016AF50(W19S* s) {
    if (!s->f11C) {
        s->f11C = new CC_DisplayerBase(s, func_000D3110(W19Inst(), 2), &D_0075ADA0);
    }
}
