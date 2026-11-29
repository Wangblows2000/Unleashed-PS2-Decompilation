#include "common.h"
struct Big { int b[0x5A0/4]; };
struct Small { int b[0x30/4]; };
extern "C" void func_00420460(Small* out, char* base, unsigned char i, unsigned char j) {
    int k = i * 0x5A0;
    Big tmp = *(Big*)(k + (int)base + 4);
    *out = ((Small*)&tmp)[j];
}
