#include "common.h"
extern "C" void func_001FA490(void* out, const void* in);
struct M929370 {
    f32 m[16];
    M929370() {}
    M929370(const M929370& o) { func_001FA490(this, &o); }
};
struct O929370 {
    u8 pad0[0x4D0];
    M929370 unk4D0;
    u8 pad510[0x9A0 - 0x510];
    s32 unk9A0;
    u8 pad9A4[0x9D4 - 0x9A4];
    s32 unk9D4;
    f32 unk9D8;
    s32 unk9DC;
};
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" u8 D_00948170[];
extern "C" u8 D_00948A80[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 f);
extern "C" void func_00539F80(void* o, void* d, void* m);
extern "C" void func_002AFA30(void* inst, s32 id, M929370* m);
extern "C" f32 func_001EC4E0(void);
extern "C" void func_00929520(O929370* self, u8 f);
extern "C" void func_0090E200(O929370* self, f32 dt);
extern "C" void func_00929680(O929370* self, s32 a);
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
extern "C" void func_00929370(O929370* self, f32 dt) {
    if (self->unk9A0) {
        self->unk9D8 -= func_001EC4E0();
        if (self->unk9D8 < 0.0f) {
            u8 b = (self->unk9D4 != 0) ^ 1;
            func_00929520(self, b);
        }
    }
    func_0090E200(self, dt);
    if (self->unk9DC) {
        M929370 m(self->unk4D0);
        func_002AFA30(Inst(), self->unk9DC, &m);
        if (!self->unk9A0) {
            func_00929520(self, 0);
        }
    }
    func_00929680(self, self->unk9D4);
}
