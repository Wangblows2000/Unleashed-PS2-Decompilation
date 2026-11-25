// Family template: o = (word at +@N0@)->word at +@N1@; returns func_@A0@(o) when o is set, else 0. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@A0@(void* o);
extern "C" u32 func_@SELF@(u8* self) {
    void* o = *(void**)(*(u8**)(self + @N0@) + @N1@);
    if (!o) return 0;
    return func_@A0@(o);
}
