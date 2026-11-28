// Family template: self->w0 = 0; func_@A0@(self); return self.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void* func_@SELF@(u32* self) {
    self[0] = 0;
    func_@A0@(self);
    return self;
}
