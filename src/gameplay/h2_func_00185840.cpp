#include "common.h"
extern void* D_00870BBC;
extern "C" s32 func_0018B300(void* a);
extern "C" void func_000DCC90(void* a, void* b);
extern "C" void func_0016E760(void* a, void* b);
extern "C" void func_000D2760(void* a, s32 b);
extern "C" s32 func_00185840(u8* a) {
    u8 tmp[0x10];
    if (func_0018B300(a) != 0) {
        func_000DCC90(tmp, D_00870BBC);
        func_0016E760(a, tmp);
        func_000D2760(tmp, -1);
        return 1;
    }
    return 0;
}
