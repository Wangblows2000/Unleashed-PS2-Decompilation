#include "common.h"
struct S7520 { s32 f0; s32 st; };
extern "C" void func_004F7A80(S7520*);
extern "C" void func_004F7B10(S7520*);
extern "C" void func_004F7DC0(S7520*);
extern "C" void func_004F8020(S7520*);
extern "C" void func_004F83D0(S7520*);
extern "C" void func_004F86A0(S7520*);
extern "C" void func_004F87F0(S7520*);
extern "C" s32 func_004F7520(S7520* s) {
    switch (s->st) {
    case 1: func_004F7A80(s); break;
    case 2: func_004F7B10(s); break;
    case 3: func_004F7DC0(s); break;
    case 4: func_004F8020(s); break;
    case 5: func_004F83D0(s); break;
    case 6: func_004F86A0(s); break;
    case 7: func_004F87F0(s); break;
    }
    return s->st;
}
