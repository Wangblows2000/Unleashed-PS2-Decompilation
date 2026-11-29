#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct V3 { f32 x, y, z; V3() {} };
struct T84Mat {
    u8 b[0x40];
    T84Mat& operator=(const T84Mat& o);
};
extern "C" void func_001FA490(T84Mat* d, const T84Mat* s);
inline T84Mat& T84Mat::operator=(const T84Mat& o) { func_001FA490(this, &o); return *this; }
extern "C" const T84Mat D_007C2DE0;
extern "C" V3 func_001F97A0(const C_0084A2C0& v);
struct S {
    u8 p0[0x22C];
    u8 b22C;
    u8 p22D[0x310 - 0x22D];
    T84Mat m310;
    s32 f350;
    s32 f354;
    u8 p358[0x364 - 0x358];
    s32 f364;
    u8 p368[0x370 - 0x368];
    V3 v370;
    V3 v37C;
    V3 v388;
    f32 f394;
    u8 p398[0x3B0 - 0x398];
    s32 f3B0;
    u8 b3B4;
};
extern "C" void func_00298E50(S* s) {
    s->b22C = 0;
    s->m310 = D_007C2DE0;
    s->f350 = 0;
    s->f354 = 0;
    s->f364 = 0;
    s->v370 = func_001F97A0(C_0084A2C0(0.0f, 0.0f, 0.0f));
    s->v37C = func_001F97A0(C_0084A2C0(0.0f, 1.0f, 0.0f));
    s->v388 = func_001F97A0(C_0084A2C0(0.0f, 0.0f, 1.0f));
    s->f394 = -1.0f;
    s->b3B4 = 0;
    s->f3B0 = 0;
}
