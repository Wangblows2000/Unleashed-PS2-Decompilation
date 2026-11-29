#include "common.h"
struct A { char pad[4]; char* x4; };
struct B { u32 fl; u32 mode; char pad[0x1C - 8]; s32 x1C; char pad2[0x24 - 0x20]; void* x24; };
extern "C" s32 func_0051CA60(void* p, s32 q, void* r);
extern "C" void func_0051C890(void* p, s32 q, void* r);
extern "C" void func_0051C900(void* p, s32 q, void* r);
extern "C" void func_0051C500(void* p, s32 q, void* r);
extern "C" void func_0051B010(void* p, s32 q, void* r);
extern "C" void func_0051A4F0(void* p, s32 q, void* r);
extern "C" void func_0051A7E0(void* p, s32 q, void* r);
extern "C" void func_00530D40(A* a, B* b) {
    char* x = a->x4;
    s32 q;
    u32 fl = b->fl;
    void* p = b->x24;
    q = b->x1C;
    if (fl & 0x40000) {
        char* r = x + 0x4C;
        switch (b->mode & 0xE77) {
        case 1: break;
        case 2: func_0051C900(p, q, r); break;
        case 4: func_0051C890(p, q, r); break;
        case 0x40: if (!func_0051CA60(p, q, r)) return; break;
        }
    } else if (fl & 0x80000) {
        char* r = x + 0x4C;
        switch (b->mode & 0xE77) {
        case 1: break;
        case 2: func_0051A7E0(p, q, r); break;
        case 4: func_0051A4F0(p, q, r); break;
        case 0x10: func_0051B010(p, q, r); break;
        case 0x20: func_0051C500(p, q, r); break;
        }
    }
}
