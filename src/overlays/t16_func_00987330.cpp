#include "common.h"
extern "C" void func_001F94C0(void* d);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX() { func_001F94C0(this); }
    virtual ~CVector_PHOENIX() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M() {} M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" void* func_00987860(void* s);
extern "C" s32 func_00322280(void* p);
extern "C" void func_003225D0(void* p, f32 t, M* m);
extern "C" CVector_PHOENIX func_001F9C80(const M& m);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00987570(const CVector_PHOENIX& a);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX& a);
extern "C" void func_001F9E80(M* m, const void* q);
extern "C" void func_00987910(void* s, CVector_PHOENIX* a, CVector_PHOENIX* b);
extern "C" void func_00278C80(void* s, CVector_PHOENIX* v, CVector_PHOENIX* w, f32 a, f32 b, f32 c);
struct T16O7330 {
    u8 p0[0x520]; CVector_PHOENIX u520; u8 u530[0xA04 - 0x530]; s32 ua04; u8 p1[0xA54 - 0xA08];
    f32 ua54; f32 ua58; f32 ua5c; u8 p2[0xAE0 - 0xA60]; CVector_PHOENIX uae0; u8 p3[0xB50 - 0xAF0];
    CVector_PHOENIX ub50; u8 p4[0xCC0 - 0xB60]; CVector_PHOENIX ucc0;
};
extern "C" void func_00987330(T16O7330* s, s32 flag) {
    CVector_PHOENIX v;
    void* p = func_00987860(s);
    if (func_00322280(p)) {
        M m;
        if (s->ua04 == 2) {
            func_003225D0(p, s->ua54, &m);
            func_00984190(v, func_001F9C80(m));
            if (s->ua58 == 0.0f) {
                func_00984190(v, func_00987570(v));
            }
        } else {
            f32 d = s->ua5c;
            f32 t = s->ua54 + d / 2.0f;
            if (t > d) t = t - d;
            func_003225D0(p, t, &m);
            func_00984190(v, func_00984D10(s->ub50, s->u520));
            func_00984190(v, func_001F93C0(v));
        }
        M m2(D_007C2DE0);
        func_001F9E80(&m2, s->u530);
        func_00984190(s->ucc0, func_001F9C80(m2));
        if (flag) {
            CVector_PHOENIX t = func_00984D10(s->u520, s->uae0);
            t.y = 0.0f;
            func_00987910(s, &t, &s->ucc0);
        }
        func_00278C80(s, &v, &s->ucc0, 0.5f, 4.0f, 10.0f);
    }
}
