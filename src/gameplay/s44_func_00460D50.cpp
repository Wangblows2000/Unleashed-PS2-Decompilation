#include "common.h"
struct S44AE { char pad[0x1A8]; s32 v1A8; void* v1AC; char pad1[0x255 - 0x1B0]; u8 v255; };
extern "C" s32 func_001F8160(void*);
extern "C" void func_0045EDB0(void*, s32);
extern "C" void func_00460D50(S44AE* self) {
    s32 r = func_001F8160(self->v1AC);
    s32 c;
    if (self->v1A8 == 0) c = r; else c = (u8)((r != 0) ^ 1);
    if (c == 0) {
        func_0045EDB0(self, 1);
        self->v255 = self->v255 + 1;
    }
}
