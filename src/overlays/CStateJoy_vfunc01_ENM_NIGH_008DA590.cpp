#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Prm { u8 pad[0x64]; f32 c; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" CVector_ENM_NIGH func_008D2A00(void*, void*);
extern "C" s32 func_008D2A30(void*, const CVector_ENM_NIGH&);
extern "C" u8* func_002ED320();
extern "C" s32 func_008D2D30(void*, s32, s32, s32);
extern "C" void func_008D2DD0(void*);
extern "C" s32 func_008D2A10(void*);
extern "C" void func_008D2A20(void*);
extern "C" void func_008D4330(void*, s32, s32, f32);
extern "C" void CStateJoy_vfunc01_ENM_NIGH(u8* st, u8* self) {
    CVector_ENM_NIGH v = func_008D2A00(self + 0xD00, self + 0x520);
    s32 k = func_008D2A30(self, v);
    s32 step;
    if (*(s32*)(self + 0x9E8) != 1) {
        step = (s32)*(f32*)(func_002ED320() + 0x24);
    } else {
        step = (s32)*(f32*)(func_002ED320() + 0x94);
    }
    *(s32*)(self + 0xA3C) = *(s32*)(self + 0xA3C) + func_008D2D30(self, *(s32*)(self + 0xA3C), k, step);
    func_008D2DD0(self);
    if (*(u8*)(self + 0xA10) != 0) {
        *(f32*)(self + 0xCC0) = *(f32*)(self + 0xCC0) * 0.9f;
        *(f32*)(self + 0xCC8) = *(f32*)(self + 0xCC8) * 0.9f;
    }
    if (func_008D2A10(self) && *(u8*)(self + 0xA10) != 0) {
        *(s32*)(self + 0xA38) = *(s32*)(self + 0xA38) + 1;
        func_008D2A20(self);
        if (*(s32*)(self + 0xA38) >= 2) {
            func_008D4330(self, 0xE, 6, D_008732BC->prm->c);
            *(u8*)(self + 0xA19) = 0;
        }
    }
}
