#include "common.h"
struct S004F9730 {
    s32 f0; s32 f4; s32 f8; char padC[0x8C - 0xC]; s32 f8C; s32 f90; char pad2[0xA4 - 0x94];
    s32 (S004F9730::*fA4)(s32);
    s32 func_004F97F0(s32);
};
extern "C" s32 func_004FA220(S004F9730*);
extern "C" s32 func_004FA3E0(S004F9730*);
extern "C" s32 func_0068BDE0(s32);
extern "C" s32 func_004FA480(S004F9730*, s32, u8*);
extern "C" s32 func_004F9730(S004F9730* s, u8 a3) {
    u8 loc = a3;
    if (func_004FA220(s)) return 0;
    if (s->f90 == 3) {
        if (!func_004FA3E0(s)) return 1;
    } else {
        s->f8C = 0;
    }
    s32 r;
    do {
        r = func_0068BDE0(s->f0);
        s->fA4 = &S004F9730::func_004F97F0;
    } while (func_004FA480(s, r, &loc));
    if (r < 0) return 1;
    return loc;
}
