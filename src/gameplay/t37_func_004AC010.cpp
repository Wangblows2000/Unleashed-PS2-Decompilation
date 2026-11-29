#include "common.h"
struct V3 { f32 x, y, z; };
extern "C" const V3 D_00766DF0;
class UnkVirt_004AC010 {
public:
    char pad0[0x10];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual s32 v3();
};
struct Obj { char pad0[0x590]; UnkVirt_004AC010* o; char pad1[4]; V3 v; };
extern "C" void func_004AC010(Obj* self) {
    if (self->o->v3()) {
        self->v = D_00766DF0;
    }
}
