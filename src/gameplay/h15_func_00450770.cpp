#include "common.h"
extern s32 D_0087F7C4[];
extern "C" void* func_00364F90(void*);
extern "C" s32 func_0036CE50(void*);
struct H15Obj450770 {
    char pad[0x110];
    u8 f110;
};
extern "C" s32 func_00450770(H15Obj450770* a0) {
    if (a0->f110 == 1) {
        return D_0087F7C4[0] != 0;
    }
    void* p = func_00364F90(a0);
    return func_0036CE50(p) != 0;
}
