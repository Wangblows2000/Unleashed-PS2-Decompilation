#include "common.h"
struct Nd { char pad[0x14]; void* v; };
extern "C" const s16 D_007F6080[];
extern "C" void* func_001F7D20(s32 id);
extern "C" Nd* func_000FDA10(void* p, s32 i);
extern "C" void func_003D7B70(void* p, void* v, s32 n);
extern "C" void func_000DA540(void* p, void* q, Nd* n);
extern "C" void func_003D7F10(void* p, void* q, s32 n);
extern "C" void func_003D8080(void* p, s32 i, void* v);
extern "C" void func_003D85F0(void* p, void* v);
extern "C" void func_003D8630(void* p, void* q);
extern "C" void func_003D87F0(void* p, f32 f);
extern "C" void func_003FF0E0(char* self) {
    void* r = func_001F7D20(D_007F6080[0]);
    func_003D7B70(self + 0x1B8, func_000FDA10(func_000FDA10(r, 0), 0)->v, 1);
    func_000DA540(self + 0x1D8, self + 0x1B8, func_000FDA10(r, 1));
    func_003D7F10(self + 0x1F0, self + 0x1B8, 6);
    func_003D8080(self + 0x1F0, 0, func_000FDA10(func_000FDA10(r, 2), 0)->v);
    func_003D8080(self + 0x1F0, 1, func_000FDA10(func_000FDA10(r, 2), 1)->v);
    func_003D8080(self + 0x1F0, 2, func_000FDA10(func_000FDA10(r, 2), 2)->v);
    func_003D8080(self + 0x1F0, 3, func_000FDA10(func_000FDA10(r, 2), 3)->v);
    func_003D8080(self + 0x1F0, 4, func_000FDA10(func_000FDA10(r, 2), 4)->v);
    func_003D8080(self + 0x1F0, 5, func_000FDA10(func_000FDA10(r, 2), 5)->v);
    func_003D85F0(self + 0x218, func_000FDA10(func_000FDA10(r, 2), 6)->v);
    func_003D8630(self + 0x218, self + 0x1B8);
    func_003D87F0(self + 0x218, 0.0f);
}
