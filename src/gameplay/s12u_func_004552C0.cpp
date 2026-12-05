#include "common.h"
extern "C" {
void* func_0047D8A0();
void func_0047DAD0(void* p, s32 a);
void func_00456100(void* s);
s32 func_00451ED0(void* s);
void func_00218A70(void* p, const char* a, const char* b, s32 c);
s32 func_00681230(char* d, const char* f, ...);
void func_003432D0(s32 a);
void func_00455F30(void* s, char* n, s32 f);
extern char D_007FB890[];
extern char D_007FB8A0[];
extern char D_007FB8C0[];
extern char D_007FB8F0[];
extern char D_007FB900[];
extern char D_007FB908[];
extern char D_007FB918[];
extern char D_007FB928[];
extern char D_007FB938[];
extern char D_007FB948[];
extern char D_007FB958[];
extern char D_007FB968[];
extern char D_007FB978[];
}
struct Obj {
    char pad0[0x124];
    char m124[0x164 - 0x124];
    s32 m164;
    char pad168[0x17C - 0x168];
    s32 m17C;
};
extern "C" void func_004552C0(Obj* s) {
    char n1[32];
    char n2[32];
    char n3[32];
    char n4[32];
    char n5[32];
    char n6[32];
    char n7[32];
    char n8[32];
    char t1[32];
    char t2[32];
    char t3[32];
    char t4[32];
    char t5[32];
    char t6[32];
    char t7[32];
    if (s->m17C < 0) return;
    switch (s->m17C) {
    case 0: func_0047DAD0(func_0047D8A0(), 0); break;
    case 1: func_0047DAD0(func_0047D8A0(), 1); break;
    case 2: func_0047DAD0(func_0047D8A0(), 3); break;
    case 3: func_0047DAD0(func_0047D8A0(), 4); break;
    case 4: func_0047DAD0(func_0047D8A0(), 6); break;
    case 5: func_0047DAD0(func_0047D8A0(), 5); break;
    }
    func_00456100(s);
    func_00218A70(s->m124, D_007FB8A0, D_007FB8C0, func_00451ED0(s));
    for (u32 i = 0; i < 4; i++) {
        func_00681230(n1, D_007FB8F0, i + 1);
        if (i == 3) func_00681230(n1, D_007FB900, n1);
        u32 j;
        s32 r = func_00451ED0(s);
        for (j = 0; j < 2; j++) {
            func_00681230(t1, D_007FB890, n1, j + 1);
            func_00218A70(s->m124, n1, t1, r);
        }
    }
    for (u32 j = 0; j < 6; j++) {
        func_00681230(n2, D_007FB908, j + 1);
        u32 i;
        s32 r = func_00451ED0(s);
        for (i = 0; i < 2; i++) {
            func_00681230(t2, D_007FB890, n2, i + 1);
            func_00218A70(s->m124, n2, t2, r);
        }
    }
    for (u32 j = 0; j < 2; j++) {
        func_00681230(n3, D_007FB918, j + 1);
        u32 i;
        s32 r = func_00451ED0(s);
        for (i = 0; i < 2; i++) {
            func_00681230(t3, D_007FB890, n3, i + 1);
            func_00218A70(s->m124, n3, t3, r);
        }
    }
    for (u32 j = 0; j < 3; j++) {
        func_00681230(n4, D_007FB968, j + 1);
        u32 i;
        s32 r = func_00451ED0(s);
        for (i = 0; i < 2; i++) {
            func_00681230(t4, D_007FB890, n4, i + 1);
            func_00218A70(s->m124, n4, t4, r);
        }
    }
    for (u32 j = 0; j < 2; j++) {
        func_00681230(n5, D_007FB978, j + 1);
        u32 i;
        s32 r = func_00451ED0(s);
        for (i = 0; i < 2; i++) {
            func_00681230(t5, D_007FB890, n5, i + 1);
            func_00218A70(s->m124, n5, t5, r);
        }
    }
    for (u32 j = 0; j < 3; j++) {
        func_00681230(n6, D_007FB928, j + 1);
        u32 i;
        s32 r = func_00451ED0(s);
        for (i = 0; i < 2; i++) {
            func_00681230(t6, D_007FB890, n6, i + 1);
            func_00218A70(s->m124, n6, t6, r);
        }
    }
    for (u32 j = 0; j < 3; j++) {
        func_00681230(n7, D_007FB938, j + 1);
        u32 i;
        s32 r = func_00451ED0(s);
        for (i = 0; i < 2; i++) {
            func_00681230(t7, D_007FB890, n7, i + 1);
            func_00218A70(s->m124, n7, t7, r);
        }
    }
    func_00218A70(s->m124, D_007FB948, D_007FB958, func_00451ED0(s));
    func_003432D0(s->m164);
    s32 r = func_00451ED0(s);
    for (u32 i = 0; i < 6; i++) {
        func_00681230(n8, D_007FB908, i + 1);
        if (i == r) func_00455F30(s, n8, 1);
        else func_00455F30(s, n8, 0);
    }
}
