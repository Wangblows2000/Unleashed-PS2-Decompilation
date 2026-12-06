// near miss: 12/62, missing in-place sext of s0 (struct I param copy folded)
#include "common.h"
struct G { char p[0xC]; void* f; };
extern G* D_0077F760[];
extern char D_007B1F90[];
extern "C" void func_00193BA0(void*);
extern "C" void func_00193B70(void*);
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void func_00192810(void*, unsigned, int);
extern "C" void func_001ED750(void*, s32, s32);
extern "C" void func_001F9760(void* s, const void* a);
extern "C" void func_002A61B0(void*, void*);
struct V {
    f32 x, y, z;
    V(const V& o) { func_001F9760(this, &o); }
    virtual ~V() {}
};
struct B {
    u32 w[4];
    B() { func_00193BA0(this); }
} __attribute__((aligned(16)));
struct I { u32 v; };
static inline void SetBit(B* r, I n) {
    if (n.v >= 0x80) {
        func_0067D008(D_0077F760[0]->f, D_007B1F90);
        func_0067B560();
    }
    func_00192810(r, n.v, 1);
}
static inline B MakeBit(I n) {
    B r;
    func_00193B70(&r);
    SetBit(&r, n);
    return r;
}
extern char* D_00872F48;
extern I D_008731DC;
extern void* D_008731BC;
extern "C" u8 D_007C2DD0[];
extern "C" s32 func_004D7D10(void) {
    func_001ED750(D_00872F48, 0, 0);
    V a(*(V*)(D_00872F48 + 0xF0));
    V b(*(V*)D_007C2DD0);
    I n = D_008731DC;
    B bits;
    bits = MakeBit(n);
    func_002A61B0(D_008731BC, &bits);
    return 1;
}
