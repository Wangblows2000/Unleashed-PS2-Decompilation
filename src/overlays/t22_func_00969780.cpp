#include "common.h"
struct V4 { f32 x, y, z, w; };
struct P { char pad[0x10]; f32 f10; char pad1[0xC]; V4 a; V4 b; };
struct S { char pad[0xC48]; P* pC48; };
extern "C" void func_00969780(S* self, s32 mode) {
    P* p = self->pC48;
    if (p) {
        f32 h, h1, z, h2;
        switch (mode) {
        default:
            h = -0.1f; h2 = 0.2f; h1 = 0.35f; z = 0.0f;
            break;
        case 1:
            h = -0.1f; h2 = 0.1f; h1 = 0.3f; z = 0.0f;
            break;
        case 2:
            h2 = 0.2f; h1 = 0.25f; z = 0.0f; h = z;
            break;
        case 3:
            z = 0.0f; h = z; h2 = z; h1 = z;
            break;
        }
        p->a.x = z; p->a.y = h; p->a.z = z; p->a.w = z;
        p->a.w = p->f10;
        p = self->pC48;
        p->b.x = z; p->b.y = h2; p->b.z = z; p->b.w = z;
        p->b.w = p->f10;
        self->pC48->f10 = h1;
    }
}
