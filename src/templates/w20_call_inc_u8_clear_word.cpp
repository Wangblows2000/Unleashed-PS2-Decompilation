// Family template: func_@A0@(self, 0); self->u8@@N0@++; self->w@@N1@ = 0;
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, int v);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self, 0);
    self[@N0@]++;
    *(u32*)(self + @N1@) = 0;
}
