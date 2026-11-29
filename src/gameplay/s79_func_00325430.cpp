#include "common.h"
extern "C" void func_001FA0A0(void*);
extern "C" void func_00325430(char* s) {
    for (int i = 0; i < 2; i++) {
        char* a = s + (i << 16);
        int j = 0;
        char* b = s + (i << 11);
        char* c = s + (i << 15);
        for (; j < 0x200; j++) {
            *(char**)(b + (j << 2) + 0xBC) = a + (j << 7) + 0x10C0;
            func_001FA0A0(c + (j << 6) + 0x210C0);
        }
        *(u16*)(s + (i << 1) + 0x310C0) = 0;
    }
}
