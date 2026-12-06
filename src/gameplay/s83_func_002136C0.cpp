#include "common.h"
extern "C" void* func_001F12D0(void*);
extern "C" void func_00213320(void*, u8*, u8*, void*, void*);
extern "C" char* func_00213880(void*);
extern "C" void func_00213830(void*, void*);
extern "C" int func_00213800(int);
extern "C" int func_002137F0(int);
extern "C" void hkpAllCdPointCollector_vfunc01(void*, void*);
extern "C" void func_003040C0(void*, void*);
extern "C" void func_002136C0(char* a, char* b) {
    char* p = *(char**)(b + 0x24);
    while (*(char**)(p + 0xC)) p = *(char**)(p + 0xC);
    void* s1 = func_001F12D0(p);
    u8 c5F, c5E;
    func_00213320(*(void**)(a + 0x1A0), &c5F, &c5E, s1, b);
    if (c5E) {
        char* s0 = func_00213880(a + 0x1B0);
        func_00213830(s0, b);
        *(int*)(s0 + 0x20) = func_00213800(*(int*)(b + 0x20));
        *(int*)(s0 + 0x24) = func_002137F0(*(int*)(b + 0x20));
        *(int*)(s0 + 0x28) = func_00213800(*(int*)(b + 0x24));
        *(int*)(s0 + 0x2C) = func_002137F0(*(int*)(b + 0x24));
    }
    if (!c5F) {
        hkpAllCdPointCollector_vfunc01(a, b);
        char* o = *(char**)(a + 0x340);
        if (o) {
            if (*(f32*)(o + 0x58) > *(f32*)(b + 4)) {
                func_003040C0(o, s1);
                *(f32*)(*(char**)(a + 0x340) + 0x58) = *(f32*)(b + 4);
            }
        }
    }
}
