#include "common.h"
struct P { char pad[0x28]; f32 f28; };
extern "C" const u8 D_00871A6C __attribute__((section(".sdata")));
extern "C" s32 D_0087F7C4[];
extern "C" P* D_00872F48;
extern "C" f32 D_00871A58;
extern "C" f32 D_00871A54;
extern "C" f32 D_00871A70;
extern "C" s32 func_001EE370(void*);
extern "C" f32 func_001EE380(void*, s32);
extern "C" f32 func_00332690() {
    f32 v;
    if (D_00871A6C) {
        v = func_001EE380(D_00872F48, func_001EE370(D_00872F48) - 1);
    } else if (D_0087F7C4[0] == 0) {
        v = func_001EE380(D_00872F48, func_001EE370(D_00872F48) - 1);
    } else {
        v = D_00872F48->f28;
    }
    f32 lim = D_00871A58 * D_00871A54;
    return (lim <= v) ? lim - D_00871A70 : v;
}
