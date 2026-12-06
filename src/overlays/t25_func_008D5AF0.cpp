#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY();
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* v);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
struct Q { f32 x, y, z, w; Q() {} Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct M { f32 m[16]; };
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948410[];
extern u8 D_007C2DE0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFA30(void* m, s32 id, M* mat);
void func_008D5D00(void* s, CVector_ENM_DAY* v);
CVector_ENM_DAY func_001F9C80(void* m);
Q func_001F8E60(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
void func_001F8830(Q* d, const Q* s);
void func_001FA490(M* d, const void* s);
void func_001F9D70(M* d, const CVector_ENM_DAY* v);
void func_001F9E80(M* d, const Q* q);
void func_001FA090(M* d, f32 x, f32 y, f32 z);
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948410);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void func_008D5AF0(u8* self) {
    if (*(s32*)(self + 0xAE4) >= 0) {
        if (func_002AF860(GetMgr2(), *(s32*)(self + 0xAE4))) {
            Q q = *(Q*)(self + 0x530);
            CVector_ENM_DAY v;
            func_008D5D00(self, &v);
            Q r = func_001F8E60(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), func_001F9C80(self + 0x4D0), CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
            func_001F8830(&q, &r);
            M m;
            func_001FA490(&m, D_007C2DE0);
            func_001F9D70(&m, &v);
            func_001F9E80(&m, &r);
            func_001FA090(&m, 2.0f, 2.0f, 2.0f);
            func_002AFA30(GetMgr2(), *(s32*)(self + 0xAE4), &m);
        } else {
            *(s32*)(self + 0xAE4) = -1;
        }
    }
}
