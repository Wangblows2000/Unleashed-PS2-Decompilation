#include "common.h"
extern "C" void func_001F94C0(void* v);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_008DCCD0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
extern "C" void* D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(void* h, void* p);
extern "C" s32 func_00201E90(void* h, CVector_ENM_NIGH& c, CVector_ENM_NIGH& a, CVector_ENM_NIGH& b, CVector_ENM_NIGH& d, s32 k);
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9C80(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9C90(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 s);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* a, const CVector_ENM_NIGH& b);
extern "C" s32 func_008DCCD0(void* self, UnkVirt_008DCCD0* obj, s32 mode, f32 s) {
    CVector_ENM_NIGH a;
    CVector_ENM_NIGH c;
    Mtx m(obj->v24());
    CVector_ENM_NIGH b = func_001F9D00(m);
    CVector_ENM_NIGH d;
    if (mode == 0) {
        func_008D0250(&d, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9C80(m), -s)));
    } else if (mode == 1) {
        func_008D0250(&d, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9C90(m), s)));
    } else if (mode == 2) {
        func_008D0250(&d, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CA0(m), s)));
    }
    d.y = (b.y += 1.0f);
    u32 h;
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    if (func_00201E90(&h, c, a, b, d, D_00872FAC)) return 1;
    return 0;
}
