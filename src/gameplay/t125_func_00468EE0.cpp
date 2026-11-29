#include "common.h"
struct BF { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; };
struct Obj {
    char pad[0xC]; void* pC; char pad1[0x2C - 0x10]; BF bf; char pad2[3]; s32 n30; s32 n34;
    char pad3[0x4C - 0x38]; s32 n4C; s32 n50; s32 n54;
    char pad4[0x220 - 0x58]; char m220[0x24C - 0x220]; char m24C[0x268 - 0x24C]; char m268[0x2C0 - 0x268];
    char m2C0[0x37C - 0x2C0]; char m37C[0x3A8 - 0x37C]; char m3A8[0x518 - 0x3A8]; char m518[0x570 - 0x518];
    char m570[0x588 - 0x570]; void* p588;
};
struct Snd { u8 b0; char pad[3]; void* p4; };
extern "C" const u8 D_00873798 __attribute__((section(".sdata")));
extern "C" u8 D_0087379C;
extern "C" s32 func_00216E60(void* p);
extern "C" void func_00216E70(void* p);
extern "C" void func_00223570(void* p, void* a);
extern "C" void func_000FD190(void* p);
extern "C" void func_003432D0(void* p);
extern "C" void func_0067ECC8(void* p, s32 c, s32 n);
extern "C" void func_00222FD0(void* p);
extern "C" void func_002C5000(void* p, s32 h, s32 a, s32 b);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" Snd* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00897EA0[];
static inline Snd* Mgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            __register_global_object(D_00874A00, (void*)func_002C2570, D_00897EA0);
            D_00872C2C = 1;
        }
        D_00873264 = (Snd*)D_00874A00;
    }
    return D_00873264;
}
static inline void stop(s32 h) {
    Snd* m = Mgr();
    if (m && m->b0 && m->p4) func_002C5000(m->p4, h, -1, -1);
}
extern "C" void func_00468EE0(Obj* self) {
    if (D_00873798 && (self->bf.b2 || self->bf.b4 || self->bf.b5)) return;
    if (func_00216E60(self->m24C)) {
        func_00216E70(self->m24C);
        func_00223570(self->pC, self->m220);
        func_000FD190(self->m220);
    }
    if (!self->bf.b6) {
        if (func_00216E60(self->m3A8)) {
            func_00216E70(self->m3A8);
            func_00223570(self->pC, self->m37C);
        }
    }
    func_003432D0(self->p588);
    if (func_00216E60(self->m570)) {
        func_00216E70(self->m570);
        func_00223570(self->pC, self->m518);
    }
    if (D_0087379C) {
        if (func_00216E60(self->m2C0)) {
            func_00216E70(self->m2C0);
            func_00223570(self->pC, self->m268);
        }
    }
    s32 v54 = 0;
    s32 v4C = 0;
    if (self->bf.b2) {
        v54 = self->n54;
        v4C = self->n4C;
    }
    func_0067ECC8(&self->bf, 0, 0x50);
    self->n4C = v4C;
    self->n54 = v54;
    func_00222FD0(self->pC);
    s32 h = self->n30;
    if (h >= 0) {
        stop(h);
        self->n30 = -1;
    }
    h = self->n34;
    if (h >= 0) {
        stop(h);
        self->n34 = -1;
    }
}
