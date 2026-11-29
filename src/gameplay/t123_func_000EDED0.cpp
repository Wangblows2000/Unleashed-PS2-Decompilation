#include "common.h"
struct E { char pad[0x2C]; int x; int y; };
struct S {
    char pad0[0x18]; void* p18; char pad1C[0x6D - 0x1C]; u8 b6D; char pad6E[0x150 - 0x6E]; char o150[0x20C - 0x150];
    int arr20C[(0x6FC - 0x20C) / 4]; E e[3];
    int i798; int i79C; int i7A0; int i7A4; int i7A8;
};
extern "C" f32 fabsf(f32);
extern "C" char D_0087F7B0[];
extern "C" int func_000E7480(void* p);
extern "C" int func_000EE540(S* s, int i);
extern "C" int func_000FD720(void* p);
extern "C" void func_000FD190(void* p);
extern "C" void func_00110BF0(void* p, int v);
extern "C" void func_000F10B0(S* s, int v);
extern "C" int func_000F1050(S* s, int v);
extern "C" void func_000F0D30(S* s, int a, int b, int c);
extern "C" int func_000FD610(E* e);
extern "C" void func_00110E50(void* p, int a, int b);
extern "C" int func_000EE160(void* p);
extern "C" void func_000EDED0(S* self) {
    switch (self->i798) {
    case 0: {
        if (self->b6D) return;
        int n = func_000E7480(D_0087F7B0);
        if (n < 0) return;
        if (func_000EE540(self, n) || func_000EE540(self, n + 1) || func_000EE540(self, n - 1)) self->i798 = 1;
        break;
    }
    case 1:
        if (func_000FD720(self->o150)) func_000FD190(self->o150);
        self->i798 = 2;
    case 2: {
        int i;
        for (i = 0; i < 3; i++) {
            if (fabsf((f32)(self->e[i].x - self->i79C)) <= 2.0f) continue;
            func_00110BF0(self->p18, self->e[i].x);
            self->i7A4 = i;
            self->i7A8 = 0;
            break;
        }
        if (i < 3) self->i798 = 3;
        else self->i798 = 4;
        break;
    }
    case 3:
        if (++self->i7A8 < 10) return;
        func_000F10B0(self, self->i7A4);
        self->i798 = 4;
        break;
    case 4:
        if (func_000F1050(self, self->i79C)) { self->i798 = 6; break; }
        if (self->e[self->i7A0].y == 9) self->i798 = 0;
        else self->i798 = 5;
        break;
    case 5:
        if (self->arr20C[self->e[self->i7A0].y]) {
            func_000F0D30(self, self->i7A0, self->i79C, 0);
            self->i798 = 6;
        }
        break;
    case 6:
        if (func_000FD610(&self->e[self->i7A0])) {
            func_00110E50(self->p18, self->i79C, 1);
            self->i798 = 7;
        }
        break;
    case 7:
        if (!func_000EE160(self->p18)) self->i798 = 0;
        break;
    }
}
