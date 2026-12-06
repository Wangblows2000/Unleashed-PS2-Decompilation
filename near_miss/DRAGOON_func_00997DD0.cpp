// near miss: 56/64 NORMALIZED, runtime fptodp/dpmul/dptofp not in config/symbols.txt (unverified)
#include "common.h"
extern "C" s32 D_00874438;
extern "C" f32 D_008705CC;
extern "C" f32 D_0099BC58[];
class UnkVirt_00997DD0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    char p20[0xE7C - 0x20];
    s32 uE7C;
    f32 uE80;
    s32 uE84;
    f32 uE88;
    f32 uE8C;
    s32 uE90;
};
extern "C" void func_0023B100(UnkVirt_00997DD0* o, s32 a, s32 b, s32 c);
extern "C" void func_00997DD0(UnkVirt_00997DD0* o, f32 dt) {
    if (D_00874438) {
        f32 f = (f32)(0.5 * D_0099BC58[0]) + o->uE80;
        if (f < o->uE8C) {
            o->uE8C = f;
        }
    }
    o->uE8C -= dt;
    if (o->uE90) {
        o->uE88 += D_008705CC;
        if (1.0f <= o->uE88) {
            o->uE88 = 1.0f;
            o->uE90 = 0;
        }
    }
    if (o->uE8C <= 0.0f) {
        func_0023B100(o, 0, o->uE7C, 0);
        o->v38();
    }
}
