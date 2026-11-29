#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
struct C_00866548 {
    f32 x; f32 y; f32 z;
    C_00866548() { func_001F94C0(this); }
    C_00866548(const C_00866548& o) { func_001F9760(this, &o); }
    virtual ~C_00866548() {}
};
struct CC_00201E80 { u32 v; CC_00201E80(void* x); };
struct S { char pad0[0xA70]; C_00866548 vA70; };
extern "C" {
extern void* D_00872F48;
extern void* D_00872FAC;
void func_001F94D0(C_00866548* v, f32 f);
void* func_001ECFA0(void* p);
s32 func_00201E90(CC_00201E80* w, C_00866548* a, C_00866548* b, C_00866548* c, C_00866548* d, void* e);
}
extern "C" C_00866548 func_001F93C0(const C_00866548& a);
extern "C" C_00866548 func_008D1D10(const C_00866548& a, const C_00866548& b);
extern "C" s32 func_0096A550(S* s, const C_00866548* p) {
    C_00866548 a;
    C_00866548 b;
    C_00866548 c(*p);
    C_00866548 d = func_001F93C0(s->vA70);
    func_001F94D0(&d, 3.0f);
    C_00866548 e = func_008D1D10(c, d);
    CC_00201E80 w(func_001ECFA0(D_00872F48));
    if (func_00201E90(&w, &b, &a, &c, &e, D_00872FAC)) return 1;
    return 0;
}
