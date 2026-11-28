// Family template: p = *(u8**)(D_@A0@ + @N0@); *(s32*)(self+@N3@) = *(s32*)(p+@N1@); *(s32*)(self+@N4@) = *(s32*)(p+@N2@),
// D_@A0@ a small-data pointer. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@SELF@(u8* self) {
    u8* p = *(u8**)(D_@A0@ + @N0@);
    *(s32*)(self + @N3@) = *(s32*)(p + @N1@);
    *(s32*)(self + @N4@) = *(s32*)(p + @N2@);
}
