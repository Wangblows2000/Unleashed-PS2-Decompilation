#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 func_0011AB80(void* a, void* s);
extern "C" s32 func_0030A710(s32* o, void* a, int k);
extern "C" void func_00406C90(void* t, s32 v);
extern "C" u8 D_007F6BE0[];
extern "C" s32 func_00408FA0(char* t, void* a) {
    s32 v;
    if (func_00119AD0(a) != 2) return func_0011AB80(a, D_007F6BE0);
    if (func_0030A710(&v, a, 2) == 0) return func_0011AB80(a, D_007F6BE0);
    func_00406C90(t + 0x50, v);
    return 0;
}
