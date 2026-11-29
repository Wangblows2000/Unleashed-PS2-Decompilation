#include "common.h"
struct S { char pad0[0xA34]; s32 fA34; char pad1[0xA64 - 0xA38]; s32 fA64; };
extern "C" u8 D_00980C30[];
extern "C" s32 func_00278A50(S* s);
extern "C" void func_0095E930(S* s, void* p);
extern "C" s32 func_00960610(S* s) {
    if (func_00278A50(s) && s->fA34) {
        if (s->fA64) {
            func_0095E930(s, D_00980C30);
            return 1;
        }
        return 1;
    }
    return 0;
}
