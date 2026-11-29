#include "common.h"
struct GA { u64 f0 : 1; u64 r1 : 31; u64 f32 : 12; u64 r2 : 20; };
struct GB { u64 r0 : 35; u64 f35 : 2; u64 r1 : 27; };
struct Ent { char p0[0x10]; GA a; GB b; char p20[0x2C]; u32 f4C; };
struct Tbl { s32 n0; s32 idx; u64 v[1]; };
extern "C" s32 D_00873E04;
extern "C" u32 D_00873DC4;
extern "C" u64 D_008728A8;
extern "C" char D_0089CC80[];
extern "C" char* D_00873D88;
extern "C" s32 D_00873D8C;
extern "C" int (*D_00873D48)(Ent** p, int n);
extern "C" s32 D_00873D90;
extern "C" s32 D_00873D94;
extern "C" u64 D_00873DA8;
extern "C" u64 D_00873DB8;
extern "C" u64 D_00768CA8[];
extern "C" Tbl D_00768C80[];
extern "C" s32 D_00873E00;
extern "C" s32 D_00873DB0;
extern "C" s32 D_00873DD0;
extern "C" s32 D_00873DD4;
extern "C" void func_00538270(char* p, int i, int r, u64 v);
extern "C" s32 func_005381A0(char* p, int n, int i);
extern "C" void func_00538210(s32 a);
extern "C" s32 func_005371A0(int a);
extern "C" void func_00525760(int mode, int f) {
    D_00873E04 = 0;
    if (f == 1) {
        D_00873DC4 = 0x40;
        func_00538270(D_0089CC80, D_00873E04++, 0x42, D_008728A8);
    } else {
        D_00873DC4 = 0;
    }
    if (mode == 2) {
        Ent* p = (Ent*)(*(char**)(D_00873D88 + 4) + D_00873D8C * 0x50);
        if (D_00873D48 && D_00873D90) {
            if (D_00873D48(&p, 1) == 2) func_00538270(D_0089CC80, D_00873E04++, 0x3F, 0);
            D_00873D90 = 0;
        }
        GA a = p->a;
        GB b = p->b;
        if (!(p->f4C & 0x1000)) {
            a.f0 = 1;
            a.f32 = 0;
        }
        if (D_00873D94 == 0) b.f35 = 0;
        else b.f35 = 1;
        func_00538270(D_0089CC80, D_00873E04++, 0x3B, (u64)0x80 << 32);
        func_00538270(D_0089CC80, D_00873E04++, 0x14, *(u64*)&a);
        func_00538270(D_0089CC80, D_00873E04++, 0x6, *(u64*)&b);
        func_00538270(D_0089CC80, D_00873E04++, 0x8, D_00873DA8);
        D_00873DB8 = (u32)(D_00873DC4 | 0x18);
    } else {
        D_00873DB8 = (u32)(D_00873DC4 | 0x8);
    }
    func_00538270(D_0089CC80, D_00873E04++, 0x1B, D_00873DB8);
    func_00538270(D_0089CC80, D_00873E04++, 0x47, D_00768CA8[0]);
    func_00538270(D_0089CC80, D_00873E04++, 0x4E, ((u64*)D_00768C80)[D_00768C80[0].idx + 1]);
    D_00873E00 = func_005381A0(D_0089CC80, 0xA0, D_00873E04);
    func_00538210(D_00873E00);
    D_00873DB0 = mode;
    D_00873DD0 = func_005371A0(0);
    D_00873DD4 = 0;
}
