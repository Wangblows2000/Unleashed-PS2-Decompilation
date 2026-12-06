#include "common.h"
struct S { char pad[0x20]; s32 m20; char pad2[0x16]; u8 m3A; u8 m3B; };
struct G { char pad[0xC]; void* m0C; };
extern "C" {
extern G* D_0077F760[];
extern char D_007CF0A0[];
void func_0067D008(void* a, const char* b);
void func_0067B560(void);
}
extern "C" void func_002D46E0(S* p, s32 f) {
    p->m3A = p->m3A | (u8)f;
    if (p->m20 == 0) p->m3A |= 1;
    u8 t = p->m3B;
    t = p->m3A & t;
    if (t) {
        func_0067D008(D_0077F760[0]->m0C, D_007CF0A0);
        func_0067B560();
    }
}
