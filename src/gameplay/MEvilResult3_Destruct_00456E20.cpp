#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
class VA { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct M { u8 b0; u8 p[3]; s32 w4; };
extern VA* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00897CE0[];
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00897CD0[];
extern M* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00897CF0[];
extern "C" u8 D_008599F0[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90(void*, s32);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" s32 func_002C5000(s32, s32, s32, s32);
extern "C" void func_000E5460(VA*);
extern "C" void func_000E53B0(VA*);
extern "C" void func_000D3100(void*);
extern "C" void func_000D9040(void*);
extern "C" void func_00457280(void*, s32);
extern "C" void NNTexList_Destruct(void*, s32);
extern "C" void func_000D85F0(void*, s32);
extern "C" void func_000D6BF0(void*);
static inline VA* getA() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00897CE0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (VA*)D_00877120;
    }
    return D_00872CD8;
}
static inline void* getB() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_00897CD0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline M* getMgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            __register_global_object(D_00874A00, (void*)func_002C2570, D_00897CF0);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    return D_00873264;
}
struct S { void* vp; char pad4[0x6C - 4]; s32 h6C; s32 h70; char pad74[0x98 - 0x74]; char m98[0x108 - 0x98]; void* p108; };
extern "C" S* MEvilResult3_Destruct(S* self, s16 flag) {
    if (self) {
        self->vp = D_008599F0;
        getA()->v3(1.0f);
        func_000E5460(getA());
        func_000E53B0(getA());
        func_000D3100(getB());
        func_000D9040(self);
        s32 h = self->h6C;
        if (h >= 0) {
            M* m = getMgr();
            if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, h, -1, -1);
            self->h6C = -1;
        }
        h = self->h70;
        if (h >= 0) {
            M* m = getMgr();
            if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, h, -1, -1);
            self->h70 = -1;
        }
        func_00457280(self->p108, 1);
        NNTexList_Destruct(self->m98, -1);
        func_000D85F0(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* MEvilResult3_Destruct was func_00456E20 (address 0x00456E20); evidence: analysis/naming/names.csv */
