#include "common.h"
extern "C" void func_000D6700(s32 p);
extern "C" void func_0034E600(char* self) {
    s32 p = *(s32*)(self + 0x1FB70);
    if (p != 0) {
        func_000D6700(p);
        *(s32*)(self + 0x1FB70) = 0;
    }
}
