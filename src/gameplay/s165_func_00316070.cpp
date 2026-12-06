#include "common.h"
struct P00316070 { s32 a, b; };
extern "C" void sq_pushobject(void*, P00316070);
extern "C" s32 func_00316070(char* s, char* o) {
    sq_pushobject(*(void**)(s + 4), *(P00316070*)(o + 4));
    return 1;
}
