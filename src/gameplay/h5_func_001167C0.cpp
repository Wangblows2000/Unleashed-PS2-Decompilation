/*
 * func_001167C0 -- SLUS_218.46, 0x001167C0, 76 bytes. Names are placeholders.
 * Takes the pointer at self+0x80 as s0, calls the virtual slot at offset 0x14 of the object at s0+0x44
 * (vtable address unknown; slot index 3 of a class with four virtuals), then calls
 * func_00148CA0(s0, -1) and __dla__FPv_thunk(s0, 0xAC).
 * TENTATIVE: parameter type; meanings of the calls and slot.
 */
#include "common.h"
extern "C" void func_00148CA0(void* self, s32 a1);
extern "C" void __dla__FPv_thunk(void* self, s32 a1);
struct H5VObj1167C0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
};
extern "C" void func_001167C0(void* self) {
    void* s0 = *(void**)((u8*)self + 0x80);
    H5VObj1167C0* obj = *(H5VObj1167C0**)((u8*)s0 + 0x44);
    obj->slot3();
    func_00148CA0(s0, -1);
    __dla__FPv_thunk(s0, 0xAC);
}
