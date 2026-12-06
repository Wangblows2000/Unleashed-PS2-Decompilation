#include "common.h"
struct Prm { u8 pad[0x64]; f32 c; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" f32 func_008D4C70(void*);
extern "C" void func_008D0BB0(void*);
extern "C" void func_008D22E0(void*, s32);
extern "C" f32 func_008D4C60(void*);
extern "C" s32 func_008D2A10(void*);
extern "C" void func_008D4910(void*, s32);
extern "C" s32 func_008D4AA0(void*, f32);
extern "C" void func_008D4330(void*, s32, s32, f32);
extern "C" void CStateCreepOut_vfunc01_ENM_NIGH(u8* st, u8* self) {
    if (*(s32*)(st + 8) == 0) {
        if (func_008D4C70(self) > 0.3f) {
            *(s32*)(st + 8) = 1;
            func_008D0BB0(self);
            func_008D22E0(self, 0);
            *(u8*)(self + 0xA0C) = 1;
        }
    }
    s32 ok = 0;
    switch (*(s32*)(self + 0x9E0)) {
    case 0xA:
    case 3:
        ok = func_008D2A10(self);
        break;
    default:
        if (!(func_008D4C60(self) < 75.0f)) ok = 1;
        break;
    }
    if (!ok) return;
    if (func_008D4AA0(self, 0.0f)) {
        func_008D4330(self, 0xE, 6, D_008732BC->prm->c);
    } else {
        func_008D4910(self, 1);
    }
    *(u8*)(self + 0xA1F) = 1;
    *(s32*)(self + 0xA88) = 1;
}
