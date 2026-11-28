#include "common.h"
extern "C" void func_0028DF20(void* p);
struct S25Z { char pad[0x18]; s32 a, b; char pad2[0x58]; void* p78; char pad3[0x10]; void* p8c; char pad4[0xAC]; s32 f13c; };
extern "C" void func_0028ECD0(S25Z* z) {
    z->b = 0;
    z->a = 0;
    if (z->p78) { func_0028DF20(z->p78); z->p78 = 0; }
    if (z->f13c) {
        if (z->p8c) { func_0028DF20(z->p8c); z->p8c = 0; }
    }
}
