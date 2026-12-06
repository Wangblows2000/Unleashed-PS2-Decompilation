#include "common.h"
extern "C" void func_00517E30(void*, s32);
extern "C" void func_001F94C0(void* v);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(s32 v) { func_00517E30(this, v); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 {
    f32 m[16];
    M40() {}
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct Q { f32 x, y, z, w; Q(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct P { s32 p; };
struct G { P* o; };
extern G* D_00872D68;
extern "C" char D_00976B00[];
class UnkVirt_008FC050 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
void func_0039CCF0(void*, const char*, M40*, void*);
void func_001FA0B0(M40* m, const CVector_ENM_NIGH& v);
void func_001F9E80(M40* m, const Q& q);
M40 func_001FA500(const M40& a, const M40& b);
CVector_ENM_NIGH func_008D0240(const M40& m, const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void Vec3_Normalize(CVector_ENM_NIGH* v);
CVector_ENM_NIGH func_008D29A0(const CVector_ENM_NIGH& a, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
M40 func_001FA410(const CVector_ENM_NIGH& v);
}
extern "C" void func_008FC050(UnkVirt_008FC050* self, M40* out) {
    s32 base = D_00872D68->o ? D_00872D68->o->p : 0;
    CVector_ENM_NIGH a(base + 0x14C);
    M40 m;
    CVector_ENM_NIGH b;
    CVector_ENM_NIGH c;
    CVector_ENM_NIGH d;
    func_0039CCF0(*(void**)((u8*)self + 0x594), D_00976B00, &m, 0);
    func_001FA0B0(&m, CVector_ENM_NIGH(-0.10414f, -0.15f, 0.00197f));
    func_001F9E80(&m, Q(-45.0f, 90.0f, -45.0f, 0.0f));
    func_008D0250(&b, func_008D0240(func_001FA500(self->v24(), m), CVector_ENM_NIGH(0.0f, 0.0f, 0.0f)));
    func_008D0250(&c, func_008D2A00(a, b));
    Vec3_Normalize(&c);
    *out = func_001FA410(func_008D1D10(b, func_008D29A0(c, 1.0f)));
}
