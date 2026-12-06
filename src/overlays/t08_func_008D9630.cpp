#include "common.h"
struct Prm { u8 pad[0x5C]; f32 a; f32 b; f32 c; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" s32 func_008D4C40(void*);
extern "C" s32 func_008D2A10(void*);
extern "C" void func_008D4910(void*, s32);
extern "C" void func_008D4330(void*, s32, s32, f32);
extern "C" void CStateAttack_vfunc01_ENM_NIGH(u8* st, u8* self) {
    if (*(u8*)(self + 0xA14) != 0) {
        *(u8*)(self + 0xA14) = 0;
        Prm* p = D_008732BC->prm;
        *(f32*)(self + 0xCC4) = p->a;
        *(f32*)(self + 0xCC0) = p->b * *(f32*)(self + 0xCE0);
        *(f32*)(self + 0xCC8) = p->b * *(f32*)(self + 0xCE8);
        *(u8*)(self + 0xA10) = 0;
    } else if (func_008D4C40(self) == 1 && *(u8*)(self + 0xA10) == 0) {
        Prm* p = D_008732BC->prm;
        *(f32*)(self + 0xCC0) = p->b * *(f32*)(self + 0xCE0);
        *(f32*)(self + 0xCC8) = p->b * *(f32*)(self + 0xCE8);
    }
    s32 ok = 0;
    if (func_008D2A10(self)) {
        ok = 1;
    } else {
        s32 r = func_008D4C40(self);
        if (r != 2 && r != 1) ok = 1;
    }
    if (ok != 1) return;
    if (*(u8*)(self + 0xA10) != 1) return;
    if (*(u8*)(self + 0xA15) != 0) {
        if (*(s32*)(self + 0x9E8) != 1) {
            func_008D4910(self, 0xB);
        } else {
            func_008D4910(self, 0xE);
        }
    } else {
        func_008D4330(self, 0xE, 6, D_008732BC->prm->c);
    }
}
