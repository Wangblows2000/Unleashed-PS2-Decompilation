// Family template (TENTATIVE): as w9_set_flag_vec_y, but y comes from D_@A3@->unk80->unk14 (global object in small
// data): this->unk@N0@ = on; func_@A0@(this + @N1@, on ? vector(0, y, 0) : D_@A1@). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A2@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_@A2@() {}
};
struct W9G80 {
    u8 unk0[0x14];
    f32 unk14;
};
struct W9G {
    u8 unk0[0x80];
    W9G80* unk80;
};
extern "C" {
extern C_@A2@ D_@A1@;
extern W9G* D_@A3@;
C_@A2@ func_@A0@(void* dst, const C_@A2@& v);
}
extern "C" void func_@SELF@(u8* self, s32 on) {
    *(s32*)(self + @N0@) = on;
    if (on) {
        func_@A0@(self + @N1@, C_@A2@(0.0f, D_@A3@->unk80->unk14, 0.0f));
    } else {
        func_@A0@(self + @N1@, D_@A1@);
    }
}
