#include "common.h"
extern "C" void func_000DD9C0(void* p);
extern "C" void func_000DBF90(void* p, int f);
extern "C" void func_00100C50(void* p, int f);
extern "C" void func_000FF540(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" u8 D_0084A380[];
extern "C" u8 D_0084A360[];
extern "C" char* D_00872D80;
extern "C" char* D_00872D84;
extern "C" char* func_000DD7A0(char* self, s16 flags) {
    if (self) {
        D_00872D80 = 0;
        D_00872D84 = 0;
        func_000DD9C0(self);
        func_000DBF90(self + 0xD0, -1);
        char* b = self + 0xC0;
        if (b) {
            *(void**)(self + 0xCC) = D_0084A360;
            func_00100C50(b, 0);
        }
        char* a = self + 0xB0;
        if (a) {
            *(void**)(self + 0xBC) = D_0084A380;
            func_000FF540(a, 0);
        }
        if (flags > 0) func_000D6BF0(self);
    }
    return self;
}
