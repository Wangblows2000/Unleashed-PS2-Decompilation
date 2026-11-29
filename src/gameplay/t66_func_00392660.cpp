#include "common.h"
extern "C" char* func_001F8060();
extern "C" s32 func_00392B20(void* self, void* e);
extern "C" void func_00392910(void* self);
extern "C" void func_003929D0(void* self);
extern "C" u16 D_00890DE0[];
extern "C" s32 D_00890DD0[];
struct O392660 { char pad[0x1BC]; u16 h1BC; u16 h1BE; };
extern "C" void func_00392660(O392660* self) {
    char* v = func_001F8060();
    u16 h = *(s32*)(v + 0x50);
    self->h1BC = h;
    self->h1BE = D_00890DE0[h]++;
    for (u8 i = 0; i < 3; i++) {
        if (func_00392B20(self, D_00890DD0 + i) != 1) continue;
        func_00392910(self);
        if (i == 2) func_003929D0(self);
        break;
    }
}
