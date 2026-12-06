#include "common.h"
struct V { f32 x, y, z, w; };
struct M { char b[0x40]; };
struct S { char pad[0x14]; f32 a, b, c; f32 d, e, f; int g; };
extern "C" void func_00517F30(V*, V*);
extern "C" void func_00517DF0(V*, V*, V*);
extern "C" void func_00522250(void*, void*, V*, V*, V*);
extern "C" void func_00520DD0(M*, int);
extern "C" void Matrix4_Multiply(void*, M*, void*);
extern "C" void func_00521E60(void* d, S* s) {
    V v90;
    V v80;
    V v70;
    M m;
    v70.x = s->a - s->d;
    v70.y = s->b - s->e;
    v70.z = s->c - s->f;
    func_00517F30(&v70, &v70);
    v90.x = v70.z;
    v90.y = 0;
    v90.z = -v70.x;
    func_00517F30(&v90, &v90);
    func_00517DF0(&v80, &v70, &v90);
    func_00522250(d, &s->a, &v90, &v80, &v70);
    func_00520DD0(&m, -s->g);
    Matrix4_Multiply(d, &m, d);
}
