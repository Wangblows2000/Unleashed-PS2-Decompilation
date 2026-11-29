#include "common.h"
extern "C" void* func_003EA670(void* self);
extern "C" void* func_001F7D20(void* a);
extern "C" char* func_000FDA10(void* a, int i);
extern "C" void func_003D7B70(void* a, int b, int c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_003EA140(char* self) {
    void* s1 = func_001F7D20(func_003EA670(self));
    u32 i = 0;
    do {
        char* b = func_000FDA10(func_000FDA10(s1, 0), i);
        char* p = self + (i << 5) + 0x1BC;
        func_003D7B70(p, *(int*)(b + 0x14), 0);
        func_000DA540(self + ((i * 3) << 3) + 0x21C, p, func_000FDA10(s1, 1));
        i++;
    } while (i < 3);
}
