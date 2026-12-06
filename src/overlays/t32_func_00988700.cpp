#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX() { func_001F94C0(this); }
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct V4 {
    f32 x, y, z, w;
    V4& operator=(const V4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
struct Q { u8 b[0x40]; };
struct O {
    u8 p0[0x520]; CVector_PHOENIX u520; CVector_PHOENIX u530; u8 p1[0x9A0 - 0x540]; CVector_PHOENIX u9A0; f32 u9B0; s32 u9B4;
    u8 p2[0xA60 - 0x9B8]; f32 uA60; u8 p3[4]; f32 uA68; u8 p4[0xAE0 - 0xA6C];
    CVector_PHOENIX uAE0; u8 p5[0x10]; CVector_PHOENIX uB00; CVector_PHOENIX uB10; u8 p6[0xB54 - 0xB20]; f32 uB54;
    u8 p7[0xCC0 - 0xB58]; CVector_PHOENIX uCC0; f32 uCD0; u8 p8[0xC]; V4 uCE0;
};
extern "C" Q D_007C2DE0;
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D00(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX& a);
extern "C" CVector_PHOENIX func_001F9C80(const Q&);
extern "C" void func_001F94D0(CVector_PHOENIX*, f32);
extern "C" f32 func_001F94F0(CVector_PHOENIX*, CVector_PHOENIX*);
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_001F9E80(Q*, CVector_PHOENIX*);
extern "C" void func_00278C80(O*, CVector_PHOENIX*, CVector_PHOENIX*, f32, f32, f32);
extern "C" void func_00987910(O*, CVector_PHOENIX*, CVector_PHOENIX*);
extern "C" V4 func_001F8AC0(const CVector_PHOENIX&, s32);
extern "C" s32 func_00988700(O* s) {
    if (s->u9B4) {
        CVector_PHOENIX a(s->u9A0.x, 0.0f, s->u9A0.z);
        CVector_PHOENIX b(s->u520.x, 0.0f, s->u520.z);
        f32 d = func_001F94F0(&a, &b);
        CVector_PHOENIX dir = func_00984D10(s->u9A0, s->u520);
        func_00984190(dir, func_001F93C0(dir));
        func_001F94D0(&dir, 2.0f);
        func_00984190(s->uB00, s->uB10);
        func_00984190(s->uB10, func_00984D00(func_00984D00(dir, s->uB00), s->uCC0));
        func_00984190(s->uB10, func_001F93C0(s->uB10));
        func_001F94D0(&s->uB10, s->uA60);
        if (s->u520.y < 3.0f + s->uB54) s->uB10.y = 0.0f;
        {
            CVector_PHOENIX v2;
            func_00984190(v2, func_00984D10(s->u520, s->uAE0));
            v2.y = 0.0f;
            Q m;
            func_001FA490(&m, &D_007C2DE0);
            func_001F9E80(&m, &s->u530);
            func_00984190(s->uCC0, func_001F9C80(m));
            func_00278C80(s, &v2, &s->uCC0, 0.1f, 4.0f, 10.0f);
            func_00987910(s, &v2, &s->uCC0);
        }
        if (d < s->u9B0) {
            s->u9B4 = 0;
        } else if (d < 20.0f + s->u9B0) {
            s->uA60 = s->uA60 - 3.0f;
            if (s->uA60 <= s->uA68) s->uA60 = s->uA68;
            f32 dv = 0.0f;
            if (s->uCD0 < 0.0f || s->uCD0 > 0.0f) dv = -0.1f * s->uCD0;
            else s->uCD0 = 0.0f;
            s->uCD0 = s->uCD0 + dv;
            s->uCE0 = func_001F8AC0(CVector_PHOENIX(0.0f, 0.0f, 1.0f), (s32)(182.04443f * s->uCD0));
        }
    }
    return 1;
}
