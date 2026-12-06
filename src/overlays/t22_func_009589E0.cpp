#include "common.h"
extern "C" void func_001F94C0(void* p);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_009589E0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct O : public UnkVirt_009589E0 {
    char pad0[0xCD0 - 0x20];
    f32 fCD0; f32 fCD4; f32 fCD8;
};
struct Self { char pad[0x74]; s32 f74; };
struct G { char pad[0xC]; f32 fC; };
extern "C" {
O* func_00164070();
G* func_002EF490();
void Vec3_Normalize(CVector_ENM_NIGH* v);
void func_001F94D0(CVector_ENM_NIGH* v, f32 f);
}
extern "C" CVector_ENM_NIGH func_008D0250(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F9C90(const void* m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const void* m);
extern "C" void func_009589E0(Self* self, CVector_ENM_NIGH* p) {
    O* o = func_00164070();
    CVector_ENM_NIGH v;
    if (self->f74) {
        func_008D0250(v, func_001F9C90(o->v24()));
    } else {
        func_008D0250(v, func_001F9CA0(o->v24()));
    }
    Vec3_Normalize(&v);
    func_001F94D0(&v, 20.0f);
    func_008D0250(*p, func_008D1D10(*p, v));
    Vec3_Normalize(p);
    f32 k = func_002EF490()->fC;
    o->fCD0 = p->x * k;
    o->fCD8 = p->z * k;
}
