// Family template: forwards its two arguments unchanged to one function and converts the result to a bool via
// a local flag (`r = false; if (f(a, b)) r = true;`), which gives the $s0 save/restore and beql shape.
// Argument types and real names unknown (the callee at the seed uses $a0 and $a1).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* a, void* b);
extern "C" bool func_@SELF@(void* a, void* b) {
    bool r = false;
    if (func_@A0@(a, b)) r = true;
    return r;
}
