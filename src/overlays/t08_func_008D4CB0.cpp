#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_008D4CB0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983280[];
extern u8 D_00972C58[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
s32 func_0039CCF0(void*, void*, M40*, M40*);
CVector_ENM_NIGH func_001F9D00(const M40&);
void func_0034EF60(void*, const CVector_ENM_NIGH&, void*, s32, s32, f32);
M40 func_001FA0A0();
void func_001F9D70(M40*, const CVector_ENM_NIGH&);
void func_008D2480(void*, s32);
}
extern "C" void func_008D4CB0(UnkVirt_008D4CB0* self) {
    u8* s = (u8*)self;
    M40 c0;
    M40 m = self->v24();
    if (func_0039CCF0(*(void**)(s + 0x594), D_00972C58, &c0, &m)) {
        CVector_ENM_NIGH w = func_001F9D00(c0);
        func_0034EF60(self, w, s + 0xCC0, -1, -1, 0.9f);
    }
    if (s[0xA10] != 0) {
        s[0xA1D] = 0;
        {
            CVector_ENM_NIGH v = func_001F9D00(c0);
            M40 t = func_001FA0A0();
            func_001F9D70(&t, v);
            if (!D_00873234) {
                if (!D_00874144) {
                    func_002AF3C0(D_00983290);
                    func_00539F80(D_00983290, (void*)func_002AF400, D_00983280);
                    D_00874144 = 1;
                }
                D_00873234 = D_00983290;
            }
            func_002AF780(D_00873234, 0x16, &t, 0, 1);
        }
        func_008D2480(self, 0);
    }
}
