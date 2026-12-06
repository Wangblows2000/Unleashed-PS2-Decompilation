#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
u8* func_00164070(void* p);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
f32 func_001F96E0(void* a, void* b);
s32 func_00278A50(void* p);
void func_0095F6F0(void* p, s32 a, s32 b, s32 c, f32 k);
void func_0095F5D0(void* p, s32 a);
void func_0095F8D0(void* p, s32 a, s32 b);
s32 func_00680488();
}
inline void Sub(u8* o, f32 d) {
    if (func_00278A50(o)) {
        if (d > 0.0f) func_0095F6F0(o, 0x1C, 0, 1, 1.0f);
        else func_0095F6F0(o, 0x1D, 0, 1, 1.0f);
    } else {
        if (d > 0.0f) func_0095F6F0(o, 6, 0, 1, 1.0f);
        else func_0095F6F0(o, 8, 0, 1, 1.0f);
        if (*(f32*)(o + 0xA94) < 1.0f) *(f32*)(o + 0xA94) = 3.0f;
        *(s32*)(o + 0xA24) = 0;
        *(s32*)(o + 0xCB4) = 1;
    }
}
extern "C" void EnmReckLess_CStateDamage_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    *(s32*)(self + 0x64) = 0;
    func_008D0250(o + 0xA90, *(CVector_ENM_NIGH*)(o + 0xAD0));
    f32 d = func_001F96E0(o + 0xAD0, o + 0xA70);
    switch (*(s32*)(o + 0xCB4)) {
    case 0:
        if (func_00278A50(o)) {
            *(s32*)(self + 0x68) = *(u8*)(o + 0xCC4);
        } else {
            *(s32*)(self + 0x68) = 0;
        }
        func_008D0250(self + 0x70, *(CVector_ENM_NIGH*)(o + 0x520));
        if (*(s32*)(o + 0xA38) == 0) {
            Sub(o, d);
        } else {
            func_0095F6F0(o, 9, 0, 1, 1.0f);
            func_0095F5D0(o, 1);
            *(s32*)(o + 0xA24) = 0;
            *(s32*)(o + 0xCB4) = 2;
        }
        break;
    case 1:
        if (d > 0.0f) func_0095F6F0(o, 5, 0, 1, 1.0f);
        else func_0095F6F0(o, 7, 0, 1, 1.0f);
        *(s32*)(o + 0xA24) = 0;
        break;
    case 2:
        func_0095F6F0(o, 9, 0, 1, 1.0f);
        func_0095F5D0(o, 1);
        *(s32*)(o + 0xA24) = 0;
        break;
    case 3:
        Sub(o, d);
        break;
    case 4:
    default:
        func_0095F5D0(o, 0);
        func_0095F6F0(o, 1, 0, 1, 1.0f);
        break;
    }
    if (func_00278A50(o)) {
        if ((s32)(4.0f * (4.656613e-10f * (f32)func_00680488())) == 0) {
            if (*(s32*)(o + 0xCB4) == 0) func_0095F8D0(o, 0x236AE, 0);
            else func_0095F8D0(o, 0x336AE, 0);
        }
    } else {
        func_0095F8D0(o, 0x636AE, 0);
    }
    *(s32*)(o + 0xA3C) = 1;
}
