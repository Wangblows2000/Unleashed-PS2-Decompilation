#include "common.h"
struct V3 { f32 x, y, z; };
struct M { f32 m[4][4]; };
struct D { s32 a; s32 b; f32 f8, fC, f10, f14, f18, f1C; V3 v20; V3 v2C; };
struct Src { s32 a; s32 b; f32 f8, fC, f10, f14, f18, f1C; V3 v20; V3 v2C; };
struct Q { s32 type; Src* src; };
extern "C" void func_005220B0(M* m, Src* s);
extern "C" void func_00518450(M* d, M* s);
extern "C" void func_005180C0(V3* d, M* m, V3* s);
extern "C" void func_00518040(V3* d, M* m, V3* s);
extern "C" void func_00521E60(M* m, Src* s);
extern "C" void func_00517F30(V3* d, V3* s);
extern "C" void func_00518000(V3* d, V3* a, void* b);
extern "C" void func_005334D0(D* d, Q* q) {
    Src* s = q->src;
    d->a = s->a;
    d->b = s->b;
    d->f8 = s->f8;
    d->fC = s->fC;
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1C = s->f1C;
    switch (q->type) {
    case 0xC3F: {
        M m;
        func_005220B0(&m, s);
        func_00518450(&m, &m);
        d->v2C.x = 0.0f;
        d->v2C.y = 1.0f;
        d->v2C.z = 0.0f;
        func_005180C0(&d->v2C, &m, &d->v2C);
        d->v20.x = 0.0f;
        d->v20.y = 0.0f;
        d->v20.z = -1.0f;
        func_00518040(&d->v20, &m, &d->v20);
        break;
    }
    case 0xFF: {
        M m;
        Src* p = q->src;
        d->v20.x = p->v20.x;
        d->v20.y = p->v20.y;
        d->v20.z = p->v20.z;
        func_00521E60(&m, p);
        d->v2C.x = m.m[0][1];
        d->v2C.y = m.m[1][1];
        d->v2C.z = m.m[2][1];
        func_00517F30(&d->v2C, &d->v2C);
        break;
    }
    case 0x17F: {
        Src* p = q->src;
        d->v20.x = p->v20.x;
        d->v20.y = p->v20.y;
        d->v20.z = p->v20.z;
        d->v2C.x = p->v2C.x;
        d->v2C.y = p->v2C.y;
        d->v2C.z = p->v2C.z;
        break;
    }
    case 0x27F: {
        Src* p = q->src;
        d->v20.x = p->v20.x;
        d->v20.y = p->v20.y;
        d->v20.z = p->v20.z;
        func_00518000(&d->v2C, &p->v2C, &p->f14);
        func_00517F30(&d->v2C, &d->v2C);
        break;
    }
    }
}
