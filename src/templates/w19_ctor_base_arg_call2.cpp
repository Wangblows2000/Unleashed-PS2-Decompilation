// Family template: constructor of C_@A0@ : CC_@A1@ (out-of-line base constructor taking @N0@): body calls
// func_@A2@(this, @N1@) then func_@A2@(this, @N2@); returns this. Names unknown.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
struct UnkObjBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkObjBase();
};
struct CC_@A1@ : UnkObjBase {
    u8 unk[0x60 - 4];
    CC_@A1@(s32 a);
};
struct C_@A0@;
extern "C" void func_@A2@(C_@A0@* self, s32 v);
struct C_@A0@ : CC_@A1@ {
    C_@A0@();
    virtual ~C_@A0@();
};
C_@A0@::C_@A0@() : CC_@A1@(@N0@) {
    func_@A2@(this, @N1@);
    func_@A2@(this, @N2@);
}
