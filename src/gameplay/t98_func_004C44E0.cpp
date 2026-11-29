#include "common.h"
struct G37A0 { s16 v; char pad[30]; };
extern "C" const G37A0 D_008037A0;
extern "C" void* func_001F7D20(s32);
extern "C" char* func_000FDA10(void*, s32);
extern "C" void func_003D7B70(void*, s32, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D7F10(void*, void*, s32);
extern "C" void func_003D8080(void*, s32, s32);
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D82C0(void*, s32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_004C44E0(char* s0) {
    char* s = s0;
    void* r = func_001F7D20(D_008037A0.v);
    func_003D7B70(s + 0x1A4, *(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14), 1);
    func_000DA540(s + 0x1C4, s + 0x1A4, func_000FDA10(r, 1));
    func_003D7F10(s + 0x1DC, s + 0x1A4, 2);
    func_003D8080(s + 0x1DC, 0, *(s32*)(func_000FDA10(func_000FDA10(r, 2), 0) + 0x14));
    func_003D8080(s + 0x1DC, 1, *(s32*)(func_000FDA10(func_000FDA10(r, 2), 1) + 0x14));
    func_003D7B70(s + 0x204, *(s32*)(func_000FDA10(func_000FDA10(r, 0), 1) + 0x14), 1);
    func_000DA540(s + 0x224, s + 0x204, func_000FDA10(r, 1));
    func_003D7F10(s + 0x23C, s + 0x204, 1);
    func_003D8080(s + 0x23C, 0, *(s32*)(func_000FDA10(func_000FDA10(r, 2), 2) + 0x14));
    func_003D82B0(s + 0x23C, 0);
    func_003D82C0(s + 0x23C, 1);
    func_003D84C0(s + 0x23C, 1.0f);
}
