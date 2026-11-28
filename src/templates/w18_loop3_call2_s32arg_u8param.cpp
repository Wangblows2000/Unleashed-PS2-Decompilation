// Family template: for (i = 0; i < 3; i++) { func_@A0@(this, arg, this->arrA[i], 0); func_@A0@(this, arg, this->arrB[i], 0); }
// arg is a u8 parameter, arrays of 3 s32 at +@N0@ and +@N1@. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct O_@SELF@ { u8 unk0[@N0@]; s32 unkA[3]; u8 pad[@N1@ - @N0@ - 12]; s32 unkB[3]; };
extern "C" void func_@A0@(O_@SELF@*, s32, s32, s32);
extern "C" void func_@SELF@(O_@SELF@* s, u8 a) {
    for (s32 i = 0; i < 3; i++) {
        func_@A0@(s, a, s->unkA[i], 0);
        func_@A0@(s, a, s->unkB[i], 0);
    }
}
