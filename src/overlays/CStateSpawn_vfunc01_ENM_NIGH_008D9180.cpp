#include "common.h"
struct Prm { u8 pad[0x64]; f32 c; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" void func_008D1D70(void*, s32, s32);
extern "C" void func_008D1AD0(void*, s32);
extern "C" f32 func_008D4C60(void*);
extern "C" s32 func_008D2A10(void*);
extern "C" s32 func_008D5A70(void*);
extern "C" void func_008D4910(void*, s32);
extern "C" s32 func_008D4AA0(void*, f32);
extern "C" void func_008D4330(void*, s32, s32, f32);
extern "C" void CStateSpawn_vfunc01_ENM_NIGH(u8* st, u8* self) {
    if (*(u8*)(self + 0xA10) != 0) {
        *(f32*)(self + 0xCC0) = 0.0f;
        *(f32*)(self + 0xCC8) = 0.0f;
    }
    if (*(s32*)(self + 0xA38) == 0) {
        if (*(u8*)(self + 0xA10) == 0) return;
        *(s32*)(self + 0xA88) = 1;
        func_008D1D70(self, 0x26, 0);
        func_008D1AD0(self, 0x41CAE);
        *(s32*)(self + 0xA38) = *(s32*)(self + 0xA38) + 1;
        return;
    }
    s32 ok = 0;
    switch (*(s32*)(self + 0x9E0)) {
    case 1:
        if (!(func_008D4C60(self) < 28.0f)) ok = 1;
        break;
    case 4:
    case 0xB:
        ok = func_008D2A10(self);
        break;
    }
    if (ok) {
        if (*(s32*)(self + 0x9E8) == 0 || *(s32*)(self + 0x9FC) == 0) {
            if (func_008D5A70(self + 0x109C)) {
                func_008D4910(self, 1);
            } else if (func_008D4AA0(self, 0.0f)) {
                func_008D4330(self, 0xE, 6, D_008732BC->prm->c);
            } else {
                func_008D4910(self, 1);
            }
        } else {
            func_008D4910(self, 0x12);
        }
    }
}
