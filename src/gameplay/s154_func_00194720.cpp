#include "common.h"
extern "C" u8 D_0084A2C0[];
static inline void st(char* p) { if (p) *(void**)(p + 0xC) = D_0084A2C0; }
extern "C" void func_00194720(void* a0, char* p) {
    if (p) {
        st(p + 0x10);
        st(p);
    }
}
