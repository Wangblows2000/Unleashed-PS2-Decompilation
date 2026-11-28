#include "common.h"
extern "C" int func_001858A0(void*, void*);
extern "C" int func_00186DB0(void*, int);
extern "C" int func_00185840(void*, void*);
extern "C" int func_001857D0(void* a, void* b) {
    if (func_001858A0(a, b)) return 1;
    if (!func_00186DB0(a, 9)) {
        if (func_00185840(a, b)) return 1;
    }
    return 0;
}
