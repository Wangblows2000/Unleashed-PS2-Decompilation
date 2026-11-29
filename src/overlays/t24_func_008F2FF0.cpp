#include "common.h"
struct V8F2FF0 { f32 v[3]; };
struct W8F2FF0 { V8F2FF0 v; W8F2FF0(const V8F2FF0& a) : v(a) {} };
struct G8F2FF0 { u8 pad[0x34]; s32 unk34; };
class UnkVirt_008F2FF0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
    virtual f32 v33();
    u8 pad20[0xCC - 0x20];
    f32 unkCC;
    u8 padD0[0x520 - 0xD0];
    u8 unk520[0x10];
};
extern "C" s32 D_008713BC;
extern "C" G8F2FF0* D_00872F48;
extern "C" s32 func_008F3330(UnkVirt_008F2FF0* self);
extern "C" void func_008F3320(UnkVirt_008F2FF0* self);
extern "C" V8F2FF0 func_001F97A0(void* a);
extern "C" s32 func_002C5D30(s32 id, W8F2FF0 p, s32 a, s32 b, f32 f);
extern "C" void func_008F2FF0(UnkVirt_008F2FF0* self, s32 arg) {
    if (func_008F3330(self)) {
        V8F2FF0 pos = func_001F97A0(self->unk520);
        switch (arg) {
        case 0:
            if (D_008713BC && !D_00872F48->unk34) func_002C5D30(0x129AE, func_001F97A0(self->unk520), 0, 0, 0.0f);
            break;
        case 1:
            if (D_008713BC && !D_00872F48->unk34) func_002C5D30(0x629AE, func_001F97A0(self->unk520), 0, 0, 0.0f);
            break;
        case 2:
            if (D_008713BC && !D_00872F48->unk34) func_002C5D30(0x129AE, func_001F97A0(self->unk520), 0, 0, 0.0f);
            break;
        }
    }
    f32 a = self->v33() - 1.0f;
    f32 c = self->unkCC;
    f32 b = self->v32();
    if (a < b + c) func_008F3320(self);
}
