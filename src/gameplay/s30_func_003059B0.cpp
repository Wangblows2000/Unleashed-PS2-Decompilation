#include "common.h"
extern "C" f32 func_00317400(void*);
extern "C" f32 func_00317410(void*);
extern "C" f32 func_00317420(void*);
extern "C" f32 func_0029DDC0(void*, void*, void*, int, int);
extern "C" void CVectorSq_Construct3(void*, f32, f32, f32);
struct V3 { f32 x, y, z; };
struct V2 { f32 x, y; };
struct A { char pad[0xDC]; void* h; };
struct B { A* a; };
struct C { B* b; };
extern "C" void func_003059B0(void* self, C* c, void* v) {
    V2 out;
    V3 in;
    in.x = func_00317400(v);
    in.y = func_00317410(v);
    in.z = func_00317420(v);
    f32 r = func_0029DDC0(c->b->a->h, &out, &in, 0x200, 0x1C0);
    CVectorSq_Construct3(self, out.x, out.y, r);
}
