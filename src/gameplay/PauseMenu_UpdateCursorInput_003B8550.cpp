#include "common.h"
extern "C" {
void func_000E1670(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();
char* func_000E19A0(void* p);
int func_00217A50(void*, void*);
int func_003ADD20(void*);
void func_003B86C0(void*);
}
extern u8 D_00874C40[]; extern u8 D_00890FC0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_007F1920[];
extern "C" void PauseMenu_UpdateCursorInput(char* self) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00890FC0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    char* s0 = func_000E19A0(D_00872CC0);
    int s1 = *(int*)(self + 0xD1C);
    if (*(u32*)(s0 + 8) & 0x20) {
        s1++;
        if (func_00217A50(*(void**)(self + 0x874), D_007F1920)) {
            if (!(s1 < 2)) s1 = 0;
        } else {
            if (!(s1 < 3)) s1 = 0;
        }
        if (func_003ADD20(self)) { if (s1) s1 = 0; }
    }
    if (*(u32*)(s0 + 8) & 0x10) {
        s1--;
        if (s1 < 0) {
            if (func_00217A50(*(void**)(self + 0x874), D_007F1920)) s1 = 1; else s1 = 2;
        }
        if (func_003ADD20(self)) { if (s1) s1 = 0; }
    }
    if (*(int*)(self + 0xD1C) != s1) {
        *(int*)(self + 0xD1C) = s1;
        func_003B86C0(self);
    }
}
/* PauseMenu_UpdateCursorInput was func_003B8550 (address 0x003B8550); evidence: analysis/naming/names.csv */
