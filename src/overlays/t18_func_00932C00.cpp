#include "common.h"
struct V932C00 { f32 v[3]; };
struct G932C00 { u8 pad0[0x34]; s32 unk34; };
class UnkVirt_00932C00 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31();
    virtual f32 v32();
    virtual f32 v33();
    u8 pad20[0xCC - 0x20];
    f32 unkCC;
    u8 padD0[0x520 - 0xD0];
    u8 unk520[0xB24 - 0x520];
    f32 unkB24;
    f32 unkB28;
    f32 unkB2C;
    f32 unkB30;
};
extern "C" s32 D_008713BC;
extern "C" G932C00* D_00872F48;
extern "C" s32 func_00932D20(UnkVirt_00932C00* self, f32 a, f32 b);
extern "C" void func_00932D10(UnkVirt_00932C00* self);
extern "C" V932C00 func_001F97A0(void* src);
extern "C" s32 func_002C5D30(s32 id, const V932C00* p, s32 a, s32 b, f32 c);
extern "C" void func_00932C00(UnkVirt_00932C00* self, s32 which) {
    s32 r = 0;
    if (which == 0) {
        r = func_00932D20(self, self->unkB24, self->unkB28);
    } else if (which == 1) {
        r = func_00932D20(self, self->unkB2C, self->unkB30);
    }
    if (r) {
        if (D_008713BC && D_00872F48->unk34 == 0) {
            V932C00 p;
            p = func_001F97A0(self->unk520);
            func_002C5D30(0x129AE, &p, 0, 0, 0.0f);
        }
    }
    f32 t = self->v33() - 1.0f;
    f32 c = self->unkCC;
    f32 s = self->v32();
    if (t < s + c) {
        func_00932D10(self);
    }
}
