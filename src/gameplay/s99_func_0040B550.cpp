#include "common.h"
extern "C" int func_0040CDD0();
extern "C" char* func_001F7D20(int);
extern "C" char* func_000FDA10(char*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, char*);
extern "C" void func_003D85F0(void*, int);
extern "C" void func_003D8630(void*, void*);
extern "C" void func_0040B550(char* self) {
    char* p = func_001F7D20(func_0040CDD0());
    for (int i = 0; i < 3; i++) {
        int n1 = *(int*)(func_000FDA10(func_000FDA10(p, 0), i) + 0x14);
        char* a = self + (i << 5) + 0x1B0;
        func_003D7B70(a, n1, 0);
        func_000DA540(self + i * 24 + 0x210, a, func_000FDA10(p, 1));
        int n2 = *(int*)(func_000FDA10(func_000FDA10(p, 2), i) + 0x14);
        char* b = self + (i << 4) + 0x258;
        func_003D85F0(b, n2);
        func_003D8630(b, a);
    }
}
