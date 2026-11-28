#include "common.h"
struct G { u8 p[0x70]; s32 u70; };
struct S { u8 p0[0x60]; u8 u60[0x54]; s32 uB4; s32 uB8; s32 uBC; s32 uC0; u8 p1[0xE4 - 0xC4]; s32 uE4; };
extern G* D_00872CE8;
extern "C" void func_0023B040(S*, s32, void*);
extern "C" s32 func_009923E0(S*, s32);
extern "C" void func_009924B0(S*);
extern "C" void func_00992320(S* s) {
    if (s->uC0 != 0) {
        func_0023B040(s, s->uB4, s->u60);
        if (s->uBC != 0) s->uBC = 0;
        if (s->uB8 != 0) {
            if (func_009923E0(s, s->uE4) != 0) {
                if (s->uE4 == 1) { s->uE4 = 2; func_009924B0(s); s->uBC = 1; }
                else if (s->uE4 == 2) { D_00872CE8->u70 = 0; s->uB8 = 0; }
            }
        }
    }
}
