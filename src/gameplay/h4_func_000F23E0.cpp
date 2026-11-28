/*
 * func_000F23E0 -- SLUS_218.46, 0x000F23E0, 76 bytes. Names are placeholders.
 * Calls func_000E5A40 on a0, then func_000E1A70 and func_000E5140 with the global float
 * D_008709A8, then func_000F2490 on a0.
 * TENTATIVE: parameter type; callee types; meaning of the float global.
 */
#include "common.h"
extern "C" f32 D_008709A8;
extern "C" void* func_000E5A40(u8* a);
extern "C" void* func_000E1A70(void* a, f32 v);
extern "C" void* func_000E5920(void);
extern "C" void func_000E5140(void* a, f32 v);
extern "C" void func_000F2490(u8* a);
extern "C" void func_000F23E0(u8* a0) {
    void* p = func_000E5A40(a0);
    func_000E1A70(p, D_008709A8);
    void* q = func_000E5920();
    func_000E5140(q, D_008709A8);
    func_000F2490(a0);
}
