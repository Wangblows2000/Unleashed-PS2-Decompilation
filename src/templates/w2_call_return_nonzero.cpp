// Family template: return whether another function's result is non-null/non-zero (`jal f; sltu $v0, $zero,
// $v0`), e.g. `bool valid() { return get() != 0; }`. @A0@ the callee.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" bool func_@SELF@() {
    return func_@A0@() != 0;
}
