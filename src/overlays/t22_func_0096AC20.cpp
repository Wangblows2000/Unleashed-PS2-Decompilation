#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx() {} Mtx(const void* s) { func_001FA490(this, s); } Mtx& operator=(const Mtx& o) { func_001FA490(this, &o); return *this; } };
struct Q4 { f32 a, b, c, d; };
struct S {
    char pad0[0xA1C]; s32 fA1C;
    char pad1[0xA28 - 0xA20]; s32 fA28;
    char pad2[0xA70 - 0xA2C]; CVector_ENM_NIGH vA70;
    char pad3[0xAEC - 0xA80]; s32 fAEC;
    char pad4[0xB70 - 0xAF0]; char mB70[0x40];
};
struct P { char pad[0x10]; const CVector_ENM_NIGH* p10; s32 f14; u8 b18; };
extern "C" {
extern u8 D_00981CB0[];
void func_00278B40(S* s, const CVector_ENM_NIGH& v);
void func_00278BB0(S* s, const Q4& q);
void func_00968ED0(S* s, void* p);
}
extern "C" CVector_ENM_NIGH func_008D0250(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx& m);
extern "C" Q4 func_001F8B90(const Mtx& m);
extern "C" s32 func_0096AC20(S* s, P* p) {
    {
        CVector_ENM_NIGH t = func_008D0250(s->vA70, *p->p10);
    }
    s->fAEC = p->f14;
    s->fA28 = p->b18;
    s->fA1C = 0;
    Mtx m2;
    Mtx m(s->mB70);
    func_00278B40(s, func_001F9D00(m));
    func_00278BB0(s, func_001F8B90(m));
    m2 = m;
    func_00968ED0(s, D_00981CB0);
    return 1;
}
