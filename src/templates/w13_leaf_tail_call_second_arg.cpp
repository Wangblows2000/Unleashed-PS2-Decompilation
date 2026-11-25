// Family template: tail call func_@A0@(b), dropping the first argument. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* b);
extern "C" void func_@SELF@(void* a, void* b) {
    func_@A0@(b);
}
