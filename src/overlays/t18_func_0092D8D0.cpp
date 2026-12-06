#include "common.h"
class UnkVirt_0092D8D0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 t);
    u8 pad20[0x9D8 - 0x20];
    s32 unk9D8;
    u8 pad9DC[0xA8C - 0x9DC];
    s32 unkA8C;
};
extern "C" UnkVirt_0092D8D0* func_00164070(void* self);
extern "C" void EnmEggShackle_CStateStandby_vfunc04_ENM_DAY(void* self) {
    UnkVirt_0092D8D0* o = func_00164070(self);
    if (o->unk9D8 != 3) {
        o->v26(1, 1, 0, 0.2f);
    } else if (o->unk9D8 == 3) {
        o->v26(0, 1, 0, 0.2f);
        o->unkA8C = 0;
    }
}
