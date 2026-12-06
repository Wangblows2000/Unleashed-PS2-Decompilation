/* w17: ENM_NIGH 0x0092A120, 200 bytes. Pick a helper chain by mode (0 or 1; any other mode leaves the value unset), then reset the owner's state and invoke the 10th virtual method of the object at +0xFFC with the value; roles TENTATIVE. */
#include "common.h"
struct W17Obj {
    virtual void f0(void* a); virtual void f1(void* a); virtual void f2(void* a); virtual void f3(void* a); virtual void f4(void* a); virtual void f5(void* a); virtual void f6(void* a); virtual void f7(void* a); virtual void f8(void* a); virtual void f9(void* a);
};
extern "C" void* func_001FE690(void* b);
extern "C" void* Bitset128_ConstructWithBit(void* b, s32 n);
extern "C" void* func_001FEA90(void* b, s32 n, s32 a, s32 c);
extern "C" void* func_001FEE70(void* a, void* b);
extern "C" void func_0023B0D0(u8* o, s32 a);
extern "C" void func_0092A120(u8* self, s32 mode) {
    void* v;
    switch (mode) {
    case 0: {
        u8 b3[16];
        u8 b4[16];
        void* s0 = func_001FE690(b3);
        v = func_001FEE70(s0, Bitset128_ConstructWithBit(b4, 0x10));
        break;
    }
    case 1: {
        u8 b1[16];
        u8 b2[16];
        void* s0 = func_001FE690(b1);
        v = func_001FEE70(s0, func_001FEA90(b2, 0x10, 0x1B, 8));
        break;
    }
    }
    W17Obj* o = *(W17Obj**)(self + 0xFFC);
    func_0023B0D0(self, 0);
    o->f9(v);
}
