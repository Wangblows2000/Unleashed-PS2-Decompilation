#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
class UnkVirt_00450FB0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f);
};
struct S45 { void* vt; void* m4; };
extern void* D_00872CC0;
extern s8 D_00872C34;
extern void* D_00872C64;
extern s8 D_00872C54;
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00874C40[];
extern u8 D_008771D0[];
extern u8 D_00877120[];
extern u8 D_00897C70[];
extern u8 D_00897C80[];
extern u8 D_00897C90[];
extern "C" u8 D_008599A0[];
extern "C" {
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 n);
void func_000E1D60(void* p);
void func_000D2F60(void* p);
void func_000D2F90(void* p, s32 n);
void func_000D3100(void* p);
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 n);
void func_000E5460(void* p);
void func_000E53B0(void* p);
void func_000D9040(void* p);
void func_004513C0(void* p, s32 n);
void func_000D85F0(void* p, s32 n);
void func_000D6BF0(void* p);
}
static inline void* inst1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_00897C70);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline void* inst2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_00897C80);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline void* inst3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00897C90);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" S45* func_00450FB0(S45* self, s16 flag) {
    if (self) {
        self->vt = D_008599A0;
        ((UnkVirt_00450FB0*)inst3())->v3(1.0f);
        func_000E5460(inst3());
        func_000E53B0(inst3());
        func_000D3100(inst2());
        func_000E1D60(inst1());
        func_000D9040(self);
        func_004513C0(self->m4, 1);
        func_000D85F0(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
