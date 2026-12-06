/*
 * CSonicBossBattery_vfunc03 -- SLUS_218.46, 0x0048C130, 88 bytes. Names are placeholders.
 * Calls func_00048CA20(f) then virtual slot 11 (offset 0x34) on the object at self+0x60 with f / 2.0f.
 * TENTATIVE: vtable identity (unseen, so neutral name), parameter meanings.
 */
#include "common.h"
extern "C" void func_0048CA20(f32 f);
class UnkVirt_0048C130 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(f32 f);
};
struct H17Obj0C130 { char pad[0x60]; UnkVirt_0048C130 obj; };
extern "C" void CSonicBossBattery_vfunc03(H17Obj0C130* self, f32 f) {
    func_0048CA20(f);
    self->obj.v11(f / 2.0f);
}
/* CSonicBossBattery_vfunc03 was func_0048C130 (address 0x0048C130); evidence: analysis/naming/names.csv */
