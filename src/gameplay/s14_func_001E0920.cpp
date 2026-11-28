#include "common.h"
struct S14Self { char pad[0xEB8]; long fEB8; };
struct S14G { char pad[0xC]; void* f0C; };
extern S14G* D_0077F760[];
extern char D_007BE6A0[];
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" s32 func_001E0920(S14Self* self, s32 n) {
    if (n) {
        func_0067D008(D_0077F760[0]->f0C, D_007BE6A0);
        func_0067B560();
    }
    return (self->fEB8 & (1L << n)) != 0;
}
