// Family template: `if (byte +N0) func_@A1@(this); (void)func_@A2@(this + N1, arg); byte +N2 = 1;` where
// func_@A2@ returns the small polymorphic value class C_@A0@ (see w12_return_value_from_init) through the
// hidden pointer and the temporary is destroyed at once (vptr restore). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_RVALNC_@A0@
#define DEF_W12_RVALNC_@A0@
class C_@A0@ {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A0@() { unk0 = unk4 = unk8 = 0; }
    virtual ~C_@A0@() {}
    virtual void unk_key();
};
#endif
extern "C" void func_@A1@(u8* self);
extern "C" C_@A0@ func_@A2@(u8* p, void* arg);
extern "C" void func_@SELF@(u8* self, void* arg) {
    if (self[@N0@]) func_@A1@(self);
    func_@A2@(self + @N1@, arg);
    self[@N2@] = 1;
}
