#include "common.h"
class Obj { public: char pad[0x10]; virtual ~Obj(); };
struct S { char p0[0x8]; Obj* o; int f0c; int f10; int f14; char p18[4]; int f1c; char pad[0x694-0x20]; char a[0x2C]; char b[0x800-0x6C0-0x0]; };
struct T { char p0[8]; Obj* o; int f0c; int f10; int f14; char p18[4]; int f1c; char pad[0x694-0x20]; char a; char pad2[0x6C0-0x695]; char b; char pad3[0x7F4-0x6C1]; void* g; };
extern "C" {
void* func_000E7FB0();
int func_000E7FA0(void*);
int func_000E7F90(void*);
void func_002C1300(int);
void func_002C4C20(int);
void func_002C5520(int, int);
int func_0042D1F0();
void func_0042D330(int);
void func_000FD190(void*);
void func_000E8520(void*, int);
void func_000E8400(T* s) {
    if (func_000E7FA0(func_000E7FB0())) func_002C1300(func_000E7FA0(func_000E7FB0()));
    if (func_000E7F90(func_000E7FB0())) { func_002C4C20(func_000E7F90(func_000E7FB0())); func_002C5520(func_000E7F90(func_000E7FB0()), 0); }
    func_0042D330(func_0042D1F0());
    s->f10 = 0; s->f14 = 0; s->f0c = 0;
    func_000FD190(&s->b);
    func_000FD190(&s->a);
    if (s->o) { delete s->o; s->o = 0; }
    if (s->f1c != 0xB) s->f1c = 0xB;
    if (s->g) { func_000E8520(s->g, 1); s->g = 0; }
}
}
