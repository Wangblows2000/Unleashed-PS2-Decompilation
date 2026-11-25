// Family template: call another function with the first argument passed twice, as a tail jump
// (`j func; daddu $a1, $a0, $zero`). @A0@ the callee.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, void* q);
extern "C" void func_@SELF@(void* p) {
    func_@A0@(p, p);
}
