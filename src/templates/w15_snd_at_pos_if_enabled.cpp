// Family template: if D_@A0@ is set and the word at +@N1@ of *D_@A1@ is 0, plays sound @N2@ at
// p = func_@A2@(this + @N0@) (12-byte position assigned from the returned temporary) with func_@A3@(id, p, 0, 0, 0.0f).
// Seed ENM_DAY 0x008F2D00. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15P_@SELF@ { f32 v[3]; };
extern "C" s32 D_@A0@;
extern "C" u8* D_@A1@;
extern "C" W15P_@SELF@ func_@A2@(void* m);
extern "C" void func_@A3@(s32 id, const W15P_@SELF@& p, s32 a, s32 b, f32 r);
extern "C" void func_@SELF@(u8* s) {
    if (D_@A0@ && !*(s32*)(D_@A1@ + @N1@)) {
        W15P_@SELF@ q;
        q = func_@A2@(s + @N0@);
        func_@A3@(@N2@, q, 0, 0, 0.0f);
    }
}
