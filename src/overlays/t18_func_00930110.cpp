#include "common.h"
struct CC_00930840 { u8 raw[0xF0]; CC_00930840(void* h); };
extern "C" CC_00930840* D_008740F8;
extern "C" void* D_00872CD8;
extern "C" s8 D_00873FAC;
extern "C" u8 D_009484D0[];
extern "C" u8 D_00948BD0[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void* func_000E5540(void* h, s32 n);
static inline void* Heap() {
    if (!D_00872CD8) {
        if (!D_00873FAC) {
            TMainTask_Construct(D_009484D0);
            func_00539F80(D_009484D0, (void*)TMainTask_Destruct, D_00948BD0);
            D_00873FAC = 1;
        }
        D_00872CD8 = D_009484D0;
    }
    return D_00872CD8;
}
static inline CC_00930840* Create() {
    if (!D_008740F8) {
        D_008740F8 = new CC_00930840(func_000E5540(Heap(), 4));
    }
    return D_008740F8;
}
extern "C" CC_00930840* func_00930110() {
    if (D_008740F8) {
        return D_008740F8;
    }
    return Create();
}
