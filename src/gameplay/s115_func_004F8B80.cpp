#include "common.h"
struct S8B80 { s32 a; char pad[8]; s32 st; };
extern "C" s32 func_004F95D0(s32, s32, s32, s32);
extern "C" s32 func_004F9900(s32, s32, s32, s32);
extern "C" s32 func_004F9730(s32, s32);
extern "C" s32 func_004FA2E0(s32);
extern "C" s32 func_004F8B80(S8B80* s, s32 p1, s32 p2, s32 p3) {
    switch (s->st) {
    case 0:
        if (func_004F95D0(s->a, p1, 1, 0)) {
            s->st = func_004FA2E0(s->a) ? 1 : 3;
        }
        break;
    case 1:
        if (func_004F9900(s->a, p2, p3, 0)) {
            s->st = func_004FA2E0(s->a) ? 2 : 3;
        }
        break;
    case 2:
        if (func_004F9730(s->a, 0)) s->st = 3;
        break;
    case 3:
        s->st = 0;
        return 1;
    }
    return 0;
}
