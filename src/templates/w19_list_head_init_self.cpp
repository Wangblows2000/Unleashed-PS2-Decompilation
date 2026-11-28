// Family template: func_@A0@(self); self->next = self; self->prev = self; return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" s32* func_@SELF@(s32* self) {
    func_@A0@(self);
    self[1] = (s32)self;
    self[0] = (s32)self;
    return self;
}
