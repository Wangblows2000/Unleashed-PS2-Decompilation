/* t10: ENM_NIGH 0x008DC400, 308 bytes. Read a transform through a virtual getter, query a reference matrix, take the direction to a point, convert its heading to an angle, build a rotation about the up axis and apply it to the owner; the angle is stored at +0xA3C; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F94C0(void* v);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_008DC400 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
extern "C" u8 D_009739F8[];
struct M;
extern "C" CVector_ENM_NIGH func_001F9D00(M* m);
struct M { char b[0x40]; };
extern "C" void func_001FA490(void* m, void* p);
struct MD { char b[0x40]; MD(void* p) { func_001FA490(this, p); } };
extern "C" void func_0039CCF0(s32 h, void* name, M* out, MD* in);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, void* b);
extern "C" CVector_ENM_NIGH func_008D2A00(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" f32 func_0067B4B8(f32 y, f32 x);
extern "C" void func_001F8AC0(void* q, const CVector_ENM_NIGH* axis, s32 ang);
struct Q { f32 v[4]; Q(const CVector_ENM_NIGH& axis, s32 ang) { func_001F8AC0(this, &axis, ang); } };
extern "C" void func_00278BB0(UnkVirt_008DC400* o, Q* q);
extern "C" void func_008DC400(void* out, UnkVirt_008DC400* o, s32 k) {
    MD md(o->v24());
    M m;
    CVector_ENM_NIGH a;
    func_0039CCF0(*(s32*)((u8*)o + 0x594), D_009739F8, &m, &md);
    func_008D0250(&a, (u8*)o + 0x520);
    CVector_ENM_NIGH d = func_008D2A00(&a, func_001F9D00(&m));
    s32 ang = (s32)(10430.378f * func_0067B4B8(-d.z, d.x)) - 0x4000;
    Q q(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), ang);
    func_00278BB0(o, &q);
    *(s32*)((u8*)o + 0xA3C) = ang;
}
