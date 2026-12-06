#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M9327E0 { f32 m[16]; };
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_00938720 {
    u8 pad[0xA30];
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
    CC_00938720(const M9327E0& m, void* p, s32 b);
};
struct O9327E0 {
    u8 pad0[0x4D0];
    u8 v4D0[0x594 - 0x4D0];
    void* p594;
    u8 pad598[0xA98 - 0x598];
    s32 iA98;
    u8 padA9C[0xAD8 - 0xA9C];
    CC_00938720* pAD8[2];
};
extern "C" {
extern u32 D_00946138[];
extern u32 D_00946158[];
extern u8 D_007C2DE0[];
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948C20[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* m, s32 a, M9327E0* b, s32 c, s32 d);
void func_001FA490(M9327E0* d, const void* s);
s32 func_0039CCA0(void* p, u32 id);
void func_0039CCB0(void* p, s32 k, M9327E0* m, s32 a);
CVector_ENM_DAY func_008CF2B0(const CVector_ENM_DAY& v);
void func_009397D0(CC_00938720* o, const CVector_ENM_DAY& v);
void func_001FA500(M9327E0* d, const void* a, const M9327E0* b);
void func_001FA090(M9327E0* m, f32 x, f32 y, f32 z);
}
inline void* GetMgr9327E0() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948C20);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void func_009327E0(O9327E0* self, s32 a, const CVector_ENM_DAY& v, s32 c) {
    u32 ids[2] = { D_00946138[0], D_00946158[0] };
    for (u32 i = 0; i < 2; i++) {
        CC_00938720** slot = &self->pAD8[i];
        if (self->pAD8[i] == 0) {
            M9327E0 m;
            func_001FA490(&m, D_007C2DE0);
            s32 k = func_0039CCA0(self->p594, ids[i]);
            func_0039CCB0(self->p594, k, &m, 0);
            s32 b = ((i + 1) & 1) != 0;
            CC_00938720* p = new CC_00938720(m, self->v4D0, b);
            self->pAD8[i] = p;
            CC_00938720** s = &self->pAD8[i];
            *(s32*)((u8*)p + 0x5E0) = k;
            func_009397D0(*slot, b ? v : func_008CF2B0(v));
            *(s32*)((u8*)*s + 0x624) = a;
            *(s32*)((u8*)*s + 0xA20) = c;
            if (a == 0) {
                M9327E0 m2;
                func_001FA500(&m2, self->v4D0, &m);
                func_001FA090(&m2, 2.0f, 2.0f, 2.0f);
                func_002AF780(GetMgr9327E0(), 0x61, &m2, 0, 1);
            }
        }
    }
    self->iA98 = 1;
}
