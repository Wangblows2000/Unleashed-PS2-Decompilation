// Family template: func_@A0@(this); func_@A1@(this); if (this->unkN0) func_@A2@(this).
// SYMBOL: func_@SELF@
#include "common.h"
struct W22S_@SELF@ { u8 unk0[@N0@]; u32 unkN; };
extern "C" void func_@A0@(void* self);
extern "C" void func_@A1@(void* self);
extern "C" void func_@A2@(void* self);
extern "C" void func_@SELF@(W22S_@SELF@* self) {
    func_@A0@(self);
    func_@A1@(self);
    if (self->unkN) func_@A2@(self);
}
