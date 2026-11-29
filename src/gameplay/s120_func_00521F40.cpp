#include "common.h"
struct V { f32 x, y, z, w; };
struct S { char pad[0x14]; f32 a, b, c; f32 d, e, f; int g; };
extern "C" void func_00517F30(V*, V*);
extern "C" void func_00517DF0(V*, void*, V*);
extern "C" void func_00522250(void*, void*, V*, V*, V*);
extern "C" void func_00521F40(void* d, S* s) {
    V v50;
    V v40;
    V v30;
    v50.x = s->a - s->d;
    v50.y = s->b - s->e;
    v50.z = s->c - s->f;
    func_00517F30(&v50, &v50);
    func_00517DF0(&v40, &s->g, &v50);
    func_00517F30(&v40, &v40);
    func_00517DF0(&v30, &v50, &v40);
    func_00522250(d, &s->a, &v40, &v30, &v50);
}
