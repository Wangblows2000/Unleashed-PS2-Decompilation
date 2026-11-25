// Family template: delegate invoke: call the stored pointer-to-member (12-byte MW PMF at +4) on the target
// object with one argument; if the flag byte at +0x10 is set the result is forced to 1 (handled).
// Variant of ptmf_invoke_base20 without the base-class adjustment. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_PTMF_INVOKE_FLAG10
#define DEF_W4_PTMF_INVOKE_FLAG10
struct W4PmfTarget { s32 Handle(s32 arg); };
typedef s32 (W4PmfTarget::*W4PmfHandler)(s32);
struct W4PmfDelegate {
    u32 unk0;
    W4PmfHandler unk4;
    u8 unk10;
};
#endif
extern "C" s32 func_@SELF@(W4PmfDelegate* self, W4PmfTarget* obj, s32 arg) {
    if (self->unk10) {
        (obj->*self->unk4)(arg);
        return 1;
    }
    return (obj->*self->unk4)(arg);
}
