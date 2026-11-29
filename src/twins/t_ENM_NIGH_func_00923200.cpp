#include "common.h"
extern "C" u8 D_00866548[];
static inline void st(char* p) { if (p) *(void**)(p + 0xC) = D_00866548; }
extern "C" void func_00923200(void* a0, char* p) {
    if (p) {
        st(p + 0x10);
        st(p);
    }
}
