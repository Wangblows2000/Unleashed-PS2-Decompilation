/* t26: ENM_NIGH 0x008F1320, 420 bytes. Cast a ray along the object's matrix (from origin + half the side axis to that plus 1.5 times the forward axis); returns 1 on a hit; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40(const M40& o) { func_001FA490(this, &o); }
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" void func_001F94C0(CVector_ENM_NIGH* out);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
class UnkVirt_008F1320 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" void* D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(s32* r, void* p);
extern "C" s32 func_00201E90(s32* r, V* n, V* p, V* s, V* e, s32 m);
extern "C" V func_001F9D00(const M40* m);
extern "C" V func_001F9CF0(const M40* m);
extern "C" V func_001F9C80(const M40* m);
extern "C" V func_008D29B0(const V* a, f32 s);
extern "C" V func_008D1D10(const V& a, const V& b);
extern "C" s32 func_008F1320(UnkVirt_008F1320* self) {
    s32 r;
    M40 m(self->v24());
    V p;
    V n;
    V s = func_008D1D10(func_001F9D00(&m), func_008D29B0(&func_001F9CF0(&m), 0.5f));
    V e = func_008D1D10(func_008D1D10(func_001F9D00(&m), func_008D29B0(&func_001F9CF0(&m), 0.5f)), func_008D29B0(&func_001F9C80(&m), 1.5f));
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    if (func_00201E90(&r, &n, &p, &s, &e, D_00872FAC)) return 1;
    return 0;
}
