#include "common.h"
struct P { s32 a, b; };
extern "C" s32 func_0036D400(char*);
extern "C" s32 func_0036D350(char*);
extern "C" void func_0036C240(char*, s32, s32);
extern "C" void func_0036CDC0(char*, s32, s32);
extern "C" void* func_003207B0(void);
extern "C" void func_00320790(void*, s32);
extern "C" char* D_00872C08; extern "C" s8 D_00872C04; extern "C" char D_00874500[]; extern "C" char D_00890C18[];
extern "C" void func_000D0230(void*); extern "C" void func_000D02D0(void*);
extern "C" void* __register_global_object(void*, void*, void*);
static inline char* get() {
    if (D_00872C08 == 0) {
        if (!D_00872C04) { func_000D0230(D_00874500); __register_global_object(D_00874500, (void*)func_000D02D0, D_00890C18); D_00872C04 = 1; }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
static inline void set(char* self, s32 n) {
    *(s32*)(self + 0xA00C) = n;
    switch (*(s32*)(self + 0xA00C)) {
    case 6:
        if (func_0036D350(self) != 1) func_0036C240(self, 8, 0);
        break;
    }
    *(s32*)(get() + 0x2C) = 0xF;
    if (func_003207B0()) func_00320790(func_003207B0(), 0xF);
}
extern "C" void func_0036B440(char* self) {
    P t[18] = { {8, 0}, {8, 0}, {0, 0}, {0, 1}, {3, 0}, {1, 1}, {3, 1}, {1, 0}, {2, 0},
                {2, 1}, {4, 0}, {4, 1}, {5, 0}, {5, 1}, {6, 0}, {6, 1}, {7, 0}, {7, 1} };
    s32 v = func_0036D400(self);
    switch (v) {
    case 0:
        func_0036C240(self, 8, 0);
        set(self, 6);
        break;
    case 1:
        set(self, 9);
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 13: case 14: case 15: case 16: case 17: {
        s32 a = t[v].a;
        func_0036C240(self, a, 0xF);
        func_0036CDC0(self, a, t[v].b);
        set(self, 6);
        break;
    }
    case 18:
        func_0036C240(self, 8, 0);
        set(self, 6);
        break;
    default:
        func_0036C240(self, 8, 0);
        set(self, 6);
        break;
    }
}
