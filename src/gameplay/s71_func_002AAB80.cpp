#include "common.h"
extern "C" s32 D_008709F4;
extern "C" f32 D_0087009C;
extern "C" f32 D_008700EC;
extern "C" f32 D_00871488;
extern "C" f32 D_0087148C;
extern "C" f32 D_00871490;
extern "C" char* func_00164070();
extern "C" void func_00168CE0(void* p);
extern "C" f32 func_001640A0(void* p);
extern "C" void func_001F9920(void* d, f32 a, f32 b, f32 c, f32 d2, f32 e, f32 f);
extern "C" void func_002AAB80(void* a) {
    char* o = func_00164070();
    func_00168CE0(o);
    f32 lim = D_0087009C * (f32)D_008709F4;
    f32 r = func_001640A0(a);
    func_001F9920(o + 0x34, *(f32*)(o + 0x30), lim, D_008700EC * D_00871488, D_008700EC * D_0087148C, D_008700EC * D_00871490, r);
    f32 r2 = func_001640A0(a);
    f32* p = (f32*)o;
    p[0xC] = p[0xC] + p[0xD] * r2;
    if (0.0f < p[0xD]) {
        if (lim < p[0xC]) p[0xC] = lim;
    } else {
        if (p[0xC] < lim) p[0xC] = lim;
    }
}
