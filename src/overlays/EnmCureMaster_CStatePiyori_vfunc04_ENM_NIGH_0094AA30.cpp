#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* m, void* p);
struct MD { char b[0x40]; MD(void* p) { func_001FA490(this, p); } };
class UnkVirt_0094AA30 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void* v24();
};
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_00983290[];
extern "C" u8 D_00983980[];
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" UnkVirt_0094AA30* func_00164070(void* a);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" CVector_ENM_NIGH func_001F9D00(MD* m);
extern "C" CVector_ENM_NIGH func_001F9CF0(MD* m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 k);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_001F9D70(MD* m, const CVector_ENM_NIGH& v);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" s32 func_002AF780(void* m, s32 a, MD* b, s32 c, s32 d);
extern "C" s32 func_00922D30(void* s, s32 a, s32 b, s32 c);
extern "C" void func_0091D790(void* s, s32 a, s32 b, s32 c, s32 d, f32 e);
inline void* GetMgr() {
    if (D_00873234 == 0) {
        if (D_00874144 == 0) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983980);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmCureMaster_CStatePiyori_vfunc04_ENM_NIGH(char* self) {
    UnkVirt_0094AA30* s = func_00164070(self);
    char* b = (char*)s;
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    func_008D0250(b + 0xCD0, D_007C2DD0);
    MD m(s->v24());
    func_001F9D70(&m, func_008D1D10(func_001F9D00(&m), func_008D29B0(func_001F9CF0(&m), 2.0f)));
    *(s32*)(self + 0x64) = func_002AF780(GetMgr(), 0x28, &m, 0, 1);
    *(s32*)(self + 0x68) = -1;
    *(s32*)(self + 0x68) = func_00922D30(s, 0xC1CAE, 0, -1);
    func_0091D790(s, 0x21, 1, 0, 0, 0.2f);
    *(s32*)(b + 0xD9C) = 0;
}
