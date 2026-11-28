#include "common.h"
extern "C" int D_00870BCC;
extern "C" int func_001788D0(int, int);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E560(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0018FDB0(char* self, f32 f) {
    if (!func_001788D0(*(int*)(self + 0x37C), 0x21)) {
        *(f32*)(self + 0x438) = f;
        char b[16];
        func_000DCC90(b, D_00870BCC);
        func_0016E560(self, b);
        func_000D2760(b, -1);
    }
}
