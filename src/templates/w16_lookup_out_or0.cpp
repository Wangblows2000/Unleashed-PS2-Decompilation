// Family template: wrapper calling func_@A0@(this->unk4, a, &out, b); a negative result returns 0, otherwise
// the out word. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16LkObj {
    u32 unk0;
    void* unk4;
};
extern "C" s32 func_@A0@(void* h, u32 a, u32* out, u32 b);
extern "C" u32 func_@SELF@(W16LkObj* self, u32 a, u32 b) {
    u32 out;
    if (func_@A0@(self->unk4, a, &out, b) < 0) return 0;
    return out;
}
