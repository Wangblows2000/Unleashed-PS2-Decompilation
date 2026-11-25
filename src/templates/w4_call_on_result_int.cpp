// Family template: `func_@A1@(func_@A0@(), @N0@);` -- call a getter, pass its result and an integer
// constant to a second function. Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void);
extern "C" void func_@A1@(void* obj, s32 v);
extern "C" void func_@SELF@(void) {
    func_@A1@(func_@A0@(), @N0@);
}
