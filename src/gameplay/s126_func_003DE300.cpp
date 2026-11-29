#include "common.h"
extern s32 D_00871F04;
extern s32 D_00871F08;
extern u8 D_00871F0C;
extern "C" int func_003E43E0(void*, int);
extern "C" void func_003E3A30(void*, int);
extern "C" void func_003E3B00(void*, int);
extern "C" void func_003E3C00(void*, int);
extern "C" void func_00681230(void*, void*, ...);
extern "C" void func_00217990(void*, void*, void*);
extern "C" u8 D_007F48C0[];
extern "C" u8 D_007F48F0[];
extern "C" u8 D_007F4A88[];
extern "C" u8 D_007F4A98[];
extern "C" u8 D_007F4AA8[];
extern "C" u8 D_007F4AB8[];
extern "C" u8 D_007F4AC0[];
extern "C" u8 D_007F4AC8[];
extern "C" u8 D_007F4AD0[];
extern "C" u8 D_007F4AE0[];
extern "C" void func_003DE300(char* t, int f) {
    char buf[0x20];
    int s = f ? D_00871F04 : D_00871F08;
    switch (func_003E43E0(t, s)) {
    case 0: func_003E3A30(t, s); break;
    case 1: func_003E3B00(t, s); break;
    case 2: func_003E3C00(t, s); break;
    }
    if (D_00871F0C) {
        func_00681230(buf, D_007F48F0, D_007F48C0, 5);
        func_00217990(t + 0x4FC, buf, D_007F4A88);
        func_00217990(t + 0x4FC, buf, D_007F4A98);
        func_00217990(t + 0x4FC, buf, D_007F4AA8);
        func_00217990(t + 0x4FC, buf, D_007F4AB8);
        func_00217990(t + 0x4FC, buf, D_007F4AC0);
        func_00217990(t + 0x4FC, buf, D_007F4AC8);
        func_00217990(t + 0x4FC, buf, D_007F4AD0);
        func_00217990(t + 0x4FC, buf, D_007F4AE0);
    }
}
