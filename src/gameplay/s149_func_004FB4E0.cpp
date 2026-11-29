#include "common.h"
struct W { u32 d[4]; };
struct S { u32 d[8]; };
struct Q { u32 a, b, c; };
extern S D_00874C40;
extern W D_00899218;
extern S* D_00872CC0;
extern s8 D_00872C34;
extern s8 D_00873A08;
extern int D_00872F48;
extern "C" void func_000E1670(S*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(S* m, void (*d)(), W* b);
extern "C" Q* func_000E19A0(S*);
extern "C" void func_004FBDC0(char*, int);
extern "C" int func_001ED970(int);
extern "C" void func_00513A60(int);
extern "C" void func_004BEE40(int);
extern "C" void func_004FC220(char*, int);
extern "C" void func_004FBDF0(char*, int);
extern "C" void func_004FBE00(char*, int);
extern "C" void func_004FB4E0(char* t) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_00899218);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    if (func_000E19A0(D_00872CC0)->c & 1) func_004FBDC0(t, 1);
    if (*(int*)(t + 0x10)) {
        int s1 = func_001ED970(D_00872F48);
        if (s1) { func_00513A60(s1); func_004BEE40(s1); }
        switch (*(int*)(t + 0xC)) {
        case 0:
            func_004FC220(t, 6);
            D_00873A08 = 1;
            break;
        case 1:
            func_004FC220(t, 7);
            D_00873A08 = 0;
            break;
        case 6:
            { int v = *(int*)(t + 0x14);
            if (v == 0x20) func_004FBDF0(t, v);
            else func_004FBDF0(t, 0x10); }
            break;
        case 2: case 3: case 4: case 5:
            func_004FBE00(t, *(int*)(t + 8));
            break;
        }
    }
}
