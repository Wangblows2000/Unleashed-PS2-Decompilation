#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct M { char b[0x40]; };
class UnkVirt_00942BE0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(CVector_ENM_NIGH v, f32 k);
};
extern "C" s32 func_00942980(UnkVirt_00942BE0* s, f32 r);
extern "C" s32 func_00278880(UnkVirt_00942BE0* s, f32 r);
extern "C" f32 func_00941B30(UnkVirt_00942BE0* s);
extern "C" M func_001F8A30(void* p);
extern "C" CVector_ENM_NIGH func_001F9C80(const M& m);
inline bool Check(UnkVirt_00942BE0* s) {
    f32 r2;
    f32 range = *(f32*)((char*)s + 0x9E8);
    r2 = *(f32*)((char*)s + 0x9E4);
    if (!func_00942980(s, *(f32*)((char*)s + 0xCA8))) return false;
    if (!(u8)func_00278880(s, r2)) return false;
    f32 a = range / 2.0f + func_00941B30(s);
    while (a > 360.0f) a -= 360.0f;
    while (a < 0.0f) a += 360.0f;
    if (a >= range) return false;
    return true;
}
extern "C" void func_00942BE0(UnkVirt_00942BE0* self, f32 k) {
    if (Check(self)) {
        CVector_ENM_NIGH v = func_001F9C80(func_001F8A30((char*)self + 0x530));
        self->v46(v, k);
    }
}
