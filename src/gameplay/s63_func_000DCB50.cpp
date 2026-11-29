#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_00877240;
extern W19B D_0087C230;
extern W19M* D_00873C08;
extern s8 D_00872C60;
extern "C" void func_00509170(W19M* m);
extern "C" void func_005091C0();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern u32 D_00815CA0[];
extern "C" s32 func_005096A0(W19M* m, u32* h);
extern "C" s32 func_00509500(W19M* m, u32* h, s32 a);
extern "C" s32 func_005256E0(s32 a, s32 b);
extern "C" void func_0051EDE0(s32 a);
#define INIT if (!D_00873C08) { if (!D_00872C60) { func_00509170(&D_00877240); func_00539F80(&D_00877240, func_005091C0, &D_0087C230); D_00872C60 = 1; } D_00873C08 = &D_00877240; }
extern "C" void func_000DCB50(u8* s) {
    if (*(u32*)(s + 0x1C) != D_00815CA0[0]) {
        INIT
        func_00509500(D_00873C08, (u32*)(s + 0x1C), 0);
        INIT
        func_005256E0(func_005096A0(D_00873C08, (u32*)(s + 0x1C)), 0);
    } else { s32 t = *(s32*)(s + 0xC); if (t) func_0051EDE0(t); }
}
