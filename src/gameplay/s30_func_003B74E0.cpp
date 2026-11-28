#include "common.h"
extern "C" char D_007F17B0[];
struct G { char pad[0xC]; void* h; };
extern "C" G* D_0077F760[];
extern "C" void func_0067D008(void* h, void* s);
extern "C" void func_0067B560();
struct E { char b[0x2C]; };
struct S { char pad[4]; u32 n; E* e; };
extern "C" E* func_003B74E0(S* s, u32 i) {
    if (!(i < s->n)) {
        func_0067D008(D_0077F760[0]->h, D_007F17B0);
        func_0067B560();
    }
    return &s->e[i];
}
