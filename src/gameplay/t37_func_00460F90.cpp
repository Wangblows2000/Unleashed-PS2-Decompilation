#include "common.h"
struct Obj { char pad0[0x1A8]; s32 inv; void* h; char pad1[0x254 - 0x1B0]; u8 a; u8 b; };
extern "C" s32 func_001F8160(void* h);
extern "C" void func_00460F90(Obj* self) {
    s32 r = func_001F8160(self->h);
    r = (self->inv == 0) ? r : (u8)((r != 0) ^ 1);
    if (r) {
        self->a = 1;
        self->b = 0;
    }
}
