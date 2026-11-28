#include "common.h"
extern "C" void func_0032CD30(char* self, f32 x);
extern "C" s32 func_003D8530(char* p);
extern "C" void func_0032C4C0(char* self, f32 x);
extern "C" void func_0032C460(char* self, f32 x) {
    func_0032CD30(self, x);
    if (func_003D8530(self + 0x1D8) == 0) {
        *(u8*)(self + 0x200) = 2;
        *(u8*)(self + 0x201) = 0;
        func_0032C4C0(self, x);
    }
}
