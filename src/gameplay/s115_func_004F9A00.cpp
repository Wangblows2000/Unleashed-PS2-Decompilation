#include "common.h"
struct S004F9A00 {
    s32 f0; s32 f4; s32 f8; char padC[0x8C - 0xC]; s32 f8C; s32 f90; char pad2[0xA4 - 0x94];
    s32 (S004F9A00::*fA4)(s32);
    s32 func_004F9AE0(s32);
};
extern "C" s32 func_004FA220(S004F9A00*);
extern "C" s32 func_004FA3E0(S004F9A00*);
extern "C" s32 func_0068BDA8(s32, s32, s32);
extern "C" void func_00681F90(void*, s32, s32);
extern "C" s32 func_004FA480(S004F9A00*, s32, u8*);
extern "C" s32 func_004F9A00(S004F9A00* s, s32 p1, u8 a3) {
    u8 loc = a3;
    if (func_004FA220(s)) return 0;
    if (s->f90 == 0xB) {
        if (!func_004FA3E0(s)) return 1;
    } else {
        s->f8C = 0;
        func_00681F90((char*)s + 0x4C, p1, 0x3F);
    }
    s32 r;
    do {
        r = func_0068BDA8(s->f4, s->f8, p1);
        s->fA4 = &S004F9A00::func_004F9AE0;
    } while (func_004FA480(s, r, &loc));
    if (r < 0) return 1;
    return loc;
}
