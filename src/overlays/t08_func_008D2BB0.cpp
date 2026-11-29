#include "common.h"
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548() {}
    C_00866548(const void* in);
    virtual ~C_00866548() {}
};
extern "C" void func_001F9760(C_00866548* out, const void* in);
inline C_00866548::C_00866548(const void* in) {
    func_001F9760(this, in);
}
extern "C" s32 func_00405E90(const C_00866548&, f32);
extern "C" s32 func_00278A50(void*);
extern "C" void func_008D1D70(void*, s32, s32);
extern "C" C_00866548 func_008D2AF0(void*);
extern "C" C_00866548 func_008D0250(void*, const C_00866548&);
extern "C" s32 func_00680488();
extern "C" s32 func_002F8B40(void*, void*);
extern "C" void func_008D2BB0(u8* self, f32 dt) {
    f32 t = *(f32*)(self + 0xA2C) - dt / 60.0f;
    *(f32*)(self + 0xA2C) = t;
    if (t <= 0.0f) {
        if (func_00405E90(C_00866548(self + 0x520), -10.0f)) {
            if (*(u8*)(self + 0xA10) == 0) {
                if (func_00278A50(self)) {
                    func_008D1D70(self, 0x25, 0);
                }
            }
        }
        func_008D0250(self + 0xD00, func_008D2AF0(self));
        f32 k = 4.656613e-10f * (f32)func_00680488();
        if (*(u8*)(self + 0xA13) != 0) {
            *(f32*)(self + 0xA2C) = 0.1f + 0.2f * k;
            s32 r = func_002F8B40(self, self + 0xD10);
            *(s32*)(self + 0xAA4) = r;
            if (r == 4) {
                *(u8*)(self + 0xA13) = 0;
            }
        } else {
            *(f32*)(self + 0xA2C) = 0.5f + 0.7f * k;
            if (*(f32*)(self + 0x514) > 1.2f) {
                *(f32*)(self + 0xA2C) = *(f32*)(self + 0xA2C) * 0.5f;
            }
        }
    }
}
