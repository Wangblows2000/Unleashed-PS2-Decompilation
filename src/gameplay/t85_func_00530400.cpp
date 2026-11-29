#include "common.h"
// Evaluates one animation channel by type (TENTATIVE): dispatches on (b->+4 & 0xE77) to an evaluator
// writing to c->+0x1C, then scales the result to 0..128 and updates flag 0x40 of c->+0x44.
struct C530 { char pad0[0x1C]; f32 v; char pad20[0x20]; u32 f40; u32 f44; };
struct A530 { char pad0[4]; C530* c; };
struct B530 { char pad0[4]; u32 type; char pad8[0x14]; void* p1C; char pad20[4]; void* p24; };
extern "C" void func_0051A7E0(void* a, void* b, f32* o);
extern "C" void func_0051A4F0(void* a, void* b, f32* o);
extern "C" void func_0051B010(void* a, void* b, f32* o);
extern "C" void func_0051C500(void* a, void* b, f32* o);
extern "C" void func_00530400(A530* self, B530* b) {
    C530* c = self->c;
    void* p = b->p1C;
    void* q = b->p24;
    c->f40 |= 0x40000000;
    switch (b->type & 0xE77) {
    case 1:
        break;
    case 2:
        func_0051A7E0(q, p, &c->v);
        break;
    case 4:
        func_0051A4F0(q, p, &c->v);
        break;
    case 0x10:
        func_0051B010(q, p, &c->v);
        break;
    case 0x20:
        func_0051C500(q, p, &c->v);
        break;
    }
    f32 k;
    if (c->v < 0.0f) k = 0.0f; else k = 128.0f;
    c->v = c->v * k;
    if (c->v != 128.0f) c->f44 |= 0x40;
    else c->f44 &= ~0x40;
}
