#include "common.h"
struct G { f32 v; s32 w; };
struct R { char b[0x40]; };
extern G D_00872CD0;
extern s8 D_00872CCC;
extern G* D_00872CC8;
extern "C" char D_00881430[];
extern "C" void func_000E3AF0(G* g);
extern "C" void func_000E3860();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" R func_00521160(int id, f32 a, f32 b, f32 c);
extern "C" void func_00521B10(R* r, int n);
extern "C" void func_005290F0(f32 a, f32 b);
struct O { char pad[0x9C]; s32 id; f32 a, b, c; };
extern "C" void func_0029DF20(O* self) {
    if (!D_00872CC8) {
        if (!D_00872CCC) {
            func_000E3AF0(&D_00872CD0);
            func_00539F80(&D_00872CD0, func_000E3860, D_00881430);
            D_00872CCC = 1;
        }
        D_00872CC8 = &D_00872CD0;
    }
    self->a = D_00872CC8->v;
    self->id = 0x2AAA;
    self->b = 1.0f;
    self->c = 100.0f;
    func_00521B10(&func_00521160(self->id, self->a, self->b, self->c), 0);
    func_005290F0(self->b, self->c);
}
