// Returns 1 as soon as func_003E1D20 accepts one of the indices 0 to 7, otherwise 0.
// Names unknown.
#include "common.h"
extern "C" int func_003E1D20(void* o, int i);
extern "C" int func_003E1CC0(void* o) {
    for (u32 i = 0; i < 8; i++) {
        if (func_003E1D20(o, i)) return 1;
    }
    return 0;
}
