#include "common.h"
struct S9800 {
    s32 f0; char pad[0x8C - 4]; s32 f8C; s32 f90; char pad2[0xA4 - 0x94];
    s32 (S9800::*fA4)(s32);
    s32 func_004F98E0(s32);
};
extern "C" s32 func_004FA220(S9800*);
extern "C" s32 func_004FA3E0(S9800*);
extern "C" s32 func_0068C030(s32, s32, s32);
extern "C" s32 func_004FA480(S9800*, s32, u8*);
extern "C" s32 func_004F9800(S9800* s, s32 p1, s32 p2, u8 a3) {
    u8 loc = a3;
    if (func_004FA220(s)) return 0;
    if (s->f90 == 5) {
        if (!func_004FA3E0(s)) return 1;
    } else {
        s->f8C = 0;
    }
    s32 r;
    do {
        r = func_0068C030(s->f0, p1, p2);
        s->fA4 = &S9800::func_004F98E0;
    } while (func_004FA480(s, r, &loc));
    if (r < 0) return 1;
    return loc;
}
