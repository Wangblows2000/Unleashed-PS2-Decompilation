#include "common.h"
extern "C" void func_004889E0(void* p, int a);
extern "C" void func_00488930(u8* t) {
    u8 n = t[0x230];
    u8 o = t[0x231];
    t[0x231] = n;
    if (n != o) {
        if (n == 1) {
            func_004889E0(t, 1);
            func_004889E0(t, 3);
        } else if (n == 2 || n == 3 || n == 5) {
            func_004889E0(t, 0);
            func_004889E0(t, 2);
        }
    }
}
