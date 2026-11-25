// Family template: calls one function with its argument and returns the argument (`this`-returning wrapper,
// e.g. a constructor whose only work is a base/member constructor call). Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a);
extern "C" void* func_@SELF@(void* a) {
    func_@A0@(a);
    return a;
}
