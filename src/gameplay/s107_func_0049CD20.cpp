#include "common.h"
struct W19B { u32 d[4]; };
struct Obj { u8 b0; char p[3]; void* p4; u32 pad[6]; };
extern Obj D_00874A00;
extern W19B D_00898260;
extern Obj* D_00873264;
extern s8 D_00872C2C;
extern s32 D_008016E0[];
extern "C" void func_002C2510(Obj*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(Obj* m, void (*d)(), W19B* b);
extern "C" void func_002C5000(void* a, s32 b, s32 c, s32 d);
struct S { char p[0x1458]; s32 i1458; };
extern "C" void func_0049CD20(S* self) {
    s32 s1, s0;
    s0 = self->i1458;
    if (s0 == -1) return;
    if (s0 >= 0) {
        s1 = D_008016E0[0];
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(&D_00874A00);
                func_00539F80(&D_00874A00, func_002C2570, &D_00898260);
                D_00872C2C = 1;
            }
            D_00873264 = &D_00874A00;
        }
        Obj* o = D_00873264;
        if (o) {
            if (o->b0) {
                if (o->p4) func_002C5000(o->p4, s0, s1, -1);
            }
        }
    }
    self->i1458 = -1;
}
