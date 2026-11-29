#include "common.h"
extern int D_0087289C;
extern int D_008728A0;
extern long D_008728A8;
extern int D_008728B0;
extern "C" void func_00525660(int a) {
    D_0087289C = a;
    switch (a) {
    case 0:
        D_008728A0 = 0x48;
        D_008728A8 = 0x48;
        break;
    case 1:
        D_008728A0 = 0x44;
        D_008728A8 = 0x44;
        break;
    case 2: {
        int x = D_008728B0;
        D_008728A0 = x;
        unsigned long u = (unsigned int)x;
        D_008728A8 = (long)((u | (u << 16)) & 0x000000FF000000FFUL);
        break;
    }
    }
}
