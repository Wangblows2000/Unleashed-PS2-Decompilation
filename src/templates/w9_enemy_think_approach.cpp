// Family template (TENTATIVE): enemy decision step returning 1 when it keeps moving. If the global word D_@A0@ is
// set: set bit 0 of the halfword at +4 and return 0. If byte +0xD20 == 1: return 0 unless (u8)func_00278A00(this) and
// func_00405CD0(this + 0xA80), then clear it. Unless func_001F7B00(this): if func_001F94F0(this + 0x520,
// func_@A1@(this)) >= 10.0f (vector temporary, vptr C_00866548) then func_001F7C00(this, 0); unkD60 = 0;
// func_0023B0D0(this, 0); func_@A2@(this); func_00278B20(this, this + 0x998); return 0. Otherwise the same calls with
// 1 and return 1. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_00866548 {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_00866548() {}
};
extern "C" {
extern u32 D_@A0@;
s32 func_00278A00(void* self);
s32 func_00405CD0(void* p);
s32 func_001F7B00(void* self);
C_00866548 func_@A1@(void* self);
f32 func_001F94F0(void* pos, const C_00866548& v);
void func_001F7C00(void* self, s32 a);
void func_0023B0D0(void* self, s32 a);
void func_@A2@(void* self);
void func_00278B20(void* self, void* p);
}
extern "C" s32 func_@SELF@(u8* self) {
    if (D_@A0@) {
        *(u16*)(self + 4) |= 1;
        return 0;
    }
    if (self[0xD20] == 1) {
        if (!(u8)func_00278A00(self)) {
            return 0;
        }
        if (!func_00405CD0(self + 0xA80)) {
            return 0;
        }
        self[0xD20] = 0;
    }
    if (!func_001F7B00(self)) {
        if (func_001F94F0(self + 0x520, func_@A1@(self)) >= 10.0f) {
            func_001F7C00(self, 0);
            *(u32*)(self + 0xD60) = 0;
            func_0023B0D0(self, 0);
            func_@A2@(self);
            func_00278B20(self, self + 0x998);
            return 0;
        }
    }
    func_001F7C00(self, 1);
    *(u32*)(self + 0xD60) = 1;
    func_0023B0D0(self, 1);
    return 1;
}
