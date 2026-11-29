#include "common.h"
extern "C" {
int func_001ED7D0(void*, int, int);
void func_002C2510(void*);
void func_00539F80(void*, void*, void*);
void func_002C2570();
void func_002C5000(void*, int, int, int);
}
extern u8 D_00874A00[]; extern u8 D_00890F70[];
extern void* D_00873264;
extern s8 D_00872C2C;
extern void* D_00872F48;
extern s32 D_008734A0;
extern s8 D_008734A4;
extern int D_0087F7B0[6];
struct Sg { u8 b0; char pad[3]; void* f4; };
static inline Sg* getSg() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00890F70);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (Sg*)D_00873264;
}
static inline void doit(int s0) {
    Sg* s = getSg();
    if (s) {
        if (s->b0) {
            if (s->f4) func_002C5000(s->f4, s0, -1, -1);
        }
    }
}
extern "C" void func_003B5D50(char* self) {
    if (!D_008734A4) {
        D_008734A0 = func_001ED7D0(D_00872F48, 0, 0);
        D_008734A4 = 1;
    }
    int r = func_001ED7D0(D_00872F48, 0, 0);
    if (D_008734A0 == r) return;
    D_008734A0 = r;
    if (!r) {
        *(char**)(self + 0x86C) = self + 0xA80;
        *(char**)(self + 0x878) = self + 0xAC8;
        if (*(int*)(self + 0xA4C) == 0xB && D_0087F7B0[0] != 0x58 && D_0087F7B0[0] != 0x2E) *(char**)(self + 0x870) = self + 0xA80;
        else *(char**)(self + 0x870) = self + 0xA98;
    } else {
        *(char**)(self + 0x86C) = self + 0xB24;
        *(char**)(self + 0x878) = self + 0xB6C;
        if (*(int*)(self + 0xA4C) == 0xB && D_0087F7B0[0] != 0x58 && D_0087F7B0[0] != 0x2E) *(char**)(self + 0x870) = self + 0xB24;
        else *(char**)(self + 0x870) = self + 0xB3C;
    }
    int s0 = *(int*)(self + 0xAE8);
    if (s0 >= 0) doit(s0);
    s0 = *(int*)(self + 0xAEC);
    if (s0 >= 0) doit(s0);
}
