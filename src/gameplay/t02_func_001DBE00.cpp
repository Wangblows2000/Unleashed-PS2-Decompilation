#include "common.h"
extern "C" int func_00182E50(void*);
extern "C" int func_001856C0(void*, int);
extern "C" int func_001DB3D0(void*, void*, int);
extern "C" int func_001DBE00(void* p, void* q) {
    if (func_00182E50(p)) return 0;
    if (!func_001856C0(p, 7)) {
        if (func_001DB3D0(p, q, 0)) return 1;
    }
    return 0;
}
