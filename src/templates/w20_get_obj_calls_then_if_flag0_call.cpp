// Family template: o = get(); a(o); b(o,0x1A); b(o,4); c(o,self+0x90); if (!self->u8[0xE1]) d(self)
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void func_@A1@(void*);
extern "C" void func_@A2@(void*, int);
extern "C" void func_@A3@(void*, void*);
extern "C" void func_@A4@(void*);
extern "C" void func_@SELF@(u8* self) {
    void* o = func_@A0@();
    func_@A1@(o);
    func_@A2@(o, 0x1A);
    func_@A2@(o, 4);
    func_@A3@(o, self + 0x90);
    if (self[0xE1] == 0) func_@A4@(self);
}
