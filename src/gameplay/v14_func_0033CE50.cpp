#include "common.h"
struct Big { u32 d[8]; };
struct Node { u32 d[4]; };
class UnkVirt_0033CE50 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
struct Self {
    UnkVirt_0033CE50* f0;
    s16 f4;
    char pad6[0x10 - 6];
    s32 f10;
    char pad14[0x1C - 0x14];
    s32 f1C;
    s32 f20;
    char pad24[0x3C4 - 0x24];
    void* f3C4;
    char pad3C8[0x3F8 - 0x3C8];
    s32 f3F8, f3FC, f400, f404, f408, f40C;
};
extern Big D_00874C40;
extern Big D_008771D0;
extern Big D_00877120;
extern Node D_008869F0;
extern Node D_00886A00;
extern Node D_008869E0;
extern Big* D_00872CC0;
extern Big* D_00872C64;
extern Big* D_00872CD8;
extern s8 D_00872C34;
extern s8 D_00872C54;
extern s8 D_00872C48;
extern "C" char D_007A6CD8[];
extern "C" {
void func_0031B570(void*);
void func_00305870(void*);
void CNutsWorld_Construct(void*);
void func_000FD090(void*);
void func_002E4BF0(void*);
void* func_000D6BD0(u32);
void* func_0030A4A0(void*);
void func_000D8FB0(UnkVirt_0033CE50*);
void func_000E1670(Big*);
void func_000E16E0();
void func_000D2F60(Big*);
void func_000D2F90();
void TMainTask_Construct(Big*);
void TMainTask_Destruct();
void func_00539F80(Big* m, void (*d)(), Node* b);
void func_000E1BB0(Big*, s32);
void func_0029DFE0(void*, const char*);
void DisplayerListArray_Create(Big*);
s32 func_000FC820();
void func_000E5300(Big*);
void func_000E52F0(Big*, s32);
void func_000E52E0(Big*);
s32 func_000E5540(Big*, s32);
void func_00440CD0(s32);
void func_00680470(u32);
}
static inline Big* i1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_008869F0);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
static inline Big* i2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_00886A00);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    return D_00872C64;
}
static inline Big* i3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008869E0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
extern "C" Self* func_0033CE50(Self* self, UnkVirt_0033CE50* o) {
    self->f0 = o;
    func_0031B570((char*)self + 0xC);
    func_00305870((char*)self + 0x14);
    CNutsWorld_Construct((char*)self + 0x24);
    func_000FD090((char*)self + 0x394);
    func_002E4BF0((char*)self + 0x3C0);
    void* m = func_000D6BD0(4);
    if (m) m = func_0030A4A0(m);
    self->f3C4 = m;
    func_000FD090((char*)self + 0x3CC);
    func_000D8FB0(self->f0);
    func_000E1BB0(i1(), 0);
    func_0029DFE0(self->f0->v10(), D_007A6CD8);
    self->f4 = 0;
    DisplayerListArray_Create(i2());
    self->f10 = func_000FC820();
    func_000E5300(i3());
    func_000E52F0(i3(), 2);
    func_000E52E0(i3());
    func_00440CD0(func_000E5540(i3(), 13));
    func_00680470(0xDEAD0CABu);
    self->f3F8 = 0;
    self->f3FC = 0;
    self->f400 = 0;
    self->f404 = 0;
    self->f408 = 1;
    self->f40C = 3;
    self->f1C = 0;
    self->f20 = 0;
    return self;
}
