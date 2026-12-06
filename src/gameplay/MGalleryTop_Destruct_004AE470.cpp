#include "common.h"
class UnkVirt_004AE470 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(f32 k);
};
extern "C" {
extern void* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00898410[];
extern UnkVirt_004AE470* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00898430[];
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00898420[];
extern u8 D_0085BCE0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_000D2F60(void* p);
void func_000D2F90(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C1850(void* p);
void func_002C07B0(void* p);
void func_004B94B0(void* p);
void func_004B0850(void* p);
void func_004AFE50(void* p);
void func_004BD110(void* p);
void func_000FC870();
void func_000E5460(void* p);
void func_000E53B0(void* p);
void func_000D3100(void* p);
void func_000D9040(void* p);
void func_004BCF80(void* p, s32 f);
void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void* p, s32 f);
void func_000FD0C0(void* p, s32 f);
void func_00222E30(void* p, s32 f);
void CsdCursor_Destruct(void* p, s32 f);
void func_0031B510(void* p, s32 f);
void func_000E2C20(void* p, s32 f);
void func_000D6BF0(void* p);
void func_000D6500(s32 n);
void func_000D85F0(void* p, s32 f);
}
static inline void* MgrA() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898410);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
static inline UnkVirt_004AE470* MgrB() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00898430);
            D_00872C48 = 1;
        }
        D_00872CD8 = (UnkVirt_004AE470*)D_00877120;
    }
    return D_00872CD8;
}
static inline void* MgrC() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00898420);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
extern "C" void* MGalleryTop_Destruct(char* self, s16 flag) {
    if (self) {
        *(void**)self = D_0085BCE0;
        if (*(void**)((char*)MgrA() + 8)) {
            func_002C1850(*(void**)((char*)MgrA() + 8));
            func_002C07B0(*(void**)((char*)MgrA() + 8));
        }
        func_004B94B0(*(void**)(self + 4));
        func_004B0850(*(void**)(self + 4));
        func_004AFE50(*(void**)(self + 4));
        func_004BD110(*(char**)(self + 4) + 0x2FC);
        func_000FC870();
        **(s32**)(self + 4) = 0;
        MgrB()->v3(1.0f);
        func_000E5460(MgrB());
        func_000E53B0(MgrB());
        func_000D3100(MgrC());
        func_000D9040(self);
        char* p = *(char**)(self + 4);
        if (p) {
            func_004BCF80(p + 0x2FC, -1);
            CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(p + 0x2E4, -1);
            func_000FD0C0(p + 0x2B8, -1);
            func_000FD0C0(p + 0x288, -1);
            func_000FD0C0(p + 0x258, -1);
            CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(p + 0x240, -1);
            func_000FD0C0(p + 0x214, -1);
            if (p + 0x210) CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(*(void**)(p + 0x210), 1);
            func_000FD0C0(p + 0x1E4, -1);
            CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(p + 0x1CC, -1);
            func_000FD0C0(p + 0x1A0, -1);
            func_00222E30(p + 0x18C, -1);
            func_00222E30(p + 0x17C, -1);
            CsdCursor_Destruct(p + 0x12C, -1);
            func_0031B510(p + 0x128, -1);
            func_000E2C20(p + 4, -1);
            func_000D6BF0(p);
        }
        func_000D6500(8);
        func_000D6500(7);
        func_000D85F0(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* MGalleryTop_Destruct was func_004AE470 (address 0x004AE470); evidence: analysis/naming/names.csv */
