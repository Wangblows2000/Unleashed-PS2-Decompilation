#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Prm { u8 pad[0x20]; f32 a; u8 pad2[0x6C]; f32 b; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" CVector_ENM_NIGH func_008D2A00(void*, void*);
extern "C" s32 func_008D2A30(void*, const CVector_ENM_NIGH&);
extern "C" s32 func_008D2D30(void*, s32, s32, s32);
extern "C" void func_008D2DD0(void*);
extern "C" s32 func_008D2A10(void*);
extern "C" s32 func_00680488();
extern "C" f32 func_001F93B0(const CVector_ENM_NIGH&);
extern "C" void func_008D4910(void*, s32);
extern "C" void func_008D2A20(void*);
extern "C" void CStateLooking_vfunc01_ENM_NIGH(u8* st, u8* self) {
    CVector_ENM_NIGH v = func_008D2A00(self + 0xD00, self + 0x520);
    s32 k = func_008D2A30(self, v);
    s32 step;
    if (*(s32*)(self + 0x9E8) != 1) {
        step = (s32)D_008732BC->prm->a;
    } else {
        step = (s32)D_008732BC->prm->b;
    }
    *(s32*)(self + 0xA3C) = *(s32*)(self + 0xA3C) + func_008D2D30(self, *(s32*)(self + 0xA3C), k, step);
    func_008D2DD0(self);
    *(f32*)(self + 0xCC0) = *(f32*)(self + 0xCC0) * 0.9f;
    *(f32*)(self + 0xCC8) = *(f32*)(self + 0xCC8) * 0.9f;
    *(f32*)(st + 4) = *(f32*)(st + 4) + *(f32*)(self + 0xA54);
    if (func_008D2A10(self)) {
        if (*(f32*)(st + 4) > 0.5f) {
            s32 m = (func_00680488() / 128) & 3;
            if (m == 0) {
                if (func_001F93B0(v) < 5.29f) {
                    func_008D4910(self, 8);
                }
            } else if (m == 1) {
                func_008D4910(self, 1);
            }
            func_008D2A20(self);
        }
    }
}
