#include "common.h"
extern "C" u32 D_0089C934[];
extern "C" s32 D_0089C900[];
extern "C" s32 D_0089C940[];
extern "C" u32 D_0089C954[];
extern "C" s32* D_0076AF30[];
extern "C" s32* D_0076A2B0[];
extern "C" void func_00536110(s32 v);
extern "C" void func_005371F0(void);
extern "C" void func_00537220(s32 a, s32 b, s32 c);
struct S523060 { u32 n0; s32 n4; s32 n8; };
struct A523060 { s32 p0; S523060* s; };
extern "C" void func_00523060(A523060* a) {
    S523060* s = a->s;
    u32 v = s->n0;
    if ((D_0089C934[0] & 0x1C000) != 0x1C000) {
        if (D_0089C900[0] != 0 && D_0089C940[0] != 0) D_0089C934[0] |= 0x2000;
        u32 k = D_0089C934[0]; k |= (v & 3) << 11; k |= (v & 8) << 28;
        if (D_0089C954[0] != k) {
            D_0089C954[0] = k;
            s32* tab;
            if (k & 0x80000000) tab = D_0076AF30[(k & 0x3FF00) >> 8];
            else tab = D_0076A2B0[k >> 8];
            func_00536110(tab[k & 0x7F]);
        }
    }
    func_005371F0();
    func_00537220(s->n8, *(volatile s32*)&s->n4, 1);
}
