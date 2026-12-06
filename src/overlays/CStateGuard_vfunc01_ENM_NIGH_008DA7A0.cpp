#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Prm { u8 pad[0x58]; f32 t; u8 pad2[8]; f32 c; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" CVector_ENM_NIGH func_008D2A00(void*, void*);
extern "C" s32 func_008D2A30(void*, const CVector_ENM_NIGH&);
extern "C" s32 func_008D2D30(void*, s32, s32, s32);
extern "C" void func_008D2DD0(void*);
extern "C" s32 func_008D2A10(void*);
extern "C" s32 func_008D4AA0(void*, f32);
extern "C" void func_008D2EE0(void*, s32);
extern "C" void func_008D4910(void*, s32);
extern "C" s32 func_00680488();
extern "C" void func_008D4330(void*, s32, s32, f32);
extern "C" void CStateGuard_vfunc01_ENM_NIGH(u8* st, u8* self) {
    CVector_ENM_NIGH v = func_008D2A00(self + 0xD00, self + 0x520);
    s32 k = func_008D2A30(self, v);
    *(s32*)(self + 0xA3C) = *(s32*)(self + 0xA3C) + func_008D2D30(self, *(s32*)(self + 0xA3C), k, 0x800);
    func_008D2DD0(self);
    if (*(u8*)(self + 0xA10) != 0) {
        *(f32*)(self + 0xCC0) = *(f32*)(self + 0xCC0) * 0.9f;
        *(f32*)(self + 0xCC8) = *(f32*)(self + 0xCC8) * 0.9f;
    }
    if (func_008D2A10(self)) {
        *(f32*)(st + 4) = *(f32*)(st + 4) + *(f32*)(self + 0xA54);
        if (*(f32*)(st + 4) > D_008732BC->prm->t) {
            if (!func_008D4AA0(self, 0.2f)) {
                func_008D2EE0(self, 0);
                func_008D4910(self, 1);
            } else if (func_00680488() & 0x800) {
                func_008D4910(self, 8);
            } else {
                func_008D4330(self, 0xE, 6, D_008732BC->prm->c);
            }
        }
    }
}
