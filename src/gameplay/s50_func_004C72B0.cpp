#include "common.h"
struct V16 { char b[16]; };
extern "C" void* func_001FE690(void* out);
extern "C" void* func_001FECE0(void* out, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 func_001FEF90(void* p, void* a, void* b);
extern "C" void* D_00872FAC;
extern "C" void func_004C72B0(u8* self) {
    for (s32 i = 0; i < 3; i++) { int j = i << 2; *(s32*)((int)self + j + 0x1B0) = -1; }
    V16 a, b;
    void* ra = func_001FE690(&a);
    void* rb = func_001FECE0(&b, 0xF, 0x16, 0x14, 0x17, 0x15);
    *(s32*)(self + 0x250) = func_001FEF90(D_00872FAC, ra, rb);
}
