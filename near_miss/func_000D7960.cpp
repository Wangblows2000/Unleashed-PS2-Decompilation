// near miss: 1/11, address of global held in $s0 across call; C folds it
#include "common.h"
extern "C" f32 D_00872CA8[] __attribute__((section(".sdata")));
extern "C" f32 func_0067B2A0(f32);
extern "C" void func_000D7960(void) {
    D_00872CA8[0] = func_0067B2A0(0.0f);
}
