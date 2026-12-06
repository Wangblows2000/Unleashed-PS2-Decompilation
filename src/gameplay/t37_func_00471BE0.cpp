#include "common.h"
class UnkVirt_00471BE0 {
public:
    char pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); 
    virtual s32 v28();
};
struct Obj { char pad[0x60]; u8 done; };
extern "C" UnkVirt_00471BE0* func_00164070(Obj* self);
extern "C" void GimSonicShrineRobo_SendDamage(UnkVirt_00471BE0* o);
extern "C" void func_00471BE0(Obj* self) {
    UnkVirt_00471BE0* o = func_00164070(self);
    if (o->v28()) {
        if (!self->done) {
            GimSonicShrineRobo_SendDamage(o);
            self->done = 1;
        }
    }
}
