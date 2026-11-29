#include "common.h"
struct V { f32 x, y, z, w; };
struct S { char pad[0x14]; f32 a, b, c; f32 d, e, f; int g; };
extern "C" void func_00517F30(V*, V*);
extern "C" void func_00517DF0(V*, V*, V*);
extern "C" void func_00518000(V*, void*, void*);
extern "C" void func_00522250(void*, void*, V*, V*, V*);
extern "C" void func_00521FF0(void* d, S* s) {
    V v60;
    V v50;
    V v40;
    V v30;
    v60.x = s->a - s->d;
    v60.y = s->b - s->e;
    v60.z = s->c - s->f;
    func_00517F30(&v60, &v60);
    func_00518000(&v30, &s->g, &s->a);
    func_00517DF0(&v50, &v30, &v60);
    func_00517F30(&v50, &v50);
    func_00517DF0(&v40, &v60, &v50);
    func_00522250(d, &s->a, &v50, &v40, &v60);
}
