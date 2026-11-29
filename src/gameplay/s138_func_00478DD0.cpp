#include "common.h"
extern "C" {
void func_0047AA80(void* p);
void func_0047AB80(void* p, int a, int b);
void func_0047AB90(void* p, int a, void* t);
void func_0047AAE0(void* p, void* t);
u8 func_0047AB40(void* p, void* t);
void func_004799B0(void* p, int a);
void func_000DCC90(void* t, void* s);
void func_000D2760(void* t, int f);
}
extern char D_007FDF40[]; extern char D_007FDF50[];
extern f32 D_008723DC; extern f32 D_008723E0;
struct S16 { u32 w0; char c[4]; u32 p; };
extern "C" void func_00478DD0(char* self) {
    switch (*(int*)(self + 0x184)) {
    case 0: {
        func_0047AA80(self);
        for (int i = 0; i < 3; i++) {
            func_0047AB80(self, i, 1);
            S16 t;
            func_000DCC90(&t, D_007FDF40);
            func_0047AB90(self, i, &t);
            func_000D2760(&t, -1);
        }
        S16 t;
        func_000DCC90(&t, D_007FDF50);
        func_0047AAE0(self, &t);
        func_000D2760(&t, -1);
        func_0047AB80(self, 1, 0);
        func_0047AB80(self, 2, 0);
        *(int*)(self + 0x188) = 0;
        *(int*)(self + 0x184) = *(int*)(self + 0x184) + 1;
        return;
    }
    case 1: {
        *(f32*)(self + 0x188) = *(f32*)(self + 0x188) + *(f32*)(self + 0x190);
        if (D_008723DC < *(f32*)(self + 0x188)) func_0047AB80(self, 1, 1);
        if (D_008723E0 < *(f32*)(self + 0x188)) func_0047AB80(self, 2, 1);
        S16 t;
        func_000DCC90(&t, D_007FDF50);
        u8 r = func_0047AB40(self, &t);
        func_000D2760(&t, -1);
        if (r) func_004799B0(self, 3);
        return;
    }
    default:
        return;
    }
}
