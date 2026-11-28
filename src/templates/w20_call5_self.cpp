// Family template: five calls with the same this pointer.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
extern "C" void func_@A2@(void* p);
extern "C" void func_@A3@(void* p);
extern "C" void func_@A4@(void* p);
extern "C" void func_@SELF@(void* p) {
    func_@A0@(p);
    func_@A1@(p);
    func_@A2@(p);
    func_@A3@(p);
    func_@A4@(p);
}
