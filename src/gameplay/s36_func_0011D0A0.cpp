#include "common.h"
class RC36 { public: virtual void v0(); virtual void v1(); s32 rc; };
struct S36A { char pad[0x34]; s32 n; char pad2[0x80-0x38]; s32 h; };
struct Hd36 { s32 flags; RC36* p; };
extern "C" void* func_00157790(S36A*, s32);
extern "C" s32 func_0014E080(void*);
extern "C" RC36* func_0013EB80(s32, s32, s32);
extern "C" void func_001576B0(S36A*, Hd36*);
extern "C" s32 func_0011D0A0(S36A* self) {
    Hd36 h;
    RC36* p = func_0013EB80(self->h, func_0014E080(func_00157790(self, self->n + 1)), -1);
    h.p = p;
    h.flags = 0x08000010;
    if (h.flags & 0x08000000) p->rc++;
    func_001576B0(self, &h);
    if (h.flags & 0x08000000) {
        if (--h.p->rc == 0) h.p->v1();
    }
    return 1;
}
