#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F94C0(CVector_ENM_NIGH*);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
struct Prm { u8 pad[0x20]; f32 a; u8 pad2[0x6C]; f32 b; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" u8* func_002ED320();
extern "C" void func_008D4090(void*, void*, s32, f32);
extern "C" s32 func_002F8B40(void*, const CVector_ENM_NIGH&);
extern "C" void func_008D4910(void*, s32);
extern "C" s32 func_008D2A10(void*);
extern "C" s32 func_00680488();
extern "C" void func_008D2A20(void*);
extern "C" void CStateChase_vfunc01_ENM_NIGH(u8* st, u8* self) {
    f32 sc;
    if (*(s32*)(self + 0x9E8) != 1) {
        sc = *(f32*)(func_002ED320() + 0x1C);
    } else {
        sc = *(f32*)(func_002ED320() + 0x8C);
    }
    s32 step;
    if (*(s32*)(self + 0x9E8) != 1) {
        step = (s32)D_008732BC->prm->a;
    } else {
        step = (s32)D_008732BC->prm->b;
    }
    func_008D4090(self, self + 0xD00, step, sc);
    *(f32*)(st + 4) = *(f32*)(st + 4) + *(f32*)(self + 0xA54);
    f32 th = 1.5f;
    if (*(s32*)(self + 0x9E8) == 1) {
        th = 0.0f;
    }
    if (*(f32*)(st + 4) > th) {
        CVector_ENM_NIGH v;
        if (func_002F8B40(self, v) < 4) {
            func_008D4910(self, 0xE);
            return;
        }
        *(f32*)(st + 4) = 0.0f;
    }
    if (func_008D2A10(self)) {
        if (((func_00680488() / 128) & 0x1F) == 0) {
            func_008D4910(self, 3);
        } else {
            func_008D2A20(self);
        }
    }
}
