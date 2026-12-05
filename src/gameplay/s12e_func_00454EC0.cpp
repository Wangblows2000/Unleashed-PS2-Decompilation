#include "common.h"
extern "C" int func_0047D8A0();
extern "C" s8 func_0047DAA0(int);
extern "C" void func_00456100(char*);
extern "C" void func_00455FB0(char*);
extern "C" int func_00451ED0(char*);
extern "C" void func_00218A70(void*, const char*, const char*, int);
extern "C" int func_00681230(char*, const char*, ...);
extern "C" char D_007FB8A0[];
extern "C" char D_007FB8C0[];
extern "C" char D_007FB8F0[];
extern "C" char D_007FB900[];
extern "C" char D_007FB890[];
extern "C" char D_007FB908[];
extern "C" char D_007FB918[];
extern "C" char D_007FB968[];
extern "C" char D_007FB978[];
extern "C" char D_007FB928[];
extern "C" char D_007FB938[];
extern "C" char D_007FB948[];
extern "C" char D_007FB958[];
static inline void reg(char* s, const char* fmt, u32 n, char* a, char* b) {
    u32 i, j;
    int h;
    for (i = 0; i < n; i++) {
        func_00681230(a, fmt, i + 1);
        h = func_00451ED0(s);
        for (j = 0; j < 2; j++) {
            func_00681230(b, D_007FB890, a, j + 1);
            func_00218A70(s + 0x124, a, b, h);
        }
    }
}
extern "C" void func_00454EC0(char* s) {
    char a0[32], a1[32], a2[32], a3[32], a4[32], a5[32], a6[32];
    char b0[32], b1[32], b2[32], b3[32], b4[32], b5[32], b6[32];
    u32 i, j;
    int h;
    *(s32*)(s + 0x17C) = func_0047DAA0(func_0047D8A0());
    func_00456100(s);
    func_00455FB0(s);
    func_00218A70(s + 0x124, D_007FB8A0, D_007FB8C0, func_00451ED0(s));
    for (i = 0; i < 4; i++) {
        func_00681230(a0, D_007FB8F0, i + 1);
        if (i == 3) func_00681230(a0, D_007FB900, a0);
        h = func_00451ED0(s);
        for (j = 0; j < 2; j++) {
            func_00681230(b0, D_007FB890, a0, j + 1);
            func_00218A70(s + 0x124, a0, b0, h);
        }
    }
    reg(s, D_007FB908, 6, a1, b1);
    reg(s, D_007FB918, 2, a2, b2);
    reg(s, D_007FB968, 3, a3, b3);
    reg(s, D_007FB978, 2, a4, b4);
    reg(s, D_007FB928, 3, a5, b5);
    reg(s, D_007FB938, 3, a6, b6);
    func_00218A70(s + 0x124, D_007FB948, D_007FB958, func_00451ED0(s));
}
