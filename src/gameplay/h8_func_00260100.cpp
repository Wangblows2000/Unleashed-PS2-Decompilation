#include "common.h"
extern "C" f32 func_00260100(char* self) {
    s32 i = *(s32*)(self + 0x48);
    char* e = *(char**)(*(char**)(self + 0x40) + (i << 2));
    char* p1 = *(char**)(e + 0x1C);
    char* p2 = *(char**)p1;
    return *(f32*)(p2 + 0xC);
}
