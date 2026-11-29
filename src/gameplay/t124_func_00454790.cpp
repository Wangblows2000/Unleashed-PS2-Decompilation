#include "common.h"
extern "C" {
void func_000E1670(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();
char* func_000E19A0(void* p);
u32 func_000E1950(void* p, s32 a);
void func_002C2510(void* p);
void func_002C2570();
void func_00454B60(void* self);
void func_002C4FC0(void* p, s32 a, s32 b, s32 c, s32 d, s32 e);
void func_002C5C30(s32, s32, s32, s32);
}
extern u8 D_00874C40[]; extern u8 D_00897C70[];
extern u8 D_00874A00[]; extern u8 D_00897CA0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
struct Snd { u8 b0; char pad[3]; void* p4; };
extern Snd* D_00873264;
extern s8 D_00872C2C;
struct O { char pad[0x174]; s32 f174; char pad178[4]; s32 f17C; };
extern "C" void func_00454790(O* self) {
    s32 tab[7] = {6, 2, 3, 2, 3, 3, 2};
    s32 idx = self->f174;
    s32 cur;
    s32 n;
    if (idx < 0) n = -1; else { if ((u32)idx < 7) n = tab[idx]; else n = -1; }
    if (n < 0) return;
    cur = self->f17C;
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    u32 fl = *(u32*)(func_000E19A0(D_00872CC0) + 8);
    if (fl & 0x10) {
        cur -= 2;
        if (cur < 0) cur += n;
    } else if (fl & 0x40) {
        cur -= 1;
        if (cur < 0) cur = n - 1;
    } else if (fl & 0x20) {
        cur += 2;
        if (cur >= n) cur %= n;
    } else if (fl & 0x80) {
        cur += 1;
        if (cur >= n) cur = 0;
    }
    if (cur != self->f17C) {
        self->f17C = cur;
        func_00454B60(self);
        if (!D_00872CC0) {
            if (!D_00872C34) {
                func_000E1670(D_00874C40);
                func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
                D_00872C34 = 1;
            }
            D_00872CC0 = D_00874C40;
        }
        if (func_000E1950(D_00872CC0, 0) & 7) {
            if (!D_00873264) {
                if (!D_00872C2C) {
                    func_002C2510(D_00874A00);
                    func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CA0);
                    D_00872C2C = 1;
                }
                D_00873264 = (Snd*)D_00874A00;
            }
            Snd* s = D_00873264;
            if (s && s->b0 && s->p4) func_002C4FC0(s->p4, 0x904A9, 0x64, 0, 1, 1);
        } else {
            func_002C5C30(0x904A9, 0x10, 1, 0);
        }
    }
}
