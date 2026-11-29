#include "common.h"
extern "C" int func_000FD610(char*);
extern "C" int func_004BD210(char*);
extern "C" int func_004B81D0(char* self) {
    if (func_000FD610(self + 0x1A0) && func_000FD610(self + 0x2B8) && func_004BD210(self + 0x2FC) && (u8)func_000FD610(self + 0x288)) return 1;
    return 0;
}
