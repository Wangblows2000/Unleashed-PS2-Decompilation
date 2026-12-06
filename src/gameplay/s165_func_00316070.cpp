#include "common.h"
struct P00316070 { s32 a, b; };
extern "C" void sq_pushobject(void*, P00316070);
extern "C" s32 sq_pushobject_Wrapper(char* s, char* o) {
    sq_pushobject(*(void**)(s + 4), *(P00316070*)(o + 4));
    return 1;
}
/* sq_pushobject_Wrapper was func_00316070 (address 0x00316070); evidence: analysis/naming/names.csv */
