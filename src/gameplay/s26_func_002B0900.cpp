#include "common.h"
struct T { char pad[0xEC]; u32 f; };
extern "C" void func_002B0900(char* a0, int a1, int a2) {
    T* t = *(T**)(a0 + 4);
    if (t) {
        if ((char*)t + 0xD0) {
            t->f |= 1;
            if ((u8)a1) t->f |= 2; else t->f &= ~2;
            if ((u8)a2) t->f |= 4; else t->f &= ~4;
        }
    }
}
