#include "common.h"
extern "C" void __destroy_arr(char* block, void (*d)(void*, int), u32 sz, u32 n) {
    char* p = block + sz * n;
    if (n) {
        do {
            p -= sz;
            d(p, -1);
        } while (--n);
    }
}
/* __destroy_arr was func_005396D0 (address 0x005396D0); name from config/symbols.txt (MW runtime). */
