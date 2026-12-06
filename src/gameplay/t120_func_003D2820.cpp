#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* __construct_array(void* p, void* ctor, void* dtor, unsigned int size, unsigned int n);
struct CO_000FE1A0_000FD0C0 { char pad[0x30]; CO_000FE1A0_000FD0C0(void* p); ~CO_000FE1A0_000FD0C0(); };
struct Ent { char pad[0x14]; s32 m14; };
struct S3D2 { s32 m0; u16 h4; char pad[0x16]; void* m1C; char pad2[0x28]; void* m48; char pad3[4]; u8 m50[0x3A00]; u8 m3A50[0x18]; u32 m3A68; char pad4[0x10]; u8 m3A7C[0x2C]; u8 m3AA8[0x18]; u8 b3AC0; };
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00891350[];
extern void* D_00872D88;
extern s8 D_00872D50;
extern u8 D_0087C7C0[];
extern u8 D_00891360[];
extern s32 D_00871EB4;
extern void* D_00872CE8;
extern S3D2* D_00873540;
extern "C" u8 D_00857070[];
extern "C" u8 D_008570A0[];
extern "C" f32 D_00891300[];
extern "C" {
void TMainTask_Construct(void* p);
void func_000E4CE0(void* p, s32 n);
void* func_000E5540(void* p, s32 n);
void func_0023ABD0(S3D2* s, void* p);
void func_003D3D10(void* p);
void func_003D3DB0(void* p, s32 n);
void func_000FD090(void* p);
void func_000D2930(void* p);
void func_000DA100(void* p);
void func_00109CD0(void* p);
void func_00109D60(void* p, s32 n);
void func_00109F00(void* p, s32 n, void* q);
void* func_000EFEF0(void* p);
Ent* func_000FDA10(void* p, s32 i);
void func_000FE160(void* p, void* q);
void func_000DA1A0(void* p, s32 n);
void func_000DA6D0(void* p, s32 a, s32 b, s32 i);
void func_000DA330(void* p, s32 i, s32 v, s32 n);
void func_000DAC00(void* p);
}
static inline void* inst3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)func_000E4CE0, D_00891350);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
static inline void* inst4() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            func_00109CD0(D_0087C7C0);
            __register_global_object(D_0087C7C0, (void*)func_00109D60, D_00891360);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
extern "C" S3D2* func_003D2820(S3D2* s) {
    func_0023ABD0(s, func_000E5540(inst3(), 0xC));
    s->m1C = D_00857070;
    s->m48 = D_008570A0;
    __construct_array(s->m50, (void*)func_003D3D10, (void*)func_003D3DB0, 0x1D0, 0x20);
    func_000FD090(s->m3A50);
    func_000D2930(s->m3A7C);
    func_000DA100(s->m3AA8);
    s->b3AC0 = 0;
    s->m0 = D_00871EB4;
    char* p = (char*)s;
    if (s) p = (char*)s + 0x20;
    func_00109F00(inst4(), 1, p);
    D_00873540 = s;
    if (D_00872CE8) {
        CO_000FE1A0_000FD0C0 loc(func_000EFEF0(D_00872CE8));
        func_000FE160(s->m3A50, func_000FDA10(&loc, 7));
        if (s->m3A68 < 0x20) {
            s->h4 |= 1;
        } else {
            func_000DA1A0(s->m3AA8, 2);
            for (s32 i = 0; i < 2; i++) {
                s32 v = func_000FDA10(s->m3A50, i)->m14;
                func_000DA6D0(s->m3AA8, 0, 0, i);
                func_000DA330(s->m3AA8, i, v, 0);
            }
            func_000DAC00(s->m3AA8);
        }
    }
    for (s32 j = 0; j < 16; j++) D_00891300[j] = 0.999f - 0.0038f * (f32)(j * 16);
    return s;
}
