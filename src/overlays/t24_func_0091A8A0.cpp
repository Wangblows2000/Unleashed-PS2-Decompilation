#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M91A8A0 {
    f32 m[16];
    M91A8A0(const M91A8A0& o) { func_001FA490(this, &o); }
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948970[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M91A8A0* m, s32 b, s32 c);
void func_002AFA30(void* mgr, s32 id, M91A8A0* m);
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948970);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct O91A8A0 {
    u8 pad0[0x4D0];
    M91A8A0 unk4D0;
    u8 pad510[0x610 - 0x510];
    s32 unk610;
    f32 unk614;
    s32 unk618;
    s32 unk61C;
    s32 unk620;
    u8 pad624[0x694 - 0x624];
    u32 unk694;
    f32 unk698;
    u8 pad69C[0x6A4 - 0x69C];
    s32 unk6A4;
};
extern "C" void func_0091AFA0(O91A8A0* self);
extern "C" void func_0091A250(O91A8A0* self);
extern "C" void func_00279180(O91A8A0* self);
extern "C" void func_001FA090(M91A8A0* m, f32 x, f32 y, f32 z);
extern "C" void func_0091A560(O91A8A0* self);
extern "C" void func_002784C0(O91A8A0* self);
extern "C" void func_0023B040(O91A8A0* self, s32 a, M91A8A0* m);
extern "C" void func_0091A8A0(O91A8A0* self) {
    if (self->unk618) return;
    func_0091AFA0(self);
    func_0091A250(self);
    func_00279180(self);
    M91A8A0 m(self->unk4D0);
    func_001FA090(&m, self->unk614, self->unk614, self->unk614);
    if (self->unk6A4 >= 0) {
        func_002AFA30(GetMgr2(), self->unk6A4, &m);
    } else {
        self->unk6A4 = func_002AF780(GetMgr2(), 0x65, &m, 0, 0);
    }
    func_0091A560(self);
    func_002784C0(self);
    s32 x = self->unk620;
    if (x >= 0) {
        func_0023B040(self, x, &self->unk4D0);
    } else if (self->unk694 >= 8) {
        if (self->unk61C) {
            self->unk698 = 0.3f;
            self->unk610 = 0x10;
        }
        self->unk61C = 0;
    }
}
