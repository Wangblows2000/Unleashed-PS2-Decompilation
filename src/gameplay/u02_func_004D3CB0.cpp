#include "common.h"
extern "C" f32 func_001F7DE0(void*);
struct S_004D3CB0 { char pad[0x1AC]; f32 lim; char pad2[0x204 - 0x1B0]; f32 base; };
extern "C" s32 func_004D3CB0(S_004D3CB0* s) {
    return (u8)!(func_001F7DE0(s) - s->base >= s->lim);
}
