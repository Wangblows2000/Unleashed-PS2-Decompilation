#include "common.h"
extern "C" void func_001FA490(void* out, const void* in);
struct M929520 {
    f32 m[16];
    M929520() {}
    M929520(const M929520& o) { func_001FA490(this, &o); }
};
struct O929520 {
    u8 pad0[0x4D0];
    M929520 unk4D0;
    u8 pad510[0x99C - 0x510];
    s32 unk99C;
    u8 pad9A0[0x9D4 - 0x9A0];
    s32 unk9D4;
    f32 unk9D8;
    s32 unk9DC;
    u8 pad9E0[4];
    f32 unk9E4;
    f32 unk9E8;
};
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" u8 D_00948170[];
extern "C" u8 D_00948A80[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void func_001FA0D0(M929520* m, f32 x, f32 y, f32 z);
extern "C" s32 func_002AF780(void* inst, s32 id, M929520* m, O929520* o, s32 f);
extern "C" void func_002AFBD0(void* inst, s32 id);
static inline void* Inst() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948A80);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void func_00929520(O929520* self, s32 flag) {
    if (!self->unk99C) {
        flag = 0;
    }
    if (flag) {
        M929520 m(self->unk4D0);
        func_001FA0D0(&m, 0.0f, 0.0f, 0.0f);
        self->unk9DC = func_002AF780(Inst(), 0x6A, &m, self, 0);
        self->unk9D8 = self->unk9E4;
    } else {
        if (self->unk9DC) {
            func_002AFBD0(Inst(), self->unk9DC);
            self->unk9DC = 0;
        }
        self->unk9D8 = self->unk9E8;
    }
    self->unk9D4 = flag;
}
