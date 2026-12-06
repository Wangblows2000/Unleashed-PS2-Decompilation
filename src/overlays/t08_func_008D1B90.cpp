#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_00388EE0(void*);
extern "C" void func_0029BBF0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D98A0(void*, s32, s32, u32, s32, s32);
extern "C" void func_0029BC40(void*);
extern "C" f32 func_00278A40(void*);
extern "C" u8* func_002ED320();
extern "C" CVector_ENM_NIGH func_008D1D10(void*, const CVector_ENM_NIGH&);
extern "C" void func_0041BD50(void*, const CVector_ENM_NIGH&, f32, f32);
extern "C" void func_000DED20();
extern "C" s32 func_008D1B90(u8* self) {
    if (*(u8*)(self + 0xA0F) == 0) {
        return 0;
    }
    if (*(u8*)(self + 0xA0D) == 0) {
        return 0;
    }
    func_00388EE0(self + 0x1078);
    func_0029BBF0(self + 0xC08);
    func_000D9530(self + 0x4B0);
    func_000D98A0(self + 0x4D0, *(s32*)(self + 0x598), *(s32*)(self + 0x594), 0x80000000, 0, 1);
    func_0029BC40(self + 0xC08);
    f32 b;
    f32 a = func_00278A40(self);
    if (*(s32*)(self + 0x9E8) == 0) {
        if (*(s32*)(self + 0xA00) == 0) {
            b = *(f32*)(func_002ED320() + 0x74);
        } else {
            b = *(f32*)(func_002ED320() + 0x78);
        }
    } else {
        if (*(s32*)(self + 0xA00) == 0) {
            b = *(f32*)(func_002ED320() + 0xB0);
        } else {
            b = *(f32*)(func_002ED320() + 0xB4);
        }
    }
    f32 k = 1.5f;
    if (*(s32*)(self + 0x9E8) == 1) {
        k = 2.0f;
    }
    {
        CVector_ENM_NIGH v(0.0f, k * *(f32*)(self + 0x9D4), 0.0f);
        CVector_ENM_NIGH t = func_008D1D10(self + 0x520, v);
        func_0041BD50(self + 0x1088, t, a, b);
    }
    func_000DED20();
    return 1;
}
