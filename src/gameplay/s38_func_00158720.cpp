#include "common.h"
extern "C" s32 func_00119AD0(void* a);
extern "C" void func_00118F30(void* a);
extern "C" void func_00116C00(void* a, void* b, s32 c);
extern "C" s32 func_0011A500(void* a, s32 b);
extern "C" void func_00119B80(void* a, s32 b);
extern "C" void func_00119030(void* a, s32 b);
extern "C" void func_00116CB0(void* a, s32 b);
extern "C" s32 func_0011AD00(void* a, s32 b, s32 c, s32 d);
extern "C" s32 func_001199F0(void* a, s32 b, void* c, u32 d);
extern "C" void func_00119AE0(void* a, s32 b);
extern "C" char D_007ACA10[];
extern "C" s32 func_00158720(void* a, s32 arg) {
    s32 s0 = func_00119AD0(a);
    func_00118F30(a);
    func_00116C00(a, D_007ACA10, -1);
    if (func_0011A500(a, -2) >= 0) {
        func_00119B80(a, -2);
        func_00119030(a, 1);
        func_00116CB0(a, arg);
        u8* loc = 0;
        if (func_0011AD00(a, 2, 1, 0) >= 0) {
            if (func_001199F0(a, -1, &loc, 0x80000002) >= 0) {
                func_00119B80(a, -2);
                return *(s32*)(loc + 0x10);
            }
        }
    }
    func_00119AE0(a, s0);
    return 0;
}
