// Family template: factory `return new T(a, b);` -- operator new(@N0@) then, if non-null, the out-of-line
// constructor at @A0@ (returns `this`) with two pointer arguments. Written as an explicit operator new call
// plus an address-based constructor call because the class is unknown (see w4_new_ctor1).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* self, void* a, void* b);
extern "C" void* func_@SELF@(void* a, void* b) {
    void* p = ::operator new(@N0@);
    if (p) {
        p = func_@A0@(p, a, b);
    }
    return p;
}
