#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_0085A770[];
extern "C" void func_000D6BF0(void*);
static inline void st(char* p, int o) { if (p) *(void**)(p + o) = D_0084A2C0; }
extern "C" void func_00197780(char* a0) {
    char* p = *(char**)(a0 + 0x18);
    if (p) {
        *(void**)p = D_0085A770;
        st(p + 0x40, 0xC);
        st(p + 0x20, 0xC);
        func_000D6BF0(p);
    }
}
