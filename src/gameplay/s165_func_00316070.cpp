#include "common.h"
struct P00316070 { s32 a, b; };
extern "C" void func_0011AAD0(void*, P00316070);
extern "C" s32 func_00316070(char* s, char* o) {
    func_0011AAD0(*(void**)(s + 4), *(P00316070*)(o + 4));
    return 1;
}
