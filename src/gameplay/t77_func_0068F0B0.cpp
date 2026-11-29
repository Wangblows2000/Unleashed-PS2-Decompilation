#include "common.h"
struct F { char pad[8]; u32 f8; };
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_008B4010[];
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" F* func_000E19A0(void*);
extern "C" s32 func_0068F0B0(char* self) {
    s32* p = (s32*)(self + 0x24);
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008B4010);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    u32 fl;
    s32 old;
    s32 r;
    F* q = func_000E19A0(D_00872CC0);
    old = *p;
    fl = q->f8;
    r = 0;
    if (fl & 1) {
        r = 1;
    } else if (fl & 2) {
        r = 2;
    } else if (fl & 0x40) {
        if (old > 0) *p = old - 1;
    } else if (fl & 0x80) {
        if (old <= 0) *p = old + 1;
    }
    if (old != *p) r = 3;
    return r;
}
