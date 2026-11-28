// Family template: build a 64-byte matrix m = func_@A2@(func_@A1@(C_@A0@(0,0,1), ang, C_@A0@(0,1,0))) (a rotation
// about +Y: axis/angle -> quaternion -> matrix), then func_@A3@(&m, src) (multiply) and func_@A4@(out, &m) (copy to
// out). C_@A0@ is a 12-byte vector class with virtual destructor. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_ROT_@A0@
#define DEF_W18_ROT_@A0@
struct C_@A0@ {
    f32 x; f32 y; f32 z;
    C_@A0@(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_@A0@() {}
};
#endif
#ifndef DEF_W18_ROT_COMMON
#define DEF_W18_ROT_COMMON
struct V4_W18R { f32 x; f32 y; f32 z; f32 w; };
struct Q_W18R { u8 b[0x40]; };
#endif
extern "C" V4_W18R func_@A1@(const C_@A0@&, s32, const C_@A0@&);
extern "C" void func_@A2@(Q_W18R*, const V4_W18R&);
extern "C" void func_@A3@(Q_W18R*, Q_W18R*);
extern "C" void func_@A4@(Q_W18R*, Q_W18R*);
extern "C" void func_@SELF@(Q_W18R* out, s32 unused, Q_W18R* src, s32 ang) {
    Q_W18R m;
    func_@A2@(&m, func_@A1@(C_@A0@(0.0f, 0.0f, 1.0f), ang, C_@A0@(0.0f, 1.0f, 0.0f)));
    func_@A3@(&m, src);
    func_@A4@(out, &m);
}
