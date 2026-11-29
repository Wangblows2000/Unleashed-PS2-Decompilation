#include "common.h"
struct S004F9900 {
    s32 f0; s32 f4; s32 f8; char padC[0x8C - 0xC]; s32 f8C; s32 f90; char pad2[0xA4 - 0x94];
    s32 (S004F9900::*fA4)(s32);
    s32 func_004F99E0(s32);
};
extern "C" s32 func_004FA220(S004F9900*);
extern "C" s32 func_004FA3E0(S004F9900*);
extern "C" s32 func_0068C148(s32, s32, s32);
extern "C" s32 func_004FA480(S004F9900*, s32, u8*);
extern "C" s32 func_004F9900(S004F9900* s, s32 p1, s32 p2, u8 a3) {
    u8 loc = a3;
    if (func_004FA220(s)) return 0;
    if (s->f90 == 6) {
        if (!func_004FA3E0(s)) return 1;
    } else {
        s->f8C = 0;
    }
    s32 r;
    do {
        r = func_0068C148(s->f0, p1, p2);
        s->fA4 = &S004F9900::func_004F99E0;
    } while (func_004FA480(s, r, &loc));
    if (r < 0) return 1;
    return loc;
}
