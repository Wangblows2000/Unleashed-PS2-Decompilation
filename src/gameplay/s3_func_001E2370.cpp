#include "common.h"
extern "C" int func_001856C0(void*, int);
extern "C" int func_001E24D0(void*);
extern "C" int func_0016DFC0(void*, int);
extern "C" int func_001E2370(void* s) {
    if (!func_001856C0(s, 0x14) && !func_001E24D0(s) && func_0016DFC0(s, 0x400)) return 1;
    return 0;
}
