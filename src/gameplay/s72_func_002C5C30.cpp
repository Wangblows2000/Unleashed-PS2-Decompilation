#include "common.h"
struct Sg { u8 b0; char p[3]; int f4; };
extern Sg* D_00873264;
extern s8 D_00872C2C;
extern char D_00874A00[];
extern char D_00885A70[];
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" int func_002C4CE0(int, int, int, int, f32, int, int, int, int, int);
static inline Sg* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00885A70);
            D_00872C2C = 1;
        }
        D_00873264 = (Sg*)D_00874A00;
    }
    return D_00873264;
}
extern "C" int func_002C5C30(int a, int b, int c, int d) {
    if (!a) return -1;
    Sg* s = inst();
    if (s) {
        if (s->b0) {
            if (s->f4) return func_002C4CE0(s->f4, a, -1, b, 0.0f, 0x64, 0, 0, c, d);
        }
    }
    return -1;
}
