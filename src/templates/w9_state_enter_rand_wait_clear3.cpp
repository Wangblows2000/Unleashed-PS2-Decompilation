// Family template (TENTATIVE): owner = func_@A0@(state); owner->unk@N0@ = 0; owner->unk@N1@ = 0;
// owner->unk@N2@ = func_@A1@(owner, owner->unk@N3@, owner->unk@N4@) (f32, random in range); owner words
// +@N5@[0..2] = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Arr3 {
    u8 pad[@N5@];
    u32 a[3];
};
extern "C" u8* func_@A0@(void* state);
extern "C" f32 func_@A1@(void* owner, f32 lo, f32 hi);
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    u32 i;
    *(u32*)(o + @N0@) = 0;
    *(u32*)(o + @N1@) = 0;
    *(f32*)(o + @N2@) = func_@A1@(o, *(f32*)(o + @N3@), *(f32*)(o + @N4@));
    for (i = 0; i < 3; i++) {
        ((W9Arr3*)o)->a[i] = 0;
    }
}
