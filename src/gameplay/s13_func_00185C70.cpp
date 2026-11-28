#include "common.h"
extern "C" int D_00870BD4;
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E5E0(void*, void*, f32);
extern "C" void func_0016E5D0(void*, void*, f32);
extern "C" void func_000D2760(void*, int);
extern "C" void func_00185C70(char* self, f32 f) {
    if (f != 0.0f) {
        char b[16];
        func_000DCC90(b, D_00870BD4);
        func_0016E5E0(self, b, 0.0f);
        func_000D2760(b, -1);
    *(f32*)(self + 0x488) = f;
    char c[16];
    func_000DCC90(c, D_00870BD4);
    func_0016E5D0(self, c, 0.0f);
    func_000D2760(c, -1);
    }
}
