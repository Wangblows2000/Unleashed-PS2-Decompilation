#include "common.h"
extern "C" s32 func_004F9430(s32, s32, s32, s32, s32);
extern "C" s32 func_004F9BD0(s32, s32);
extern "C" s32 func_004F9CB0(s32, void*, void*, s32);
extern "C" s32* func_004FA360(s32);
extern "C" s32 func_004F7270(s32);
struct T87F0;
extern "C" void func_004F88E0(T87F0*);
struct T87F0 { s32 f0; s32 f4; s32 st; char pad[0x714 - 0xC]; s32 f714; char pad2[0x740 - 0x718]; s32 f740; };
extern "C" void func_004F87F0(T87F0* s) {
    switch (s->st) {
    case 0:
        s->f740 = 1;
        if (func_004F9430(s->f0, 1, 1, 1, 0)) s->st = 1;
        break;
    case 1:
        if (func_004F9BD0(s->f0, 0)) s->st = 2;
        break;
    case 2:
        if (func_004F9CB0(s->f0, (char*)s + 0x720, (char*)s + 0x700, 0)) s->st = 3;
        break;
    case 3:
        s->f714 = func_004F7270(*func_004FA360(s->f0));
    case 4:
        s->f740 = 0;
        func_004F88E0(s);
        break;
    }
}
