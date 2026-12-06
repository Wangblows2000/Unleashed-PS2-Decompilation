#include "common.h"
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
struct S {
    char pad0[0x114];
    void* w114;
    char pad118[0x190 - 0x118];
    CVector v190;
    char pad1a0[0x37C - 0x1A0];
    void* w37C;
    char pad380[0x3CC - 0x380];
    u8 b3CC;
    char pad3cd[0x464 - 0x3CD];
    u8 b464;
};
extern f32 D_00872E4C;
extern "C" f32 fabsf(f32);
extern "C" {
s32 func_001788D0(void*, s32);
s32 func_00167510(void*, s32*, f32*, s32);
f32 func_00167660(s32);
f32 func_0018B3B0(S*, f32);
f32 func_001F93B0(const CVector*);
f32 func_001F93A0(const CVector*);
CVector func_00183720(S*);
CVector func_0016E680(S*);
f32 func_001F9300(const CVector&, const CVector&);
CVector func_0016F6E0(const CVector&, f32);
CVector func_000ED2F0(const CVector&, const CVector&);
void func_00183F10(S*);
}
inline f32 prm(S* self, s32 id) {
    s32 a;
    f32 b;
    return func_00167510(self->w114, &a, &b, id) ? b * func_00167660(a) : D_00872E4C;
}
inline f32 len(const CVector& v) { return func_001F93A0(&v); }
extern "C" void func_0018AC00(S* self, CVector* v, f32 sp) {
    f32 l;
    f32 m;
    f32 s;
    if (func_001788D0(self->w37C, 0x14)) {
        self->b3CC = 0;
        return;
    }
    if (func_001788D0(self->w37C, 0x1D)) {
        self->b3CC = 1;
        return;
    }
    if (!self->b3CC) return;
    s = sp * func_0018B3B0(self, prm(self, 0x47));
    if (func_001F93B0(v) < s * s) {
        s = fabsf(func_001F9300(func_00183720(self), func_0016E680(self)));
        l = len(func_000ED2F0(func_00183720(self), func_0016F6E0(func_0016E680(self), s)));
        s32 a;
        f32 b;
        m = func_00167510(self->w114, &a, &b, 0x49) ? b * func_00167660(a) : D_00872E4C;
        if (self->b464) func_00183F10(self);
        if (func_001F93A0(&self->v190) >= m) {
            m = (10.0f > s) ? 10.0f : s;
            if (l < m * prm(self, 0x4A)) self->b3CC = 0;
        } else {
            self->b3CC = 0;
        }
    }
}
