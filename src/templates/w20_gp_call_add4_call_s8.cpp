// Family template: func_@A2@(self, (s8)func_@A1@((u8*)func_@A0@(D_@A3@) + 4));
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A3@;
extern "C" u8* func_@A0@(void* p);
extern "C" int func_@A1@(u8* p);
extern "C" void func_@A2@(void* self, s8 v);
extern "C" void func_@SELF@(void* self) {
    func_@A2@(self, (s8)func_@A1@(func_@A0@(D_@A3@) + 4));
}
