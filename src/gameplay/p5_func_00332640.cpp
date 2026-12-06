#include "common.h"
extern "C" void* D_00872F48;
extern "C" const f32 D_00871A58 __attribute__((section(".sdata")));
extern "C" f32 D_00871A54;
extern "C" f32 D_00871A68;
extern "C" f32 func_001EE390(void*);
extern "C" f32 func_00332640() {
    f32 a = D_00871A58 * D_00871A54;
    f32 b = func_001EE390(D_00872F48);
    return (a <= b) ? a - D_00871A68 : b;
}
