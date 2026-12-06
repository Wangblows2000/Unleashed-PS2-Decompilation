#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M902EE0 {
    f32 m[16];
    M902EE0(const M902EE0& o) { func_001FA490(this, &o); }
};
struct Q902EE0 { u32 w[4]; Q902EE0(const Q902EE0& o); };
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct CC_001FE730 { u8 b[0x10]; CC_001FE730(s32 a); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32 a); };
extern "C" s32 func_001FEE70(const CC_001FE730& a, const CC_001FE960& b);
extern "C" Q902EE0 func_00516E40(void* p);
extern "C" M902EE0 D_007C2DE0;
extern "C" void func_001F9F50(M902EE0* m, s32 a);
extern "C" void func_001F9EC0(M902EE0* m, s32 a);
extern "C" CVector_ENM_DAY func_001F9C80(const M902EE0& m);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
extern "C" s32 D_00941EA0[];
extern "C" void func_008F1850(void* self, s32 f, s32 key, const CVector_ENM_DAY& r, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z);
extern "C" void func_00902EE0(u8* self) {
    s32 f = func_001FEE70(CC_001FE730(0x1A), CC_001FE960(0x10));
    Q902EE0 q = func_00516E40(self + 0x9A8);
    M902EE0 m(D_007C2DE0);
    func_001F9F50(&m, (s32)(182.04445f * *(f32*)(self + 0xA2C)));
    func_001F9EC0(&m, (s32)(182.04445f * *(f32*)(self + 0xA28)));
    CVector_ENM_DAY r = func_001F93C0(func_001F9C80(m));
    func_008F1850(self, f, D_00941EA0[0], r, *(s32*)(self + 0xA30), *(s32*)(self + 0xA34), *(s32*)(self + 0xA38),
                  *(f32*)(self + 0xA1C), *(f32*)(self + 0xA20), *(f32*)(self + 0xA24));
}
