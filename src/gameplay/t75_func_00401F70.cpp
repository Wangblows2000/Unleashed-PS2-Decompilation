#include "common.h"
struct N { char pad[0x14]; s32 v; };
extern "C" void* func_00402730(void* self);
extern "C" void* func_001F7D20(void* p);
extern "C" N* func_000FDA10(void* p, s32 i);
extern "C" void func_003D7B70(void* p, s32 v, s32 f);
extern "C" void func_000DA540(void* a, void* b, N* c);
extern "C" void func_003D7F10(void* p, void* q, s32 f);
extern "C" void func_003D8080(void* p, s32 a, s32 v);
extern "C" void func_003D82B0(void* p, s32 a);
extern "C" void func_00401F70(char* self) {
    if (*(u8*)(self + 0x220) == 5) return;
    void* s = func_001F7D20(func_00402730(self));
    func_003D7B70(self + 0x1C0, func_000FDA10(func_000FDA10(s, 0), 0)->v, 1);
    func_000DA540(self + 0x1E0, self + 0x1C0, func_000FDA10(s, 1));
    if (*(u8*)(self + 0x220) != 0) return;
    func_003D7F10(self + 0x1F8, self + 0x1C0, 1);
    func_003D8080(self + 0x1F8, 0, func_000FDA10(func_000FDA10(s, 2), 0)->v);
    func_003D82B0(self + 0x1F8, 0);
}
