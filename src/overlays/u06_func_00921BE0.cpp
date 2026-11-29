#include "common.h"
struct V4 { f32 x, y, z, w; V4() {} V4(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0.0f) {} };
struct T { char pad[0x10]; f32 w; char pad2[0xC]; V4 a; V4 b; };
struct S { char pad[0xA38]; T* t; };
extern "C" void func_00921BE0(S* p, s32 m) {
    T* t = p->t;
    if (t != 0) {
        V4 a, b;
        f32 w;
        switch (m) {
        default:
            a = V4(0.0f, 0.7f, 0.0f);
            b = V4(0.0f, 1.3f, 0.0f);
            w = 0.6f;
            break;
        case 1:
            a = V4(0.0f, 0.7f, 0.0f);
            b = V4(0.0f, 1.3f, 0.0f);
            w = 0.3f;
            break;
        case 2:
            a = V4(0.0f, 0.7f, 0.0f);
            b = V4(0.0f, 0.9f, 0.0f);
            w = 0.6f;
            break;
        case 3:
            a = V4(0.0f, 0.7f, 0.0f);
            b = V4(0.0f, 1.4f, 0.0f);
            w = 0.8f;
            break;
        }
        t->a = a;
        t->a.w = t->w;
        t = p->t;
        t->b = b;
        t->b.w = t->w;
        p->t->w = w;
    }
}
