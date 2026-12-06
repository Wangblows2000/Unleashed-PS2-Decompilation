#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
class UnkVirt_0031FC40 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
struct S31 { UnkVirt_0031FC40* m0; s16 h4; char pad[0x16]; s32 m1C; };
extern void* D_00872CC0;
extern s8 D_00872C34;
extern void* D_00872C64;
extern s8 D_00872C54;
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00874C40[];
extern u8 D_008771D0[];
extern u8 D_00877120[];
extern u8 D_00886820[];
extern u8 D_00886830[];
extern u8 D_00886840[];
extern "C" char D_007A6CD8[];
extern "C" {
void func_002E4BF0(void* p);
void func_00222DC0(void* p);
void func_0030A4A0(void* p);
void func_000D8FB0(void* p);
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 n);
void func_000E1BB0(void* p, s32 n);
void func_0029DFE0(void* p, const char* s);
void func_000D2F60(void* p);
void func_000D2F90(void* p, s32 n);
void DisplayerListArray_Create(void* p);
s32 func_000FC820();
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 n);
void func_000E5300(void* p);
void func_000E52F0(void* p, s32 n);
void func_000E52E0(void* p);
void func_00680470(u32 n);
}
static inline void* inst1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_00886820);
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
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_00886830);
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
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00886840);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" S31* func_0031FC40(S31* self, UnkVirt_0031FC40* o) {
    self->m0 = o;
    func_002E4BF0((char*)self + 0x8);
    func_00222DC0((char*)self + 0xC);
    func_0030A4A0((char*)self + 0x20);
    func_000D8FB0(self->m0);
    func_000E1BB0(inst1(), 0);
    func_0029DFE0(self->m0->v10(), D_007A6CD8);
    self->h4 = 0;
    DisplayerListArray_Create(inst2());
    self->m1C = func_000FC820();
    func_000E5300(inst3());
    func_000E52F0(inst3(), 2);
    func_000E52E0(inst3());
    func_00680470(0xDEAD0CAB);
    return self;
}
