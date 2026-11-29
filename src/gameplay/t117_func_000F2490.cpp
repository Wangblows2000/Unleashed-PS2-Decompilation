#include "common.h"
struct E { s32 id; u32 color; char name[0x20]; s32 kind; };
extern "C" E D_007546C0[];
extern "C" s32 D_008709E8;
struct Z { s32 a; s32 b; };
extern "C" Z D_00872C0C;
extern "C" char D_007A78D0[];
extern "C" char D_007A78D8[];
struct Pad { char pad0[8]; u32 m8; char padC[4]; u32 m10; };
struct S { s32 m0; s32 m4; };
extern "C" void* func_000E5A40();
extern "C" Pad* func_000E1830(void*, s32);
extern "C" void func_000F2460(S*);
extern "C" void func_000F2430(S*);
extern "C" char* func_000E65B0(void*);
extern "C" void func_000F27E0(S*);
extern "C" void func_000F27F0(S*);
extern "C" void func_00533280(u32);
extern "C" void func_005332D0(s32, s32, char*, ...);
extern "C" s32 func_000F2490(S* s) {
    Pad* pad = func_000E1830(func_000E5A40(), 0);
    if (pad->m10 & 0x1000) {
        func_000F2460(s);
        while (D_007546C0[s->m4].id == -1) func_000F2460(s);
    }
    if (pad->m10 & 0x4000) {
        func_000F2430(s);
        while (D_007546C0[s->m4].id == -1) func_000F2430(s);
    }
    if (pad->m8 & 0x20) {
        s32 id = D_007546C0[s->m4].id;
        if (id != -1) {
            *(s32*)(func_000E65B0(&D_00872C0C) + 0x2C) = id;
            switch (D_007546C0[s->m4].kind) {
            case 0:
                break;
            case 1:
                func_000F27E0(s);
                break;
            case 2:
                func_000F27F0(s);
                break;
            }
            return 2;
        }
    }
    s32 i = 0;
    goto test;
body:
    func_00533280(D_007546C0[i].color);
    func_005332D0(4, i + 2, D_007A78D0, D_007546C0[i].name);
    i++;
test:
    if (i < D_008709E8) goto body;
    func_00533280(0xFF0000FF);
    func_005332D0(1, s->m4 + 2, D_007A78D8);
    return 0;
}
