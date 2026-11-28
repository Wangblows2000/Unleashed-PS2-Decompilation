#include "common.h"
extern "C" void* func_00213800(u8* a) {
    u8* p = a;
    while (*(u8**)(p + 0xC) != 0) {
        p = *(u8**)(p + 0xC);
    }
    return p;
}
