// Family template: func_@A0@(p); if (p) func_@A1@(p);
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@(void* p) {
    func_@A0@(p);
    if (p) func_@A1@(p);
}
