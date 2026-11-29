#include "common.h"
extern "C" void* func_002AFD00(void* a, void* b);
extern "C" void func_002B0870(void* p, void* b, s32 c, f32 f);
extern "C" void func_002AFB20(void* a, void* b, void* d, s32 c, f32 f) {
    void* p = func_002AFD00(a, b);
    if (p) func_002B0870(p, d ? d : 0, c, f);
}
