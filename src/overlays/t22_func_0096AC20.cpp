#include "common.h"
struct C_00866548 {
    f32 x; f32 y; f32 z;
    virtual ~C_00866548() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx() {} Mtx(const void* s) { func_001FA490(this, s); } Mtx& operator=(const Mtx& o) { func_001FA490(this, &o); return *this; } };
struct Q4 { f32 a, b, c, d; };
struct S {
    char pad0[0xA1C]; s32 fA1C;
    char pad1[0xA28 - 0xA20]; s32 fA28;
    char pad2[0xA70 - 0xA2C]; C_00866548 vA70;
    char pad3[0xAEC - 0xA80]; s32 fAEC;
    char pad4[0xB70 - 0xAF0]; char mB70[0x40];
};
struct P { char pad[0x10]; const C_00866548* p10; s32 f14; u8 b18; };
extern "C" {
extern u8 D_00981CB0[];
void func_00278B40(S* s, const C_00866548& v);
void func_00278BB0(S* s, const Q4& q);
void func_00968ED0(S* s, void* p);
}
extern "C" C_00866548 func_008D0250(const C_00866548& a, const C_00866548& b);
extern "C" C_00866548 func_001F9D00(const Mtx& m);
extern "C" Q4 func_001F8B90(const Mtx& m);
extern "C" s32 func_0096AC20(S* s, P* p) {
    {
        C_00866548 t = func_008D0250(s->vA70, *p->p10);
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
