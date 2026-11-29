#include "common.h"
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void func_00420790(char* t) {
    func_0067ECC8(t, 0, 0x5D0);
    *(int*)t = 1;
    *(int*)(t + 4) = 0;
    *(int*)(t + 8) = 1;
    *(int*)(t + 0xC) = 0x19;
    *(int*)(t + 0x4DC) = 2;
    for (int i = 0; i < 0x6D; i++) *(int*)(t + i * 4 + 0x10) = 0;
    for (int i = 0; i < 8; i++) {
        char* r = t + i * 6;
        for (int j = 0; j < 3; j++) *(s16*)(r + j * 2 + 0x1C8) = 1;
    }
    t[0x500] = 0;
}
