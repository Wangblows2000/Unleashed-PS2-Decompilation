#include "common.h"
extern "C" char D_007F4B80[];
extern "C" char D_007F4918[];
extern "C" char D_007F4B90[];
extern "C" char D_007F4BA0[];
extern "C" char D_007F4BB0[];
extern "C" char D_007F4A68[];
extern "C" char D_007F4A78[];
extern "C" char D_007F48F0[];
extern "C" char D_007F48A0[];
extern "C" char D_007F48C0[];
extern "C" void func_00217920(void*, const char*);
extern "C" s32 func_00217440(void*, const char*, s32);
extern "C" s32 func_00681230(char*, const char*, ...);
struct S { char pad[0x4FC]; char m4FC[0x414]; s32 x910; char pad914[0x18]; s32 x92C; };
extern "C" void func_003E09E0(S* s) {
    func_00217920(s->m4FC, D_007F4B80);
    func_00217920(s->m4FC, D_007F4918);
    func_00217920(s->m4FC, D_007F4B90);
    if (!func_00217440(s->m4FC, D_007F4BA0, 0)) func_00217920(s->m4FC, D_007F4BA0);
    if (!func_00217440(s->m4FC, D_007F4BB0, 0)) func_00217920(s->m4FC, D_007F4BB0);
    if (s->x92C > 4) func_00217920(s->m4FC, D_007F4A68);
    if (s->x910) func_00217920(s->m4FC, D_007F4A78);
    const char* names[3] = { D_007F48A0, D_007F48C0, 0 };
    u32 n = 4;
    if ((u32)s->x92C < 4) n = s->x92C;
    for (u32 i = 0; i < n; i++) {
        for (s32 j = 0; names[j]; j++) {
            char buf[0x20];
            func_00681230(buf, D_007F48F0, names[j], i + 1);
            func_00217920(s->m4FC, buf);
        }
    }
}
