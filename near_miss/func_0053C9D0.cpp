// near miss: 13/19, lui $at global load + beqz v0 look GCC-made (Havok), not MW
#include "common.h"

extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void hkDebugDisplay_Construct(void*);

struct Obj_0053C9D0 {
    char pad0[4];
    s16 size;
    char pad6[0x18 - 6];

    static void* operator new(unsigned int n) {
        Obj_0053C9D0* b = (Obj_0053C9D0*)func_00552A30(D_00872F58, n, 0x34);
        b->size = n;
        return b;
    }
    Obj_0053C9D0() { hkDebugDisplay_Construct(this); }
};

extern "C" void* func_0053C9D0(void) {
    return new Obj_0053C9D0;
}
