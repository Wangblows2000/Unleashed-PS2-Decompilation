// Family template: func_@A1@(this, func_@A0@(C(0, 1, 0), this->word@N0@)) (axis-angle rotation, 16-byte
// result by value); then func_@A4@(this + @N2@, func_@A3@(func_@A2@(this + @N1@), C(0, 0, 1))) (rotation
// matrix by value times forward vector; result discarded). Seed ENM_DAY 0x0092CAF0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_C_@A5@_C3
#define DEF_C_@A5@_C3
struct C_@A5@ {
    f32 x;
    f32 y;
    f32 z;
    C_@A5@() {}
    C_@A5@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_@A5@(const C_@A5@& o);
    virtual ~C_@A5@() {}
};
#endif
// C_@A5@ is the vector class (vtable C_008621F8 in ENM_DAY/main; overlays carry their own copy).
struct W15Q_@SELF@ { f32 x, y, z, w; };
struct W15M_@SELF@ { f32 m[16]; };
extern "C" W15Q_@SELF@ func_@A0@(const C_@A5@& axis, s32 angle);
extern "C" void func_@A1@(void* s, const W15Q_@SELF@& q);
extern "C" W15M_@SELF@ func_@A2@(void* q);
extern "C" C_@A5@ func_@A3@(const W15M_@SELF@& m, const C_@A5@& v);
extern "C" C_@A5@ func_@A4@(void* dst, const C_@A5@& v);
extern "C" void func_@SELF@(u8* s) {
    func_@A1@(s, func_@A0@(C_@A5@(0.0f, 1.0f, 0.0f), *(s32*)(s + @N0@)));
    func_@A4@(s + @N2@, func_@A3@(func_@A2@(s + @N1@), C_@A5@(0.0f, 0.0f, 1.0f)));
}
