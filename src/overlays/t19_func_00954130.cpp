#include "common.h"
extern "C" void func_001F94C0(void* v);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_00954130 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void* v24();
};
extern "C" UnkVirt_00954130* func_00164070(void* a);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F9C90(void* m);
extern "C" CVector_ENM_NIGH func_001F9CA0(void* m);
extern "C" void Vec3_Normalize(CVector_ENM_NIGH* v);
extern "C" void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" char* func_002EF2E0();
extern "C" void func_00954130(char* self, CVector_ENM_NIGH* p) {
    UnkVirt_00954130* s = func_00164070(self);
    char* b = (char*)s;
    CVector_ENM_NIGH v;
    if (*(s32*)(self + 0x74) != 0) {
        func_008D0250(&v, func_001F9C90(s->v24()));
    } else {
        func_008D0250(&v, func_001F9CA0(s->v24()));
    }
    Vec3_Normalize(&v);
    func_001F94D0(&v, 20.0f);
    func_008D0250(p, func_008D1D10(*p, v));
    Vec3_Normalize(p);
    f32 f = *(f32*)(func_002EF2E0() + 0xC);
    *(f32*)(b + 0xCD0) = p->x * f;
    *(f32*)(b + 0xCD8) = p->z * f;
}
