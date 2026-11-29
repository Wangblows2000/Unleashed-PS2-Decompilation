#include "common.h"
extern "C" void* func_001F7D20(s16 n);
extern "C" u8* func_000FDA10(void* p, s32 i);
extern "C" void func_003D7B70(void* a, s32 b, s32 c);
extern "C" void func_000DA540(void* a, void* b, void* c);
struct T20 { s16 v; char pad[18]; };
extern "C" T20 D_00804540[];
extern "C" void func_004CF700(u8* self) {
    void* s0 = func_001F7D20(D_00804540[*(s32*)(self + 0x1A0)].v);
    u8* v = func_000FDA10(func_000FDA10(s0, 0), 0);
    func_003D7B70(self + 0x1A8, *(s32*)(v + 0x14), 0);
    func_000DA540(self + 0x1C8, self + 0x1A8, func_000FDA10(s0, 1));
}
