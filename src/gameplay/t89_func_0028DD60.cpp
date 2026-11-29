#include "common.h"
struct Q6 { f32 a, b, c, d, e, f; };
struct M2 { f32 a0, a4, a8, aC, a10, a14; };
struct M { f32 a0, a4, a8, aC, a10, a14; M2* p18; Q6* p1C; };
extern M* D_00873168;
extern M* D_0087316C;
extern "C" void func_0028DD60(f32 sx, f32 sy) {
    D_0087316C->a0 = D_00873168->a0 * sx;
    D_0087316C->a4 = D_00873168->a4 * sy;
    D_0087316C->aC = D_00873168->aC * sx;
    D_0087316C->a10 = D_00873168->a10 * sy;
    if (D_0087316C->p18) {
        D_0087316C->p18->a0 = D_00873168->p18->a0 * sx;
        D_0087316C->p18->a4 = D_00873168->p18->a4 * sy;
        D_0087316C->p18->aC = D_00873168->p18->aC * sx;
        D_0087316C->p18->a10 = D_00873168->p18->a10 * sy;
    }
    if (D_0087316C != D_00873168) {
        D_0087316C->a8 = D_00873168->a8;
        D_0087316C->a14 = D_00873168->a14;
        if (D_0087316C->p1C) *D_0087316C->p1C = *D_00873168->p1C;
    }
}
