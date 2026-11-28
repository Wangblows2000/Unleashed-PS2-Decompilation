// Family template: func_@A2@(func_@A1@(func_@A0@()), 3); if (func_@A4@(func_@A3@(o, 0)) >= @N0@) { w =
// func_@A5@(func_@A3@(o, 0)); func_@A7@(func_@A6@(func_@A0@()), 1, w); }. Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void* p);
extern "C" void func_@A2@(void* p, int n);
extern "C" void* func_@A3@(void* o, int i);
extern "C" int func_@A4@(void* p);
extern "C" int func_@A5@(void* p);
extern "C" void* func_@A6@(void* p);
extern "C" void func_@A7@(void* a, int b, int c);
extern "C" void func_@SELF@(void* unused, void* o) {
    func_@A2@(func_@A1@(func_@A0@()), 3);
    if (func_@A4@(func_@A3@(o, 0)) >= @N0@) {
        int w = func_@A5@(func_@A3@(o, 0));
        func_@A7@(func_@A6@(func_@A0@()), 1, w);
    }
}
