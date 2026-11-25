// Family template: `return m ? func_@A0@(m) : 0.0f;` for a pointer member at this+@N0@ (float result).
// Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(void* p);
extern "C" f32 func_@SELF@(u8* self) {
    void* p = *(void**)(self + @N0@);
    if (p) {
        return func_@A0@(p);
    }
    return 0.0f;
}
