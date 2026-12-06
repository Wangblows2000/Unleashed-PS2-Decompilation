/* t12: ENM_NIGH 0x008F8890, 380 bytes. State enter: reset counters, refresh the owner's vector at +0xA90, spawn effect 0x28 at a point offset along the owner's facing, play cue 0xC1CAE and request mode 0x11; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40(const M40& o) { func_001FA490(this, &o); }
};
class CVector_ENM_NIGH { public: f32 x, y, z; virtual ~CVector_ENM_NIGH() {} };
class UnkVirt_008F8890 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {

extern f32 D_008702E8;
extern u8 D_007C2DD0[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009835D0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
UnkVirt_008F8890* func_00164070(void* s);
CVector_ENM_NIGH func_008D0250(void* v, void* t);
CVector_ENM_NIGH func_001F9D00(const M40& m);
CVector_ENM_NIGH func_001F9CF0(const M40& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(M40* m, const CVector_ENM_NIGH& v);
s32 func_008F1B80(UnkVirt_008F8890* o, s32 id);
void func_008F1960(UnkVirt_008F8890* o, s32 mode, s32 b, s32 c, f32 f);
}
inline void Offset(M40& m) {
    CVector_ENM_NIGH pos = func_001F9D00(m);
    CVector_ENM_NIGH dir = func_001F9CF0(m);
    CVector_ENM_NIGH off = func_008D29B0(dir, D_008702E8);
    CVector_ENM_NIGH at = func_008D1D10(pos, off);
    func_001F9D70(&m, at);
}
extern "C" void EnmKillerBee_CStatePiyori_vfunc04_ENM_NIGH(u8* self) {
    UnkVirt_008F8890* o = func_00164070(self);
    u8* p = (u8*)o;
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    func_008D0250(p + 0xA90, D_007C2DD0);
    M40 m = o->v24();
    Offset(m);
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009835D0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    *(s32*)(self + 0x64) = func_002AF780(D_00873234, 0x28, &m, 0, 1);
    *(s32*)(self + 0x68) = -1;
    *(s32*)(self + 0x68) = func_008F1B80(o, 0xC1CAE);
    func_008F1960(o, 0x11, 1, 0, 0.2f);
    *(s32*)(p + 0xA54) = 1;
    *(s32*)(p + 0xA58) = 1;
}
