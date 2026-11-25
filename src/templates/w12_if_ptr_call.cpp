// Family template: `if (p) func_@A0@(p);` (e.g. a release/free helper). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(void* p) {
    if (p) func_@A0@(p);
}
