#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q921BC0 { f32 x, y, z, w; Q921BC0() {} Q921BC0(const Q921BC0& o) { x = o.x; y = o.y; z = o.z; w = o.w; } };
struct M921BC0 { f32 m[16]; };
struct V3 { f32 v[3]; };
struct Mgr6F8 { u8 pad[0x6F8]; void* p6F8; };
struct S_00921BC0 {
    u8 pad0[0x520];
    CVector_ENM_DAY v520;
    u8 pad530[0x1648 - 0x530];
    s32 i1648;
    s32 i164C;
    s32 i1650;
    s32 i1654;
    u8 pad1658[8];
    CVector_ENM_DAY v1660;
    CVector_ENM_DAY v1670;
    CVector_ENM_DAY v1680;
    CVector_ENM_DAY v1690;
    CVector_ENM_DAY v16A0;
    CVector_ENM_DAY v16B0;
    CVector_ENM_DAY v16C0;
    CVector_ENM_DAY v16D0;
    s32 i16E0;
    s32 i16E4;
    f32 f16E8;
    f32 f16EC;
    f32 f16F0;
    s32 i16F4;
    s32 i16F8;
    u8 pad16FC[0x1708 - 0x16FC];
    f32 f1708;
};
extern "C" {
extern Mgr6F8* D_00872CE8;
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& v);
CVector_ENM_DAY func_00923390(void* s, f32 a, f32 b, s32 c);
CVector_ENM_DAY func_00920F40(void* s);
CVector_ENM_DAY func_0091FAB0(void* s, CVector_ENM_DAY a, CVector_ENM_DAY b);
CVector_ENM_DAY func_0091F990(void* s, CVector_ENM_DAY a, CVector_ENM_DAY b);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008E4F30(const CVector_ENM_DAY& a, f32 f);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 f);
CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY& v);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
f32 func_001F93A0(const CVector_ENM_DAY* v);
Q921BC0 func_001F8AC0(const CVector_ENM_DAY& v, s32 a);
M921BC0 func_001FA1B0(const Q921BC0& q);
CVector_ENM_DAY func_001FA620(const M921BC0& m, const CVector_ENM_DAY& v);
f32 SetObjectCharacter_vfunc01(void* s);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& w);
void func_001F97A0(V3* out, const CVector_ENM_DAY* v);

void func_00298CE0(void* g, s32 h, V3* a, V3* b, V3* c, f32 f);
}
extern "C" f32 fabsf(f32);
extern "C" void func_00921BC0(S_00921BC0* s) {
    if (s->i1648 == 0) return;
    if (s->i1654 == -1) return;
    void* g = D_00872CE8->p6F8;
    if (g == 0) return;
    CVector_ENM_DAY a;
    CVector_ENM_DAY b;
    if (s->i164C == 0) {
        func_008CF260(&a, func_00923390(s, 10.0f, 0.0f, 2));
        if (s->i16F4 != 0) {
            CVector_ENM_DAY e = func_0091F990(s, func_008D0AE0(func_00920F40(s), a), CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
            if (!(fabsf(e.x) <= s->f1708)) {
                f32 lim = e.x > 0.0f ? s->f1708 : -s->f1708;
                func_008CF260(&b, func_0091FAB0(s, CVector_ENM_DAY(e.x - lim, 0.0f, 0.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f)));
            }
        }
    } else {
        func_008CF260(&a, func_00920F40(s));
    }
    CVector_ENM_DAY c;
    CVector_ENM_DAY d;
    CVector_ENM_DAY e2;
    CVector_ENM_DAY p0(s->v1660);
    CVector_ENM_DAY p1(s->v1670);
    CVector_ENM_DAY p3(s->v1690);
    CVector_ENM_DAY p4(s->v16A0);
    if (s->i1650 == 1) {
        CVector_ENM_DAY f = func_0091F990(s, func_008D0AE0(a, s->v520), CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
        func_008CF260(&p0, func_008D0870(func_008CF250(func_001F93C0(f), func_001F93A0(&s->v1690)), s->v16A0));
        func_008CF260(&p1, func_008CF2B0(f));
        func_008CF260(&p3, p0);
        func_008CF260(&p4, p1);
    }
    if (!(s->f16EC < s->f16E8)) {
        if (s->f16EC <= 0.0f) {
            s->f16EC = 1.0f;
            s->f16E8 = 1.0f;
        }
        CVector_ENM_DAY m;
        func_008CF260(&m, func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(s->v16D0, s->v16C0), s->f16E8), s->f16EC), s->v16C0));
        func_008CF260(&p0, func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(p3, s->v16B0), s->f16E8), s->f16EC), s->v16B0));
        func_008CF260(&p1, func_008D0870(func_008E4F30(func_008CF250(func_008D0AE0(p4, m), s->f16E8), s->f16EC), m));
        if (s->i16F4 != s->i16F8) {
            func_008CF260(&b, func_008E4F30(func_008CF250(b, s->f16E8), s->f16EC));
        }
        CVector_ENM_DAY dv = func_008D0AE0(p0, p1);
        if (s->f16F0 != 1.0f) {
            f32 k = (s->f16F0 - 1.0f) * s->f16E8 / s->f16EC;
            f32 sc = k + func_001F93A0(&dv);
            sc *= 1.0f + k;
            func_008CF260(&dv, func_008CF250(func_001F93C0(dv), sc));
        }
        if (s->i16E0 != 0) {
            Q921BC0 q = func_001F8AC0(CVector_ENM_DAY(1.0f, 0.0f, 0.0f), (s32)((f32)s->i16E0 * s->f16E8 / s->f16EC));
            func_008CF260(&dv, func_001FA620(func_001FA1B0(q), dv));
        }
        if (s->i16E4 != 0) {
            Q921BC0 q = func_001F8AC0(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), (s32)((f32)s->i16E4 * s->f16E8 / s->f16EC));
            func_008CF260(&dv, func_001FA620(func_001FA1B0(q), dv));
        }
        func_008CF260(&p0, func_008D0870(p1, dv));
    }
    s->f16E8 = s->f16E8 + SetObjectCharacter_vfunc01(s);
    func_008CF260(&s->v1660, p0);
    func_008CF260(&s->v1670, p1);
    func_008CF260(&s->v1680, b);
    func_001F92E0(&a, b);
    func_008CF260(&c, func_008D0870(a, func_0091FAB0(s, s->v1660, CVector_ENM_DAY(0.0f, 1.0f, 0.0f))));
    func_008CF260(&d, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    func_008CF260(&e2, func_008D0870(a, func_0091FAB0(s, s->v1670, CVector_ENM_DAY(0.0f, 1.0f, 0.0f))));
    V3 qc;
    V3 qd;
    V3 qe;
    func_001F97A0(&qe, &e2);
    func_001F97A0(&qd, &d);
    func_001F97A0(&qc, &c);
    func_00298CE0(g, s->i1654, &qc, &qd, &qe, -1.0f);
}
