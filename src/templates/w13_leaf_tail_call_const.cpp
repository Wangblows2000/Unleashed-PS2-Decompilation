// Family template: forwards its first argument to func_@A0@ with the integer constant @N0@ as second argument
// (tail call). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 n);
extern "C" void func_@SELF@(void* p) {
    func_@A0@(p, @N0@);
}
