// Family template: two table-driven loops (lookup func_@A0@(p->@N0@, tbl[i], &m, p+0x4D0)), then
// func_@A1@(p, p->arrA[i], &m); loop 1 also converts into the matrix array at +@N2@ (stride 64) with func_@A2@.
// Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct M_@SELF@ { u8 b[0x40]; };
extern s32 D_@A3@[]; extern s32 D_@A4@[];
extern "C" void func_@A0@(s32, s32, M_@SELF@*, void*);
extern "C" void func_@A1@(u8*, s32, M_@SELF@*);
extern "C" void func_@A2@(M_@SELF@*, M_@SELF@*);
extern "C" void func_@SELF@(u8* s) {
    M_@SELF@ m;
    for (u32 i = 0; i < @N4@; i++) {
        func_@A0@(*(s32*)(s + @N0@), D_@A3@[i], &m, s + 0x4D0);
        func_@A1@(s, *(s32*)(s + i * 4 + @N1@), &m);
        func_@A2@((M_@SELF@*)(s + i * 64 + @N2@), &m);
    }
    for (u32 j = 0; j < @N5@; j++) {
        func_@A0@(*(s32*)(s + @N0@), D_@A4@[j], &m, s + 0x4D0);
        func_@A1@(s, *(s32*)(s + j * 4 + @N3@), &m);
    }
}
