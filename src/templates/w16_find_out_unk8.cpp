// Family template: f(self, k): func_@A0@(self, &out, 0, k) false -> 0, otherwise out->unk8. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16FoEnt {
    u32 unk0;
    u32 unk4;
    u32 unk8;
};
extern "C" s32 func_@A0@(void* self, W16FoEnt** out, u32 z, u32 k);
extern "C" u32 func_@SELF@(void* self, u32 k) {
    W16FoEnt* out;
    if (!func_@A0@(self, &out, 0, k)) return 0;
    return out->unk8;
}
