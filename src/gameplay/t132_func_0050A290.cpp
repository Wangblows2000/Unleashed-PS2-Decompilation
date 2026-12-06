#include "common.h"
extern "C" s32 D_00873A0C;
extern "C" char D_00816580[];
extern "C" s32 func_00420340(void);
extern "C" void func_00420350(s32);
extern "C" s32 func_004FAA80(s32);
extern "C" s32 func_004FA9A0(s32);
extern "C" u8* func_004FA790(void);
extern "C" s32 func_004FD360(s32, s32);
extern "C" s32 func_006FF080(s32);
extern "C" void func_00513B40(void*, s32);
extern "C" void func_005142D0(void*, s32);
extern "C" void func_003E83D0(void*);
extern "C" void func_003E84E0(void*);
extern "C" void func_0046E9B0(void*, s32);
extern "C" void func_0046EA20(void*, s32);
extern "C" void Mainframe_PlayAnimation(void*, void*);
struct W { char pad[0x98]; s32 mode; char pad2[0x101 - 0x9C]; u8 flag; };
struct O { char pad[0x50]; W* w; };
extern "C" void func_0050A290(O* o, s32 mode) {
    o->w->flag = 0;
    o->w->mode = mode;
    switch (mode) {
    case 0:
        func_00420350(func_00420340());
        if (func_004FAA80(0) || func_004FAA80(1)) {
            func_00513B40(o->w, 3);
        } else if (func_006FF080(func_004FD360(D_00873A0C, -1))) {
            func_00513B40(o->w, 4);
        } else {
            func_00513B40(o->w, 0xE);
        }
        func_005142D0(o->w, 0);
        func_003E83D0(o->w);
        func_0046E9B0(o->w, 9);
        func_0046EA20(o->w, 9);
        Mainframe_PlayAnimation(o->w, D_00816580);
        break;
    case 1:
        if (*func_004FA790()) {
            func_00513B40(o->w, 5);
            func_005142D0(o->w, 0);
            func_0046E9B0(o->w, 1);
            func_0046EA20(o->w, 1);
            Mainframe_PlayAnimation(o->w, D_00816580);
        } else if (func_004FA9A0(0) || func_004FA9A0(1)) {
            func_00513B40(o->w, 0x17);
            func_005142D0(o->w, 9);
            func_003E84E0(o->w);
            func_0046E9B0(o->w, 1);
            func_0046EA20(o->w, 1);
            Mainframe_PlayAnimation(o->w, D_00816580);
        } else {
            func_00513B40(o->w, 0x18);
        }
        break;
    case 2:
        if (*func_004FA790()) {
            func_00513B40(o->w, 7);
            func_005142D0(o->w, 0);
            func_0046E9B0(o->w, 1);
            func_0046EA20(o->w, 1);
            Mainframe_PlayAnimation(o->w, D_00816580);
        } else if (func_004FA9A0(0) || func_004FA9A0(1)) {
            func_00513B40(o->w, 0x17);
            func_005142D0(o->w, 9);
            func_003E84E0(o->w);
            func_0046E9B0(o->w, 1);
            func_0046EA20(o->w, 1);
            Mainframe_PlayAnimation(o->w, D_00816580);
        } else {
            func_00513B40(o->w, 0x18);
        }
        break;
    case 3:
        func_00513B40(o->w, 0xB);
        func_005142D0(o->w, 0);
        func_0046E9B0(o->w, 1);
        func_0046EA20(o->w, 1);
        Mainframe_PlayAnimation(o->w, D_00816580);
        break;
    }
}
