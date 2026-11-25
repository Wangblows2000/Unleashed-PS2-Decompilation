// Family template: `if (p) func_@A0@(p, 1); return 0;` (destroy-and-free call with flag 1 on a non-null
// pointer, e.g. `delete p` of a class with a non-virtual out-of-line destructor). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 flags);
extern "C" s32 func_@SELF@(void* p) {
    if (p) func_@A0@(p, 1);
    return 0;
}
