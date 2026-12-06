#include "common.h"
struct S36Obj { char pad[0x34]; s32 n; };
extern "C" s32* func_00157790(S36Obj*, s32);
extern "C" s32* func_00157770(S36Obj*, s32);
extern "C" s32 func_00155790(S36Obj*, s32*, s32*, s32*, s32, s32);
extern "C" void func_001575E0(S36Obj*, s32);
extern "C" s32 sq_throwerror(S36Obj*, const char*);
extern "C" char D_007AACD0[];
extern "C" s32 sq_get(S36Obj* self, s32 idx) {
    s32* a;
    if (idx >= 0) a = func_00157790(self, idx + self->n - 1);
    else a = func_00157770(self, idx);
    if (func_00155790(self, a, func_00157770(self, -1), func_00157770(self, -1), 0, 0) != 0) return 0;
    func_001575E0(self, 1);
    return sq_throwerror(self, D_007AACD0);
}
/* sq_get was func_0011A500 (address 0x0011A500); evidence: analysis/naming/names.csv */
