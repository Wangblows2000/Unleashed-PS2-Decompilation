#include "common.h"
extern "C" void* func_00364F90(void);
extern "C" int func_003653E0(void*);
extern "C" int func_003654E0(void*);
extern "C" void func_00365470(void*, int);
extern "C" int func_00216E60(void*);
extern "C" int func_000FD720(void*);
extern "C" int func_000FD610(void*);
extern "C" void func_000FD460(void*, int, int, int, int);
extern "C" void func_0050A5C0(void*, void*);
extern "C" void func_004BE340(void*);
extern "C" int func_004BE400(void*);
extern "C" void func_004BE470(void*, void*);
extern "C" void func_003E8700(void*);
extern "C" int func_003E87A0(void*);
extern "C" void func_003E88A0(void*, void*);
extern "C" void func_003E8750(void*);
extern "C" int func_003E87F0(void*);
extern "C" void func_003E8840(void*, void*);
extern "C" void func_0046E9B0(void*, int);
extern "C" void func_0046EA20(void*, int);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_0050A6D0(void*);
extern "C" void func_0050B770(void*);
extern "C" char D_008165A0[];
extern "C" char D_008165B0[];
extern "C" char D_008165C0[];
extern "C" char D_008165E0[];
extern "C" char D_00816600[];
extern "C" char D_00816620[];
static inline bool rdy(char* s) {
    if (func_000FD610(s + 0x684) && func_000FD720(s + 0x684) && func_000FD610(s + 0x6CC) && func_000FD720(s + 0x6CC)) return true;
    return false;
}
extern "C" void func_0050B050(char* s) {
    if (func_003653E0(func_00364F90()) != 3) return;
    if (func_003654E0(func_00364F90()) != 0x3C && func_003654E0(func_00364F90()) != 0x3B) return;
    if (func_003654E0(func_00364F90()) == 0x3C && *(u8*)(s + 0x101) == 1) return;
    if (func_003654E0(func_00364F90()) == 0x3B && *(u8*)(s + 0x101) == 1) *(u8*)(s + 0x101) = 0;
    if (func_003654E0(func_00364F90()) == 0x3C && *(u8*)(s + 0x191) != 9) return;
    switch (*(u8*)(s + 0x191)) {
    case 0:
        if (!func_00216E60(s + 0x6B0)) {
            if (func_003653E0(func_00364F90()) == 3) {
                if (!func_000FD720(s + 0x684)) func_000FD460(s + 0x684, 0x16, 9, 0, 0);
                if (!func_000FD720(s + 0x6CC)) func_000FD460(s + 0x6CC, 0x25, 0xB, 0, 0);
            } else {
                if (!func_000FD720(s + 0x684)) func_000FD460(s + 0x684, 0x16, 0xB, 0, 0);
                if (!func_000FD720(s + 0x6CC)) func_000FD460(s + 0x6CC, 0x25, 0xB, 0, 0);
            }
            *(u8*)(s + 0x191) = 1;
        } else {
            *(u8*)(s + 0x191) = 2;
        }
        break;
    case 1:
        if (rdy(s)) {
            func_0050A5C0(s, s + 0x684);
            *(u8*)(s + 0x191) = 2;
        }
        break;
    case 2:
        if (!func_00216E60(s + 0x724)) {
            func_004BE340(s);
            *(u8*)(s + 0x191) = 3;
        } else {
            *(u8*)(s + 0x191) = 4;
        }
        break;
    case 3:
        if (func_004BE400(s)) {
            func_004BE470(s, s + 0x6F8);
            *(u8*)(s + 0x191) = 4;
        }
        break;
    case 4:
        if (!func_00216E60(s + 0x3EC)) {
            func_003E8700(s);
            *(u8*)(s + 0x191) = 5;
        } else {
            *(u8*)(s + 0x191) = 6;
        }
        break;
    case 5:
        if (func_003E87A0(s)) {
            func_003E88A0(s, s + 0x3C0);
            *(u8*)(s + 0x191) = 6;
        }
        break;
    case 6:
        if (!func_00216E60(s + 0x430)) {
            func_003E8750(s);
            *(u8*)(s + 0x191) = 7;
        } else {
            *(u8*)(s + 0x191) = 8;
        }
        break;
    case 7:
        if (func_003E87F0(s)) {
            func_003E8840(s, s + 0x404);
            *(u8*)(s + 0x191) = 8;
        }
        break;
    case 8:
        func_0046E9B0(s, 1);
        func_0046EA20(s, 1);
        func_002178B0(s + 0x3EC, D_008165A0);
        func_002178B0(s + 0x430, D_008165B0);
        func_002178B0(s + 0x430, D_008165A0);
        func_002178B0(s + 0x430, D_008165C0);
        func_002178B0(s + 0x430, D_008165E0);
        func_002178B0(s + 0x430, D_00816600);
        func_002178B0(s + 0x430, D_00816620);
        func_00365470(func_00364F90(), 0x3C);
        func_0050A6D0(s);
        *(u8*)(s + 0x192) = 1;
        *(u8*)(s + 0x102) = 1;
        *(u8*)(s + 0x191) = 9;
        break;
    case 9:
        func_0050B770(s);
        break;
    }
}
