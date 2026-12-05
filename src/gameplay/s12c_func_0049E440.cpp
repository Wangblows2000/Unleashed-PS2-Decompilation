#include "common.h"
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_002AFBD0(char*, int);
extern "C" void func_002C5000(int, int, int, int);
extern "C" s8 D_00872CEC;
extern "C" char* D_00873234;
extern "C" char D_0087C600[];
extern "C" char D_00898280[];
extern "C" s8 D_00872C2C;
extern "C" char* D_00873264;
extern "C" char D_00874A00[];
extern "C" char D_00898260[];
extern "C" int D_00801660[];
extern "C" int D_00801670[];

struct S12c49E440 {
    char pad0[0x1400];
    int a[5];
    char pad1414[0x1450 - 0x1414];
    int b0;
    int b1;
};

static inline char* GetA() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00898280);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}

static inline char* GetB() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00898260);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}

static inline void RelA(int& h) {
    if (h != -1) {
        func_002AFBD0(GetA(), h);
        h = -1;
    }
}

static inline void Stop(int h, int x) {
    char* p = GetB();
    if (p && *(u8*)p && *(int*)(p + 4)) func_002C5000(*(int*)(p + 4), h, x, -1);
}

static inline void RelB(int& h, int* x) {
    if (h != -1) {
        if (h >= 0) Stop(h, *x);
        h = -1;
    }
}

extern "C" void func_0049E440(S12c49E440* self) {
    RelA(self->a[0]);
    RelA(self->a[1]);
    RelA(self->a[2]);
    RelA(self->a[3]);
    RelA(self->a[4]);
    RelB(self->b0, D_00801660);
    RelB(self->b1, D_00801670);
}
