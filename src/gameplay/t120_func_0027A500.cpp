#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
class UnkVirt_0027A500 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f);
};
struct S27 { void* vt; void* m4; };
extern void* D_00872C64;
extern s8 D_00872C54;
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_008771D0[];
extern u8 D_00877120[];
extern u8 D_008812A0[];
extern u8 D_008812B0[];
extern "C" u8 D_00851CF0[];
extern "C" {
void func_000D2F60(void* p);
void func_000D2F90(void* p, s32 n);
void func_000D3100(void* p);
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 n);
void func_000E5460(void* p);
void func_000E53B0(void* p);
void func_000D9040(void* p);
void func_0027A2E0(void* p, s32 n);
void func_0027A340(void* p, s32 n);
void func_0027A3B0(void* p, s32 n);
void func_0027A420(void* p, s32 n);
void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void* p, s32 n);
void func_00222E30(void* p, s32 n);
void FadeAdaptor_Destruct(void* p, s32 n);
void func_000D85F0(void* p, s32 n);
void func_000D6BF0(void* p);
}
static inline void* inst2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_008812A0);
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
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_008812B0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" S27* func_0027A500(S27* self, s16 flag) {
    if (self) {
        self->vt = D_00851CF0;
        ((UnkVirt_0027A500*)inst3())->v3(1.0f);
        func_000E5460(inst3());
        func_000E53B0(inst3());
        func_000D3100(inst2());
        func_000D9040(self);
        char* m = (char*)self->m4;
        if (m) {
            func_0027A2E0(m + 0x84, -1);
            func_0027A340(m + 0x6C, -1);
            func_0027A3B0(m + 0x58, -1);
            func_0027A420(m + 0x44, -1);
            CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(m + 0x28, -1);
            func_00222E30(m + 0x18, -1);
            FadeAdaptor_Destruct(m + 0x4, -1);
            func_000D6BF0(m);
        }
        func_000D85F0(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
