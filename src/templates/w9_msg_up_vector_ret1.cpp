// Family template (TENTATIVE): message handler: if !func_@A0@(this) return 0; t = func_@A1@(this + @N0@,
// vector(0, 1.0f, 0)); func_@A2@(msg->unk10, t) (result discarded); return 1. Vector class has its vptr C_@A3@ at
// +0xC (trivially destroyed). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A3@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A3@(const C_@A3@& o);
    virtual ~C_@A3@() {}
};
extern "C" {
s32 func_@A0@(void* self);
C_@A3@ func_@A1@(void* pos, const C_@A3@& v);
C_@A3@ func_@A2@(void* dst, const C_@A3@& v);
}
extern "C" s32 func_@SELF@(u8* self, u8* msg) {
    if (!func_@A0@(self)) {
        return 0;
    }
    func_@A2@(*(void**)(msg + 0x10), func_@A1@(self + @N0@, C_@A3@(0.0f, 1.0f, 0.0f)));
    return 1;
}
