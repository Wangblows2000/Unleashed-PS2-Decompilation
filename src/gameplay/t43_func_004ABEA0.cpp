#include "common.h"
struct V3 { f32 x, y, z; };
struct W { V3 v; };
class UnkVirt_004ABEA0 { public: char pad[0x10]; virtual void v0(); virtual void v1(); virtual s32 v2(); };
struct S { char pad[0x188]; u8 b188; char pad2[0x590 - 0x189]; UnkVirt_004ABEA0* o; char pad3[4]; W w; };
extern "C" W D_00766DD0;
extern "C" void func_004ABEA0(S* self) {
    if (self->o->v2()) {
        self->b188 = 1;
        self->w = D_00766DD0;
    }
}
