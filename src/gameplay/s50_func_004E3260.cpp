#include "common.h"
extern "C" s32 func_002F8B20(void);
extern "C" s32 func_004E37D0(void* self, s32 a);
extern "C" void func_004E3A20(void* self, s32 a);
struct G_004E3260 { char pad[0x11A0]; f32 f; char pad2[8]; s32 i; };
extern "C" G_004E3260* D_00872F48;
extern "C" f32 D_0087F844[];
extern "C" void func_004E3260(u8* self) {
    if (*(s32*)(self + 0x14) == 5) {
        D_00872F48->i = func_002F8B20();
        D_00872F48->f = D_0087F844[0];
    }
    if (func_004E37D0(self, *(s32*)(self + 8)) != 0) {
        func_004E3A20(self, 1);
    }
}
