#include "common.h"
extern "C" s16 D_00802D20[];
extern "C" void* func_00364F90(void);
extern "C" s32 func_003654F0(void* p, s32 id);
extern "C" void* func_0040E580(void);
extern "C" u16 func_0040E5E0(void* p);
struct S4AF760 { char pad0[0x664]; s16 h664; char pad666[0x678 - 0x666]; s16 h678; };
extern "C" void func_004AF760(S4AF760* s) {
    if (func_003654F0(func_00364F90(), 0xC)) {
        s->h678 = 0;
    } else if (func_003654F0(func_00364F90(), 0xD)) {
        s->h678 = 1;
    } else if (func_003654F0(func_00364F90(), 0xE)) {
        s->h678 = 2;
        s->h664 = D_00802D20[s->h678] + func_0040E5E0(func_0040E580()) / 12;
        return;
    } else if (func_003654F0(func_00364F90(), 0xF)) {
        s->h678 = 3;
    } else {
        s->h678 = 0;
    }
    if (s->h664 == 0) s->h664 = D_00802D20[s->h678];
}
