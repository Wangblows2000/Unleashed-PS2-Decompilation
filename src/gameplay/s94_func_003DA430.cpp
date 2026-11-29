#include "common.h"
extern "C" {
void* func_003DB020();
void* func_001F7D20(void* p);
u8* func_000FDA10(void* p, s32 i);
void func_003D7B70(void* a, void* b, s32 c);
void func_000DA540(void* a, void* b, void* c);
void func_003D7F10(void* a, void* b, s32 c);
void func_003D8080(void* a, s32 b, void* c);
}
extern "C" void func_003DA430(u8* self) {
    void* s1 = func_001F7D20(func_003DB020());
    for (s32 i = 0; i < 2; i++) {
        void* x = *(void**)(func_000FDA10(func_000FDA10(s1, 0), i) + 0x14);
        u8* s3 = self + 0x1B0 + i * 32;
        func_003D7B70(s3, x, 1);
        func_000DA540(self + 0x1F0 + i * 24, s3, func_000FDA10(s1, 1));
    }
    func_003D7F10(self + 0x220, self + 0x1D0, 1);
    func_003D8080(self + 0x220, 0, *(void**)(func_000FDA10(func_000FDA10(s1, 2), 0) + 0x14));
}
