// Family template (TENTATIVE): if h == limit (f32 +@N0@ and +@N1@): h = 1.5f + func_@A0@(this).y (vector temporary,
// vptr C_@A1@ at +0xC) and clamp h to at most limit; otherwise h = limit. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A1@() {}
};
extern "C" C_@A1@ func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self) {
    if (*(f32*)(self + @N0@) == *(f32*)(self + @N1@)) {
        *(f32*)(self + @N0@) = 1.5f + func_@A0@(self).y;
        if (*(f32*)(self + @N0@) > *(f32*)(self + @N1@)) {
            *(f32*)(self + @N0@) = *(f32*)(self + @N1@);
        }
    } else {
        *(f32*)(self + @N0@) = *(f32*)(self + @N1@);
    }
}
