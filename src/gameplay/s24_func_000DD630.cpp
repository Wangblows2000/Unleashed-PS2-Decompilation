#include "common.h"
extern "C" void func_000FF630(void* p);
extern "C" void func_00100D40(void* p);
extern "C" u8 D_0084A380[];
extern "C" u8 D_0084A360[];
extern "C" char* D_00872D80;
extern "C" char* D_00872D84;
static inline void setg(char* x, char* y) { D_00872D80 = x; D_00872D84 = y; }
extern "C" char* func_000DD630(char* self) {
    char* a = self + 0xB0;
    func_000FF630(a);
    *(void**)(a + 0xC) = D_0084A380;
    char* b = self + 0xC0;
    func_00100D40(b);
    *(void**)(b + 0xC) = D_0084A360;
    *(int*)(self + 0xD0) = 0;
    *(int*)(self + 0xD4) = 0;
    *(int*)(self + 0xD8) = 0;
    D_00872D80 = self + 0xB0; D_00872D84 = self + 0xC0;
    int i = 0;
    do { ((int*)self)[i] = -1; i++; } while (i < 0x2C);
    return self;
}
