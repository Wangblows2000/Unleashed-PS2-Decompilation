// near miss: 11/54, by-value Idx param copied to s2; orig sign-extends in place
#include "common.h"
struct G { char p[0xC]; void* f; };
extern G* D_0077F760[];
extern char D_007B1F90[];
struct Idx { s32 v; Idx(s32 x) : v(x) {} };
extern "C" s32 D_008731EC;
extern "C" void func_00193BA0(void*);
extern "C" void func_00193B70(void*);
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void func_00192810(void*, unsigned, int);
struct BS {
    __int128 w;
    BS() { func_00193BA0(this); }
    BS(Idx i) {
        func_00193BA0(this);
        func_00193B70(this);
        if (!((u32)i.v < 0x80)) {
            func_0067D008(D_0077F760[0]->f, D_007B1F90);
            func_0067B560();
        }
        func_00192810(this, i.v, 1);
    }
};
struct Q { u32 w[4]; } __attribute__((aligned(16)));
extern "C" Q* func_001FE730(Q*, s32);
extern "C" Q* func_001FE9D0(Q*, u32, u32);
extern "C" s32 func_001FEE70(Q*, Q*);
extern "C" s32 func_002A5FC0(BS*);
struct O { char p[0x180]; s32 a; s32 b; };
extern "C" void func_003CF250(O* o) {
    Q x;
    Q* p = func_001FE730(&x, 1);
    Q y;
    o->a = func_001FEE70(p, func_001FE9D0(&y, 0, 3));
    Idx i(D_008731EC);
    BS b;
    b = BS(i);
    o->b = func_002A5FC0(&b);
}
