// Family template: func_@A0@(@N0@, this + @N1@, 0, 0, 500.0f) (sound at position); func_@A1@(this + @N2@,
// C_@A3@(0, 1, 0)) (result discarded); func_@A2@(this + @N2@, 5.0f); this->float@N3@ = this->float@N4@.
// Seed ENM_DAY 0x008D7A30. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A3@_FN
#define DEF_C_@A3@_FN
struct C_@A3@;
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A3@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_@A3@() {}
};
#endif
// C_@A3@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
extern "C" void func_@A0@(s32 id, const C_@A3@& pos, s32 a, s32 b, f32 r);
extern "C" C_@A3@ func_@A1@(void* dst, const C_@A3@& v);
extern "C" void func_@A2@(void* v, f32 f);
extern "C" void func_@SELF@(u8* s) {
    func_@A0@(@N0@, *(C_@A3@*)(s + @N1@), 0, 0, 500.0f);
    func_@A1@(s + @N2@, C_@A3@(0.0f, 1.0f, 0.0f));
    func_@A2@(s + @N2@, 5.0f);
    *(f32*)(s + @N3@) = *(f32*)(s + @N4@);
}
