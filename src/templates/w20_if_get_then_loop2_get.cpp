// Family template: if (func_@A0@(self, 0)) func_@A2@(func_@A0@(self, 0)); for (i = 0; i < 2; i++) if (func_@A1@(self, i))
// func_@A2@(func_@A1@(self, i)). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* o, int i);
extern "C" void* func_@A1@(void* o, int i);
extern "C" void func_@A2@(void* p);
extern "C" void func_@SELF@(void* self) {
    if (func_@A0@(self, 0)) func_@A2@(func_@A0@(self, 0));
    for (int i = 0; i < 2; i++) {
        if (func_@A1@(self, i)) func_@A2@(func_@A1@(self, i));
    }
}
