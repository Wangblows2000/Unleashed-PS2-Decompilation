#include "common.h"
struct Obj { char pad0[0x180]; s32 cnt; char pad1[0x18C - 0x184]; u8 mode; };
extern "C" void func_00119AD0(void* L);
extern "C" void func_00116D20(void* L, s32 b);
extern "C" s32 func_0047D520(Obj* self, void* L) {
    func_00119AD0(L);
    func_00116D20(L, (u8)((self->mode == 1) ? 0 : (self->cnt == 0)));
    return 1;
}
