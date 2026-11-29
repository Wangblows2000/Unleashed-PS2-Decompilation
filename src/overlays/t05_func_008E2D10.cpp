#include "common.h"
struct CD_008D3660 {
    u8 b[0x10];
    ~CD_008D3660();
};
struct CC_008D36D0 {
    CD_008D3660 m;
    CC_008D36D0(void* src);
};
class UnkVirt_008E2D10 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual s32 v29();
    u8 pad20[0x9C8 - 0x20];
    f32 unk9C8;
    u8 pad9CC[0x9DC - 0x9CC];
    s32 unk9DC;
    u8 pad9E0[0xA24 - 0x9E0];
    u8 unkA24[0xA88 - 0xA24];
    s32 unkA88;
    s32 unkA8C;
    u8 padA90[0xAA0 - 0xA90];
    f32 unkAA0;
};
extern "C" s32 D_0093DE80[];
extern "C" s32 D_0093DE60[];
extern "C" void* func_00164120(void* p);
extern "C" s32 func_008D33A0(CC_008D36D0* s, s32 v);
extern "C" s32 func_00278A50(UnkVirt_008E2D10* self);
extern "C" f32 func_001EC4E0(f32 dt);
extern "C" s32 func_008E2D10(UnkVirt_008E2D10* self, f32 dt) {
    CC_008D36D0 s(func_00164120(self->unkA24));
    if (self->unkA88 == 0) {
        return 0;
    }
    if (!func_008D33A0(&s, D_0093DE80[0]) || !func_008D33A0(&s, D_0093DE60[0]) || !(u8)func_00278A50(self)) {
        return 0;
    }
    if (self->unk9DC != 0 && self->unkA8C == 0) {
        return 0;
    }
    f32 t = self->unk9C8;
    if (t == 0.0f) {
        return 0;
    }
    self->unkAA0 += func_001EC4E0(dt);
    if (self->unkAA0 < t) {
        return 0;
    }
    return self->v29();
}
