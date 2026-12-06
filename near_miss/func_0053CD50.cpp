// near miss: 13/19, global load lui at (non-MW); ctor arg v0 vs s0
#include "common.h"
extern "C" char D_00872F58[];
extern "C" void* func_00552A30(void* m, s32 n, s32 tag);
extern "C" void hkProcessFactory_Construct(void* p);
struct H { char pad[4]; s16 size; };
extern "C" void* func_0053CD50(void) {
    H* p = (H*)func_00552A30(*(void**)D_00872F58, 0x1C, 0x34);
    p->size = 0x1C;
    if (p) hkProcessFactory_Construct(p);
    return p;
}
