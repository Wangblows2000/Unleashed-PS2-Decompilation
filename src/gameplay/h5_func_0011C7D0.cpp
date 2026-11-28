/*
 * func_0011C7D0 -- SLUS_218.46, 0x0011C7D0, 88 bytes. Names are placeholders.
 * r = a2 >= 0 ? func_00157790(obj, a2 + *(obj+0x34) - 1) : func_00157770(obj, a2).
 * Then func_001576B0(self, r).
 * TENTATIVE: parameter types and names; meaning of the calls.
 */
#include "common.h"
struct H5Obj11C7D0 {
    u8 pad0[0x34];
    s32 f34;
};
extern "C" void* func_00157770(void* obj, s32 a);
extern "C" void* func_00157790(void* obj, s32 a);
extern "C" void func_001576B0(void* self, void* r);
extern "C" void func_0011C7D0(void* self, H5Obj11C7D0* obj, s32 a2) {
    void* r;
    if (a2 >= 0) {
        r = func_00157790(obj, a2 + obj->f34 - 1);
    } else {
        r = func_00157770(obj, a2);
    }
    func_001576B0(self, r);
}
