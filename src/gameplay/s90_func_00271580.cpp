#include "common.h"
extern "C" {
void func_0024BF30(void* b, int c, int d);
s32 func_0024C400(void* b);
s32 func_0024FD10();
void func_002C1FC0(void* a, int b, int c);
void func_00403A50(void* a, int b, int c, int d);
void func_00250BC0(void* b);
void func_002725B0(void* a, void* b);
}
struct S90G { char pad[0x164]; s32 v; };
extern S90G* D_00872F48;
extern void* D_00873260;
extern void* D_008735EC;
extern f32 D_00870190;
struct S90A { char p0[8]; s32 f8; char pc[0x18]; f32 f24; char p28[0x2C]; u8 f54; char p55[0xEB]; f32 f140; char p144[4]; f32 f148; };
struct S90B { char p[0x37C]; u8 f37c; char p37d[0x19]; u8 f396; char p397[0x49]; f32 f3e0; char p3e4[0x10CC]; f32 f14b0; };
extern "C" void func_00271580(S90A* a, S90B* b) {
    if (a->f8 == 0) {
        a->f8 = a->f8 + 1;
        a->f24 = 0;
        if (!b->f37c && b->f14b0 > 5.0f) {
            func_0024BF30(b, 0xA2, 0);
        } else {
            switch (func_0024C400(b)) {
            case 0x25: case 0x27: case 0x26: case 0x28:
                break;
            default:
                func_0024BF30(b, 0x27, 0);
                break;
            }
        }
        if (D_00872F48->v < 2) {
            func_002C1FC0(D_00873260, 0x5A, 0);
        } else if (!func_0024FD10()) {
            func_00403A50(D_008735EC, 0, 1, -1);
        }
        func_00250BC0(b);
    } else {
        if (a->f24 > D_00870190) b->f396 = 1;
    }
    if (a->f54) func_002725B0(a, b);
    a->f24 = a->f24 + b->f3e0;
    a->f140 = 0;
    a->f148 = 0;
}
