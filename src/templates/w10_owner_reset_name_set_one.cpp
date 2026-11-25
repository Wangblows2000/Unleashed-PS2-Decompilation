// Family template: e = func_@A0@() (owner); func_@A1@(e + @N0@, D_@A2@) (name-like class C_@A3@ assigned, copy
// discarded); then the f32 at e + @N1@ = 1.0f. Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    u32 unk0[3];
    virtual ~C_@A3@() {}
    virtual void unk_v1();
};
extern "C" u8* func_@A0@();
extern "C" const C_@A3@ D_@A2@;
extern "C" C_@A3@ func_@A1@(void* dst, const C_@A3@& src);
extern "C" void func_@SELF@() {
    u8* e = func_@A0@();
    func_@A1@(e + @N0@, D_@A2@);
    *(f32*)(e + @N1@) = 1.0f;
}
