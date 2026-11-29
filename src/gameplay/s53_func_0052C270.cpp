#include "common.h"
extern "C" int func_00516560(f32);
extern int D_0089C908[3];
extern int D_0089C900[3];
extern "C" int func_0052C270(char* p) {
    switch (func_00516560(*(f32*)(p + 0xC))) {
    case 0x10:
        return -1;
    case 4:
        D_0089C908[0] = 1;
        break;
    case 0x22:
    case 0x20:
        D_0089C900[0] = 1;
        break;
    }
    return 1;
}
