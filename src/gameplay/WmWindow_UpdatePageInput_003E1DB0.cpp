#include "common.h"
extern "C" {
void func_000E1670(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();
char* func_000E19A0(void* p);
s32 func_00217440(void* p, char* s, s32 z);
s32 func_002173B0(void* p, char* s);
void* func_00364F90();
u16 func_0036A100(void* p, u32 i);
s32 func_00365570(void* p, u32 i, u32 j);
void func_00445EE0(void* self);
void func_0067EB10(void* d, void* s, s32 n);
void func_003E17C0(void* self, s32 f);
}
extern u8 D_00874C40[]; extern u8 D_008914A0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_007F4BA0[]; extern char D_007F4BB0[]; extern char D_007F4918[];
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 3; };
struct O {
    char pad0[0x4FC];
    char m4FC[0x8D8 - 0x4FC];
    Bits bits;
    char pad8D9[0x8EC - 0x8D9];
    s32 f8EC;
    char pad8F0[4];
    s32 f8F4;
    char pad8F8[0x90C - 0x8F8];
    s32 f90C;
    s32 f910;
    char pad914[0x930 - 0x914];
    char m930[0x78];
    char m9A8[0x78];
};
static inline bool anyIn(u32 i) {
    u16 n = func_0036A100(func_00364F90(), i);
    for (u32 j = 0; j < n; j++) {
        if (func_00365570(func_00364F90(), i, j)) return true;
    }
    return false;
}
static inline bool anyAll() {
    for (u32 i = 0; i < 8; i++) {
        if (anyIn(i)) return true;
    }
    return false;
}
static inline void apply(O* o) {
    o->bits.b2 = 1;
    o->f8F4 = o->f910;
    o->f8EC = o->f90C;
    func_0067EB10(o->m9A8, o->m930, 0x78);
}
extern "C" void WmWindow_UpdatePageInput(O* self) {
    char* tab[3] = {D_007F4BA0, D_007F4BB0, 0};
    for (int i = 0; tab[i] != 0; i++) {
        if (func_00217440(self->m4FC, tab[i], 0)) return;
    }
    if (self->bits.b2) return;
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008914A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    char* s = func_000E19A0(D_00872CC0);
    if (*(u32*)(s + 8) & 0x30) return;
    if (self->bits.b4) return;
    if (!anyAll()) return;
    if (!(u8)func_002173B0(self->m4FC, D_007F4918)) return;
    if (*(u32*)(s + 8) & 0x40) {
        func_00445EE0(self);
        apply(self);
        func_003E17C0(self, 0);
    }
    if (*(u32*)(s + 8) & 0x80) {
        func_00445EE0(self);
        self->f8F4 = self->f910;
        self->f8EC = self->f90C;
        apply(self);
        func_003E17C0(self, 1);
    }
}
/* WmWindow_UpdatePageInput was func_003E1DB0 (address 0x003E1DB0); evidence: analysis/naming/names.csv */
