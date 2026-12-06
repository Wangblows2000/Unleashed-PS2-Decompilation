#include "common.h"
struct Obj { u8 pad[4]; u16 h; u8 pad2[10]; f32 f10; };
struct V4 { f32 a, b, c, d; };
extern void* D_00872F58;
extern "C" Obj* func_00552A30(void* g, int a, int b);
extern "C" Obj* hkpCylinderShape_Construct(Obj* p, V4* a, V4* b, f32 x, f32 y);
extern f32 D_008711E0;
extern f32 D_00870740;
extern "C" void func_0023A8E0(Obj** out, f32 a, f32 b) {
    Obj* p = func_00552A30(D_00872F58, 0x60, 0x26);
    Obj* q = p;
    p->h = 0x60;
    if (p) {
        V4 s; V4 t;
        s.a = 0; s.b = b / 2.0f; s.c = 0; s.d = 0;
        t.a = 0; t.b = -b / 2.0f; t.c = 0; t.d = 0;
        q = hkpCylinderShape_Construct(p, &t, &s, a, D_008711E0);
    }
    f32 g = D_00870740;
    *out = q;
    q->f10 = g;
}
