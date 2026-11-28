/* w22: ENM_DAY 0x008F3330. Two one-shot flags at +0xC1C/+0xc20 set when a float threshold is reached by vslot32() (vptr +0x1C); roles TENTATIVE. */
#include "common.h"
struct W22Base { u8 unk0[0x1C]; };
struct W22V : W22Base {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31();
    virtual f32 unk_v32();
    u8 unk20[0xC1C - 0x20];
    u32 unkA;
    u32 unkB;
};
extern "C" s32 func_008F3330(W22V* self, f32 a, f32 b) {
    f32 x = self->unk_v32();
    if (a <= x) {
        if (!self->unkA) {
            self->unkA = 1;
            return 1;
        }
    }
    if (b <= x) {
        if (!self->unkB) {
            self->unkB = 1;
            return 1;
        }
    }
    return 0;
}
