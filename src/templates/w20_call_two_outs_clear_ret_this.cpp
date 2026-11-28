// Family template: two int locals passed by address to func_@A0@(self, &a, &b); self->w@N0@ = 0; return self.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, int* a, int* b);
extern "C" u8* func_@SELF@(u8* self) {
    int a, b;
    func_@A0@(self, &a, &b);
    *(u32*)(self + @N0@) = 0;
    return self;
}
