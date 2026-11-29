#include "common.h"
struct N { char pad[0x14]; s32 v; };
extern "C" const s16 D_007FC468[];
extern "C" void* func_001F7D20(s32 p);
extern "C" N* func_000FDA10(void* p, s32 i);
extern "C" void func_003D7B70(void* p, s32 v, s32 f);
extern "C" void func_000DA540(void* a, void* b, N* c);
extern "C" void func_003D7F10(void* p, void* q, s32 f);
extern "C" void func_003D8080(void* p, s32 a, s32 v);
extern "C" void func_003D82B0(void* p, s32 a);
extern "C" void func_003D82C0(void* p, s32 a);
extern "C" void func_003D84C0(void* p, f32 v);
extern "C" void func_00463FB0(char* self) {
    void* s = func_001F7D20(D_007FC468[0]);
    func_003D7B70(self + 0x1B0, func_000FDA10(func_000FDA10(s, 0), 0)->v, 1);
    func_000DA540(self + 0x1D0, self + 0x1B0, func_000FDA10(s, 1));
    func_003D7F10(self + 0x1E8, self + 0x1B0, 1);
    func_003D8080(self + 0x1E8, 0, func_000FDA10(func_000FDA10(s, 2), 0)->v);
    func_003D82B0(self + 0x1E8, 0);
    func_003D82C0(self + 0x1E8, 1);
    func_003D84C0(self + 0x1E8, 1.0f);
}
