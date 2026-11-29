#include "common.h"
extern "C" void* D_00872F48;
extern "C" void func_001ECC90(void* p, s32 v);
extern "C" s32 func_0038BA60(void* self, s32* e) {
    switch (*e) {
    case 0: func_001ECC90(D_00872F48, 0); break;
    case 1: func_001ECC90(D_00872F48, 1); break;
    }
    return 1;
}
