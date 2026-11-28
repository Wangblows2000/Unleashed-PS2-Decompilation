#include "common.h"
extern "C" void func_002FB290(char* self, s32 a1, s32 a2) {
    s32 p;
    *(s32*)(self + 0x1394) += a1;
    p = a2 * a1;
    *(s32*)(self + 0x1390) += p;
}
