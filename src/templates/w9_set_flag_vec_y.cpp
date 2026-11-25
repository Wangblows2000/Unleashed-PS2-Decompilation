// Family template (TENTATIVE): this->unk@N0@ = on; then func_@A0@(this + @N1@, v) with v = vector (0, y, 0) when on,
// else the constant vector D_@A1@; the vector class has its vptr C_@A2@ at +0xC (trivially destroyed). The result
// of func_@A0@ (same class) is discarded. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A2@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_@A2@() {}
};
extern "C" {
extern C_@A2@ D_@A1@;
C_@A2@ func_@A0@(void* dst, const C_@A2@& v);
}
extern "C" void func_@SELF@(u8* self, s32 on, f32 y) {
    *(s32*)(self + @N0@) = on;
    if (on) {
        func_@A0@(self + @N1@, C_@A2@(0.0f, y, 0.0f));
    } else {
        func_@A0@(self + @N1@, D_@A1@);
    }
}
