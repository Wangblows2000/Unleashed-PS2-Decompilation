// Family template (TENTATIVE): owner = func_@A0@(state); func_@A1@(owner + @N0@, D_@A2@) (zero vector assign, result
// with vptr C_@A3@ discarded); func_@A4@(owner, @N1@, 0, 0, 1.0f). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A3@() {}
};
extern "C" {
extern C_@A3@ D_@A2@;
u8* func_@A0@(void* state);
C_@A3@ func_@A1@(void* dst, const C_@A3@& v);
void func_@A4@(void* owner, s32 id, s32 a, s32 b, f32 t);
}
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    func_@A1@(o + @N0@, D_@A2@);
    func_@A4@(o, @N1@, 0, 0, 1.0f);
}
