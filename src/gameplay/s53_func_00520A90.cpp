#include "common.h"
extern "C" void func_00536370(f32, f32, f32, f32);
extern f32 D_0089C688[6];
extern int D_0089C69C[3];
extern "C" void func_00520A90(int a) {
    if (a) {
        func_00536370(1.0f, 1.0f, 1.0f, 1.0f);
        a = 1;
    } else {
        func_00536370(D_0089C688[0], D_0089C688[1], D_0089C688[2], D_0089C688[3]);
        a = 1;
    }
    D_0089C69C[0] = a;
}
