#include "common.h"
struct S004F95D0 {
    s32 f0; s32 f4; s32 f8; char padC[0x8C - 0xC]; s32 f8C; s32 f90; s32 f94; s32 f98; char pad9C[0xA4 - 0x9C];
    s32 (S004F95D0::*fA4)(s32);
    s32 func_004F9710(s32);
};
extern "C" s32 func_004FA220(S004F95D0*);
extern "C" s32 func_004FA3E0(S004F95D0*);
extern "C" s32 func_0068BC80(s32, s32, s32, s32);
extern "C" void func_00681F90(void*, s32, s32);
extern "C" s32 func_004FA480(S004F95D0*, s32, u8*);
extern "C" s32 func_004F95D0(S004F95D0* s, s32 p1, s32 p2, u8 a3) {
    u8 loc = a3;
    if (func_004FA220(s)) return 0;
    if (s->f90 == 2) {
        if (!func_004FA3E0(s)) return 1;
    } else {
        if (s->f0 != -1) {
            s->f98 = 0x18;
            return 1;
        }
        s->f8C = 0;
        func_00681F90((char*)s + 0x4C, p1, 0x3F);
    }
    s32 r;
    do {
        s32 m = 0;
        switch (p2) {
        case 0: m = 1; break;
        case 1: m = 2; break;
        case 2: m = 0x202; break;
        }
        r = func_0068BC80(s->f4, s->f8, p1, m);
        s->fA4 = &S004F95D0::func_004F9710;
    } while (func_004FA480(s, r, &loc));
    if (r < 0) return 1;
    return loc;
}
