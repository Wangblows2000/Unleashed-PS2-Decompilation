#include "common.h"
struct V4 { f32 x, y, z, w; };
struct P { char pad[0x10]; f32 f10; char pad1[0xC]; V4 a; V4 b; };
struct S { char pad[0xC98]; P* pC98; };
extern "C" void func_0095F2E0(S* self, s32 mode) {
    P* p = self->pC98;
    if (p) {
        f32 h, h1, z, h2;
        switch (mode) {
        default:
            h = 0.6f; z = 0.0f; h2 = h; h1 = h;
            break;
        case 1:
            h = 0.3f; z = 0.0f; h2 = h; h1 = h;
            break;
        case 2:
            z = 0.0f; h = z; h2 = z; h1 = z;
            break;
        }
        p->a.x = z; p->a.y = h; p->a.z = z; p->a.w = z;
        p->a.w = p->f10;
        p = self->pC98;
        p->b.x = z; p->b.y = h2; p->b.z = z; p->b.w = z;
        p->b.w = p->f10;
        self->pC98->f10 = h1;
    }
}
