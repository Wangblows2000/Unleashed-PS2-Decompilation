#include "common.h"
struct T { u8 p0[0xC8]; f32 unkC8; u8 p1[0x1064 - 0xCC]; f32 unk1064; };
extern "C" void* D_00872F48;
extern "C" void func_009850B0(T* s);
extern "C" void* func_001ED970(void* g);
extern "C" void func_003CA780(void* a, f32 v);
extern "C" void func_00985040(T* s, f32 v) {
    s->unkC8 += v;
    if (s->unkC8 >= 100.0f) s->unkC8 = 100.0f;
    func_009850B0(s);
    func_003CA780(func_001ED970(D_00872F48), s->unkC8 * s->unk1064);
}
