#include "common.h"
struct E { int f0; int f4; int f8; char pad[0x78]; };
extern E D_0089C190[];
extern "C" void func_0051F4C0(int idx, int mask) {
    if (idx < 8) {
        E* e = &D_0089C190[idx];
        e->f4 = mask;
        switch (mask & 0x13F) {
        case 1:
            e->f8 = 0;
            break;
        case 2:
            e->f8 = 1;
            break;
        case 4:
        case 8:
            e->f8 = 2;
            break;
        case 0x100:
            e->f8 = 3;
            break;
        case 0x10:
        case 0x20:
            e->f8 = 0;
            break;
        }
        if (e->f0) {
            if (idx < 8) e->f0 = 1;
        }
    }
}
