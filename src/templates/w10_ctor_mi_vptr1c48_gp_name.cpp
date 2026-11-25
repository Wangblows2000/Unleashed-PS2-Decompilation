// Family template: constructor of a class with two vtable pointers (+0x1C, +0x48), written out as a plain
// function (see w10_ctor_mi_vptr1c48_word0): base constructor func_@A0@(this); vptrs D_@A1@ / D_@A2@;
// this->unk0 = D_@A3@ ($gp word); then a temporary of the 16-byte name-like class C_@A4@ built by
// func_@A5@(&tmp, this + @N0@) is passed to func_@A6@(this, &tmp). Returns this. Interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A1@[];
extern "C" u8 D_@A2@[];
extern "C" u32 D_@A3@;
struct C_@A4@;
extern "C" void func_@A5@(C_@A4@* self, void* src);
struct C_@A4@ {
    u32 unk0[3];
    C_@A4@(void* src) { func_@A5@(this, src); }
    virtual ~C_@A4@() {}
    virtual void unk_v1();
};
extern "C" void func_@A0@(u8* self);
extern "C" void func_@A6@(u8* self, const C_@A4@& n);
extern "C" u8* func_@SELF@(u8* self) {
    func_@A0@(self);
    *(void**)(self + 0x1C) = D_@A1@;
    *(void**)(self + 0x48) = D_@A2@;
    *(u32*)self = D_@A3@;
    func_@A6@(self, C_@A4@(self + @N0@));
    return self;
}
