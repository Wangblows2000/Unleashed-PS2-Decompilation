#include "common.h"
extern "C" {
int func_00324B20(int);
void* func_0067ECC8(void*, int, int);
int func_003ADD20(void*);
int func_0010D340(void*);
void func_00442B20(void*);
int func_001ED7D0(void*, int, int);
void func_003B7E30(void*);
void* func_001ED9C0(void*);
void func_00462930(void*);
void func_002C2510(void*);
void func_00539F80(void*, void*, void*);
void func_002C2570();
void func_002C2140(void*, int, int);
void func_002C23B0(void*);
void func_002C5420(void*, int);
void func_004457A0(void*);
}
extern u8 D_00874A00[]; extern u8 D_00890FD0[]; extern u8 D_0087F7B0[];
extern void* D_00873264;
extern s8 D_00872C2C;
extern void* D_00872F48;
extern void* D_00873270;
struct Sg { char pad[8]; void* f8; };
static inline Sg* getSg() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00890FD0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (Sg*)D_00873264;
}
extern "C" void func_003B8CE0(char* self) {
    if (func_00324B20(2)) {
        if (!*(u8*)(self + 0xA41)) {
            *(u8*)(self + 0xA41) = 1;
            func_0067ECC8(self + 0xD1C, 0, 0x18);
            *(int*)(self + 0xD1C) = 0;
            if (func_003ADD20(self)) *(int*)(self + 0xD1C) = 0;
            *(int*)(self + 0xD20) = -1;
            if (func_0010D340(D_0087F7B0)) func_00442B20(self);
            func_001ED7D0(D_00872F48, 0, 0);
            func_003B7E30(self);
            func_00462930(func_001ED9C0(D_00872F48));
            if (getSg()->f8) {
                func_002C2140(getSg()->f8, 9, 1);
                func_002C23B0(getSg()->f8);
            }
            if (!func_00324B20(3)) func_002C5420(D_00873270, 1);
            func_004457A0(self);
        }
    }
}
