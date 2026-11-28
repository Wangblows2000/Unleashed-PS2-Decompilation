#include "common.h"
struct H11V298C30 { f32 f; s32 i; };
extern "C" void func_00298C30(u8* self, H11V298C30 v) {
    *(f32*)(self + 0x220) = v.f;
    *(s32*)(self + 0x224) = v.i;
}
