// Family template: forward the first argument plus a constant 0 second argument, compiled as a tail jump
// (`j func; daddu $a1, $zero, $zero`), e.g. a default-argument wrapper. @A0@ the callee.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v);
extern "C" void func_@SELF@(void* p) {
    func_@A0@(p, 0);
}
