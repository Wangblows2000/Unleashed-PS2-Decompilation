#include "common.h"
extern "C" void func_00222DC0(void* p);
extern "C" void func_00216C70(void* p);
extern "C" void __construct_array(void* p, void (*a)(), void (*b)(), s32 c, s32 d);
extern "C" void func_00237260();
extern "C" void func_000D2760();
extern "C" void func_00477DA0(void* p);
extern "C" void* func_00477720(char* self) {
    func_00222DC0(self);
    func_00216C70(self + 0x10);
    { s32* b = (s32*)(self + 0x28); u32 i = 0; do { b[i] = 0; i++; } while (i < 3); }
    __construct_array(self + 0x40, func_00237260, func_000D2760, 0xC, 3);
    { s32* b = (s32*)(self + 0x64); u32 i = 0; do { b[i] = 0; i++; } while (i < 3); }
    { s32* b = (s32*)(self + 0x70); u32 i = 0; do { b[i] = 0; i++; } while (i < 3); }
    { s32* b = (s32*)(self + 0x7C); u32 i = 0; do { b[i] = 0; i++; } while (i < 3); }
    func_00477DA0(self);
    return self;
}
