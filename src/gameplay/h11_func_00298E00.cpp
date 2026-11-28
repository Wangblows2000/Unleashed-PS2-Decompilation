#include "common.h"
struct H11V298E00 { f32 f; s32 i; };
extern "C" void func_00298E00(u8* self, s32 k, H11V298E00 v) {
    s32 eq = (*(s32*)(self + 0x1BC) == k);
    if (eq) {
        *(f32*)(self + 0x220) = v.f;
        *(s32*)(self + 0x224) = v.i;
    }
}
