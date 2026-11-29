#include "common.h"
extern "C" u8 D_007F5878[];
extern "C" u8 D_007F5880[];
extern "C" u8 D_007F5888[];
extern f32 D_008735A0;
extern f32 D_00871F94;
extern f32 D_00871F98;
extern "C" s32 func_00682150(void*, void*);
struct E { char pad[0x80]; char pad2[0x100]; };
extern "C" f32 func_003F4DA0(u8* self) {
    if (func_00682150(*(u8**)(self + 0xAC) + *(s32*)(self + 0xB0) * 0xC0 + 0x80, D_007F5878)) return D_008735A0;
    if (func_00682150(*(u8**)(self + 0xAC) + *(s32*)(self + 0xB0) * 0xC0 + 0x80, D_007F5880)) return D_00871F94;
    if (func_00682150(*(u8**)(self + 0xAC) + *(s32*)(self + 0xB0) * 0xC0 + 0x80, D_007F5888)) return D_00871F98;
    return -1.0f;
}
