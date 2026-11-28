#include "common.h"
extern "C" int func_0010D300(void*);
extern char D_0087F7B0[];
extern u8 D_007D13A0[];
extern "C" int func_002F3630(char* p, int b) {
    if (func_0010D300(D_0087F7B0)) {
        if (b == 0x9A) return 0;
    }
    for (int i = 0; i < 0x28; i++) {
        if (b == D_007D13A0[i]) { int j = i << 2; return *(int*)(j + (int)p + 0xC); }
    }
    return 0;
}
