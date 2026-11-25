// Family template: this->unkC = D_@A0@ (vtable-like address); func_@A1@(this, a); return this.
// Shape of an inlined constructor; real types and names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A1@(void* a, void* b);
extern "C" u8 D_@A0@[];
#ifndef DEF_W3_UNKOBJC
#define DEF_W3_UNKOBJC
struct UnkObjC { u8 unk0[0xC]; void* unkC; };
#endif
extern "C" UnkObjC* func_@SELF@(UnkObjC* self, void* a) {
    self->unkC = D_@A0@;
    func_@A1@(self, a);
    return self;
}
