#include "common.h"
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void func_0051ED60(int* out, int n, int* buf) {
    *out = (int)buf;
    char* e = (char*)(buf + 2);
    buf[0] = n;
    buf[1] = (int)e;
    func_0067ECC8(e, 0, n * 0x50);
    if (n > 0) {
        *(int*)(e + 0x30) = 0;
        *(int*)(e + 0x34) = 0;
        *(int*)(e + 0x38) = 0;
        *(int*)(e + 0x40) = -1;
        *(int*)(e + 0x44) = 0;
        *(s16*)(e + 0x48) = 0;
        *(s16*)(e + 0x4A) = 0;
        *(int*)(e + 0x4C) = 0;
    }
}
