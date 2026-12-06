#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct M_004D8150 { char b[0x40]; M_004D8150(const M_004D8150& o); M_004D8150& operator=(const M_004D8150& o); };
extern "C" void func_001FA490(void*, const void*);
inline M_004D8150& M_004D8150::operator=(const M_004D8150& o) { func_001FA490(this, &o); return *this; }
class UnkVirt_004D8150 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(int a, int b, int c, f32 f);
};
class S_004D8150 : public UnkVirt_004D8150 {
public:
    char pad2[0xE8 - 0x20]; void* pE8; char pad3[0x370 - 0xEC]; char m370[0x160]; char m4D0[0x1C0]; M_004D8150 m690;
};
struct R_004D8150 { char pad[0x50]; int p50; };
extern "C" void* func_001F7C90(int a, int b);
extern "C" void func_004D84C0(S_004D8150* s, void* q);
extern "C" void func_004D85E0(S_004D8150* s, void* q);
extern "C" void EnmDarkGaiaEye_StartStandbyState(S_004D8150* s);
extern "C" void func_001F7BD0(S_004D8150* s, int a, int b);
extern "C" CVector func_001F9D00(void* m);
extern "C" void func_001F80F0(S_004D8150* s, const CVector& v);
extern "C" R_004D8150* func_001F8060(S_004D8150* s);
extern "C" void* func_000F01E0(void* p, int a);
extern "C" M_004D8150 func_005182E0(void* p);
extern "C" M_004D8150 func_001FA500(const M_004D8150& a, const M_004D8150& b);
extern void* D_00872CE8;
extern "C" void EnmDarkGaiaEye_vfunc02(S_004D8150* self) {
    void* q = func_001F7C90(1, 0x34);
    func_004D84C0(self, q);
    func_004D85E0(self, q);
    EnmDarkGaiaEye_StartStandbyState(self);
    func_001F7BD0(self, 4, 0x010003E8);
    func_001F80F0(self, func_001F9D00(self->m4D0));
    self->pE8 = self->m370;
    self->v26(0, 1, 0, 0.2f);
    int k = func_001F8060(self)->p50;
    M_004D8150 m = func_005182E0(func_000F01E0(D_00872CE8, k));
    self->m690 = func_001FA500(m, self->m690);
}
/* EnmDarkGaiaEye_vfunc02 was func_004D8150 (address 0x004D8150); evidence: analysis/naming/names.csv */
