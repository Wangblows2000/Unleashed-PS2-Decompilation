#include "common.h"
extern "C" void func_000FD460(void*, int, int, int, int);
extern "C" int func_000FD610(void*);
extern "C" void func_004B9590(void*);
extern "C" void func_004224A0(void*, int);
extern "C" void func_004B9CF0(char* s) {
    int h = *(s16*)(s + 0x680);
    if (h == 0) return;
    if (h == 1) {
        if (*(u8*)(s + 0x618) == 0) {
            func_000FD460(s + 0x2B8, 0x2C, 0xB, 1, 0);
            *(s16*)(s + 0x680) = *(s16*)(s + 0x680) + 1;
        }
    } else if (h == 2) {
        if ((func_000FD610(s + 0x2B8) & 0xFF) != 0) {
            if (*(u8*)(s + 0x618) == 0) {
                func_004B9590(s);
                *(s16*)(s + 0x680) = *(s16*)(s + 0x680) + 1;
            }
        }
    } else if (h == 3) {
        *(s16*)(s + 0x680) = 0;
        if (*(int*)(s + 0x624) == 0) func_004224A0(s + 0x12C, 1);
    }
}
