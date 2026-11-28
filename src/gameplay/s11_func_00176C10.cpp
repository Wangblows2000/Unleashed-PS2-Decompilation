#include "common.h"
struct G { char pad[0xC]; s32 c; };
extern G* D_0077F760[];
extern char D_007AEA20[];
extern "C" void func_0067D008(s32 a, const char* s);
extern "C" void func_0067B560();
extern "C" s32 func_00176C10(char* self, u32 i) {
    if (i >= 0xB) {
        func_0067D008(D_0077F760[0]->c, D_007AEA20);
        func_0067B560();
    }
    return (*(long*)(self + 0x60) & (1L << i)) != 0;
}
