#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00874A00[];
extern "C" char D_00897790[];
extern "C" char D_008977C0[];
extern "C" char D_007F8750[];
extern "C" char D_007F8720[];
extern "C" char D_007F8730[];
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" void* D_00873264;
extern "C" s8 D_00872C2C;
struct N3 { const char* p[3]; };
extern "C" N3 D_007643A0;
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0(void* p);
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* o, void* d, void* c);
struct P1 { char pad[8]; u32 fl; };
struct P2 { u8 b0; char pad[3]; void* w4; };
extern "C" P1* func_000E19A0(void* p);
extern "C" u32 func_000E1950(void* p, int n);
extern "C" int func_00217440(void* p, const char* s, const char* t);
extern "C" void func_002C4FC0(void* p, int a, int b, int c, int d, int e);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_00423490(void* self);
extern "C" void func_00423C80(void* self);
struct S {
    char pad[4];
    u8 b0 : 1; u8 b1 : 1; u8 b2 : 1;
    char pad5[0x18 - 5];
    char* p18;
};
static inline void* g1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897790);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline P2* g2() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008977C0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (P2*)D_00873264;
}
static inline bool chk(S* self, const char** n) {
    for (int i = 0; n[i]; i++) {
        if (func_00217440(*(void**)(self->p18 + 0x68), n[i], D_007F8750)) return false;
    }
    return true;
}
static inline void play(int id) {
    if (func_000E1950(g1(), 0) & 7) {
        P2* p = g2();
        if (p && p->b0 && p->w4) func_002C4FC0(p->w4, id, 100, 0, 1, 1);
    } else {
        func_002C5C30(id, 0x10, 1, 0);
    }
}
extern "C" void func_00423600(S* self) {
    P1* s = func_000E19A0(g1());
    if (self->b0) return;
    const char* n[3] = { D_007F8720, D_007F8730, 0 };
    if (chk(self, n)) return;
    u32 fl = s->fl;
    if (fl & 1) {
        play(0x104A9);
        func_00423490(self);
    } else if (fl & 2) {
        play(0x304A9);
        self->b2 = 1;
        func_00423C80(self);
    }
}
