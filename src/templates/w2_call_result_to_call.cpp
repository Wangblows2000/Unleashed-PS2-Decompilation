// Family template: `g(f());` with no arguments to f and no return value: two calls in a small frame.
// @A0@ f, @A1@ g (may be the same function: both declared variadic so one declaration fits both uses; the
// call code for these arguments is the same as with prototypes). Owners unknown; address-based free functions.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(...);
extern "C" void* func_@A1@(...);
extern "C" void func_@SELF@() {
    func_@A1@(func_@A0@());
}
