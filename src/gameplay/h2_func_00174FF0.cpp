#include "common.h"
extern f32 D_00870B14;
extern f32 D_00870B0C;
extern f32 D_00870B10;
extern "C" void* func_00170A40(void* a);
extern "C" s32 func_001856C0(void* p, s32 n);
extern "C" f32 func_00174FF0(void* a, void* b) {
    void* v = func_00170A40(a);
    s32 r = func_001856C0(v, 0x14);
    if (r != 0) {
        return D_00870B14;
    }
    if (b != 0) {
        return D_00870B10;
    }
    return D_00870B0C;
}
