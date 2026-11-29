#include "common.h"
struct S44S { char pad[0x124]; char sub[0x10]; };
extern "C" u8 D_007FB8B8[];
extern "C" void func_00451F60(void*, void*, s32);
extern "C" s32 func_002173B0(void*, void*);
extern "C" s32 func_00217440(void*, void*, void*);
extern "C" s32 func_00451E60(S44S* self) {
    char tmp[0x20];
    func_00451F60(self, tmp, 0);
    if (func_002173B0(self->sub, tmp) != 0) {
        if (func_00217440(self->sub, tmp, D_007FB8B8) != 0) return 1;
    }
    return 0;
}
