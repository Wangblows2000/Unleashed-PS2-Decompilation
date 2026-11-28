#include "common.h"
struct O { u8 u0[0x48]; f32 f48[2]; u8 p[0x6A - 0x50]; u8 u6A; };
extern "C" void func_0098AB50(O*, f32);
extern "C" void func_0098AF00(O*, void*, f32);
extern "C" void func_0098AE00(O* s, void* a, f32 t) {
    f32 sum = 0.0f;
    for (u32 i = 0; i < 2; i++) sum += s->f48[i];
    if (s->u6A == 0 && sum > 0.0f) {
        func_0098AB50(s, t);
    }
    func_0098AF00(s, a, t);
}
