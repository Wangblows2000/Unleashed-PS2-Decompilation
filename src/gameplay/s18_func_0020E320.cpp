#include "common.h"
extern "C" char* D_008712EC;
struct Str16 { char b[16]; };
extern "C" char* func_00164070();
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_0016E5A0(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_0020E320(char* a) {
    char* s = func_00164070();
    if (*(u8*)(a + 0x69) != 0 && *(u8*)(a + 0x6A) == 0) {
        Str16 l;
        func_000DCC90(&l, D_008712EC);
        func_0016E5A0(s, &l);
        func_000D2760(&l, -1);
    }
}
