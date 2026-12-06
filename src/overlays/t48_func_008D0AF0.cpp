#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct Q4 {
    f32 x, y, z, w;
    Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct M4 { u8 b[0x40]; };
struct Pl { u8 pad0[0xD0]; CVector_ENM_DAY pos; };
struct O8D0AF0 {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    Q4 unk530;
};
extern "C" Pl* D_00872F48;
extern "C" f32 D_00872918;
extern "C" f32 D_00872920;
extern "C" f32 D_0087291C;
extern "C" f32 fabsf(f32);
extern "C" M4 func_001F8A30(const Q4& q);
extern "C" CVector_ENM_DAY func_001F9C80(const M4& m);
extern "C" f32 func_0067B4B8(f32 y, f32 x);
extern "C" f32 func_00518920(s32 a);
extern "C" f32 func_005189C0(s32 a);
extern "C" Q4 func_001F8AC0(const CVector_ENM_DAY& axis, s32 a);
extern "C" void func_001F8830(Q4* q, const Q4* m);
extern "C" void func_00278B80(O8D0AF0* self, Q4* q);
extern "C" bool func_008D0AF0(O8D0AF0* self) {
    CVector_ENM_DAY p(D_00872F48->pos);
    CVector_ENM_DAY s(self->unk520);
    CVector_ENM_DAY f = func_001F9C80(func_001F8A30(self->unk530));
    f32 dx, dz, ang, sn;
    ang = (f32)(s32)(10430.378f * func_0067B4B8(-f.z, f.x)) * 0.0054931640625f;
    while (ang > 360.0f) {
        ang -= 360.0f;
    }
    while (ang < 0.0f) {
        ang += 360.0f;
    }
    dx = p.x - s.x;
    dz = p.z - s.z;
    sn = func_00518920((s32)(182.04443f * (ang + D_00872918)));
    f32 cs = func_005189C0((s32)(182.04443f * (ang + D_00872918)));
    Q4 q(self->unk530);
    f32 cr = dx * cs - dz * sn;
    if (!(fabsf(cr) <= D_00872920) || dx * sn + dz * cs < 0.0f) {
        if (cr > 0.0f) {
            func_001F8830(&q, &func_001F8AC0(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), (s32)(182.04443f * D_0087291C)));
        } else {
            func_001F8830(&q, &func_001F8AC0(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), (s32)(182.04443f * -D_0087291C)));
        }
        func_00278B80(self, &q);
    } else {
        return true;
    }
    return false;
}
