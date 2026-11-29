#include "common.h"
extern "C" int func_00681890(void*, void*);
extern "C" char D_007F68A8[];
extern "C" char D_007F68F0[];
extern "C" char D_007F68F8[];
extern "C" char D_007F6900[];
extern "C" char D_007F6908[];
extern "C" int func_004055F0(void* self, void* s) {
    if (!func_00681890(s, D_007F68A8)) return 1;
    if (!func_00681890(s, D_007F68F0)) return 1;
    if (!func_00681890(s, D_007F68F8)) return 0;
    if (!func_00681890(s, D_007F6900)) return 0;
    return func_00681890(s, D_007F6908) ? 1 : 0;
}
