#include "common.h"
struct S135R { char pad[0x14]; s32 f14; };
extern "C" void* func_0045F070(void*);
extern "C" void* func_001F7D20(void*);
extern "C" S135R* func_000FDA10(void*, s32);
extern "C" void func_003D7B70(void*, s32, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D7F10(void*, void*, s32);
extern "C" void func_003D8080(void*, s32, s32);
extern "C" void func_0045E680(char* self) {
    void* s1 = func_001F7D20(func_0045F070(self));
    u32 i;
    for (i = 0; i < 2; i++) {
        s32 a = func_000FDA10(func_000FDA10(s1, 0), i)->f14;
        char* s3 = self + 0x1B4 + (i << 5);
        func_003D7B70(s3, a, 1);
        func_000DA540(self + 0x1F4 + i * 24, s3, func_000FDA10(s1, 1));
    }
    func_003D7F10(self + 0x224, self + 0x1B4, 2);
    func_003D8080(self + 0x224, 0, func_000FDA10(func_000FDA10(s1, 2), 0)->f14);
    func_003D8080(self + 0x224, 1, func_000FDA10(func_000FDA10(s1, 2), 1)->f14);
}
