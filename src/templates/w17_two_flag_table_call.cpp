// Family template: selects a float from one of four slots of the table returned by func_@A0@() with two int flags of
// this (+@N4@ and +@N5@) and passes it to func_@A1@(this, f32). TENTATIVE roles.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@();
extern "C" void func_@A1@(u8* self, f32 v);
extern "C" void func_@SELF@(u8* self) {
    if (*(s32*)(self + @N4@) == 0) {
        if (*(s32*)(self + @N5@) == 0) {
            func_@A1@(self, *(f32*)(func_@A0@() + @N0@));
        } else {
            func_@A1@(self, *(f32*)(func_@A0@() + @N1@));
        }
    } else {
        if (*(s32*)(self + @N5@) == 0) {
            func_@A1@(self, *(f32*)(func_@A0@() + @N2@));
        } else {
            func_@A1@(self, *(f32*)(func_@A0@() + @N3@));
        }
    }
}
