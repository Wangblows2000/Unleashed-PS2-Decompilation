// Family template: calls two functions in turn with the same single argument (kept in $s0); no return value.
// Possibly an inlined constructor/initialiser chain; real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a);
extern "C" void func_@A1@(void* a);
extern "C" void func_@SELF@(void* a) {
    func_@A0@(a);
    func_@A1@(a);
}
