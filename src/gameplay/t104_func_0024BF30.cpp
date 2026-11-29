#include "common.h"
struct E { s16 a; s16 b; u16 c; u16 d; };
extern "C" E D_0075D590[];
extern "C" void func_0025F890(char* p, s32 id, s32 f);
extern "C" s32 func_002F3630(void* p, s32 id);
extern "C" void func_0024C230(char* s, s32 v);
extern "C" void func_00253AA0(char* p);
extern "C" void func_003EBB80(char* p, s32 v);
#define F(T, o) (*(T*)(s + (o)))
extern "C" s32 func_0024BF30(char* s, s32 id, s32 force) {
    F(u16, 0x40C) = F(u16, 0x438);
    F(u16, 0x40E) = F(u16, 0x43A);
    if (id < 0xA9) {
        if (F(E*, 0x430) != 0 && F(E*, 0x430)->a == id && !force) return 0;
        F(E*, 0x430) = &F(E, 0x434);
        F(E, 0x434).a = D_0075D590[id].a;
        F(E, 0x434).b = D_0075D590[id].b;
        F(E, 0x434).c = D_0075D590[id].c;
        F(E, 0x434).d = D_0075D590[id].d;
    } else if (id < F(s32, 0x3AC)) {
        F(E*, 0x430) = &F(E, 0x434);
        F(E, 0x434).a = D_0075D590[0].a;
        F(E, 0x434).b = D_0075D590[0].b;
        F(E, 0x434).c = D_0075D590[0].c;
        F(E, 0x434).d = D_0075D590[0].d;
        F(E, 0x434).b = -1;
        F(E, 0x434).c = 0;
    } else {
        F(E*, 0x430) = 0;
    }
    func_0025F890(s + 0x860, id, (F(E*, 0x430)->c & 1) != 0);
    F(s32, 0x264C) = 0x10000;
    F(s32, 0x3B0) = 1;
    F(s32, 0x3B4) = -1;
    F(u8, 0x383) = 0;
    F(u8, 0x384) = 0;
    F(s32, 0x408) = 0;
    F(s32, 0x42C) = 0;
    if (F(void*, 0x564) != 0) func_0024C230(s, func_002F3630(F(void*, 0x564), id));
    else F(s32, 0x428) = 0;
    F(u8, 0x265D) = 0;
    func_00253AA0(s + 0x1E00);
    F(s32, 0x2658) = 0;
    func_003EBB80(s + 0x2E8C, 0);
    func_003EBB80(s + 0x2E80, 0);
    F(s8, 0x39B) = -1;
    F(u8, 0xAA1) = 0;
    return 1;
}
