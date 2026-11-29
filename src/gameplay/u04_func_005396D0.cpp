/* ASM FALLBACK: trailing nop after the loop (likely a hand-padded runtime routine) not produced from C */
#include "common.h"
extern "C" void func_005396D0(char* block, void (*d)(void*, int), u32 sz, u32 n) {
    char* p = block + sz * n;
    if (n) {
        do {
            p -= sz;
            d(p, -1);
        } while (--n);
        asm { nop }
    }
}
