#include "common.h"
extern "C" {
extern void* D_00873A0C;
int func_004FD210(void* p);
void func_004FAB60(void* s);
void func_004FBF00(void* s);
void* func_004FD360(void* p, int n);
void func_006FF040(void* p);
void func_004FBE00(void* s, int n);
void func_004FBE40(void* s, int n);
int func_004FD220(void* p);
}
struct S { char pad[0x18]; u32 fl; char pad1[4]; u8 busy; };
extern "C" void func_004FAE10(S* s) {
    int r = func_004FD210(D_00873A0C);
    func_004FAB60(s);
    if (s->busy) return;
    switch (r) {
    case -0x6E:
        break;
    case 0:
        func_004FBF00(s);
        break;
    case -0x1E:
    case -0x78:
        func_006FF040(func_004FD360(D_00873A0C, -1));
        func_004FBE00(s, 0);
        break;
    case -0x8C:
        func_004FBE00(s, 1);
        break;
    case -0x82:
        func_004FBE40(s, 2);
        break;
    case -0x50:
        if (s->fl & 0xF0000) {
            func_004FBE40(s, 0xC);
        } else if (func_004FD220(D_00873A0C)) {
            func_004FBE00(s, 3);
        } else {
            func_004FBE40(s, 4);
        }
        break;
    case -0x5A:
        func_004FBE40(s, 4);
        break;
    case -0x3C:
        func_004FBE40(s, 5);
        break;
    case -0xA:
        func_004FBE40(s, 0xC);
        break;
    case -0x14:
        func_004FBE40(s, 0xC);
        break;
    case -0x28:
        func_004FBE40(s, 0xC);
        break;
    case -0x96:
        func_004FBE40(s, 0xC);
        break;
    case -0x46:
        func_004FBE40(s, 0xC);
        break;
    case -0xA0:
        func_004FBE40(s, 0xC);
        break;
    case -0x64:
    default:
        func_004FBE40(s, 0xC);
        break;
    }
}
