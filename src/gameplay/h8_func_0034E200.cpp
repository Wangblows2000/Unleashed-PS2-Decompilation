#include "common.h"
extern "C" s32 func_0047DB90(char* p);
extern "C" char* func_0034E200(char* self) {
    s32 r = (s8)func_0047DB90(self + 0x8);
    return self + r * 0x5490 + 0x18;
}
