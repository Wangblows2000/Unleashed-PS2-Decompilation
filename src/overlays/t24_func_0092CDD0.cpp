#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q92CDD0 { f32 x, y, z, w; Q92CDD0(const Q92CDD0& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct M92CDD0 { f32 m[16]; };
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" M92CDD0 func_001FA1B0(const Q92CDD0& q);
extern "C" M92CDD0 func_001FA410(const CVector_ENM_DAY& v);
extern "C" M92CDD0 func_001FA500(const M92CDD0& a, const M92CDD0& b);
extern "C" u8 D_007C2DD0[];
inline M92CDD0 operator*(const M92CDD0& a, const M92CDD0& b) { return func_001FA500(a, b); }
struct X92CDD0 {
    Q92CDD0 q;
    CVector_ENM_DAY v;
    M92CDD0 m;
    X92CDD0(const Q92CDD0& a, const CVector_ENM_DAY& b) : q(a), v(b) {
        Update();
    }
    void Update() {
        func_001FA490(&m, &(func_001FA410(v) * func_001FA1B0(q)));
    }
    X92CDD0& operator=(const X92CDD0& o) {
        q = o.q;
        func_008CF260(&v, o.v);
        func_001FA490(&m, &o.m);
        return *this;
    }
};
struct CC_002DAA20 {
    X92CDD0 xf;
    CVector_ENM_DAY a;
    CVector_ENM_DAY b;
    u8 pad80[4];
    f32 u84;
    f32 u88;
    u8 pad8C[4];
    s32 u90;
    s32 u94;
    u8 pad98[8];
    CC_002DAA20();
};
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_EnemyShot {
    u8 raw[0x140];
    CC_EnemyShot(const CC_002DAA20& p);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct O92CDD0 {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    Q92CDD0 unk530;
};
extern "C" void func_0092CDD0(O92CDD0* self, f32 fa, f32 fb) {
    CC_002DAA20 p;
    Q92CDD0 q = self->unk530;
    CVector_ENM_DAY pos(self->unk520);
    p.xf = X92CDD0(q, pos);
    func_008CF260(&p.a, *(const CVector_ENM_DAY*)D_007C2DD0);
    p.u90 = 0;
    p.u84 = fa;
    p.u88 = fb;
    p.u94 = 0;
    new CC_EnemyShot(p);
}
