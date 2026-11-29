#include "common.h"
struct Obj { char pad[0x10]; };
extern Obj D_00874C40[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_00897CC0[];
struct Mgr { u8 b0; char pad[3]; s32 w4; };
extern Mgr D_00874A00[];
extern Mgr* D_00873264;
extern s8 D_00872C2C;
extern char D_00897CF0[];
extern "C" const u8 D_00873760 __attribute__((section(".sdata")));
extern s32 D_00873810;
struct R8 { char pad[8]; u32 w8; };
struct S45 {
    char pad0[4];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    char pad5[0x6C - 5];
    s32 w6C;
    char pad70[0xC];
    s32 w7C;
};
extern "C" void func_000E1670(void* o);
extern "C" void func_000E16E0();
extern "C" void func_002C2510(void* o);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void* o, void* f, void* d);
extern "C" R8* func_000E19A0(void*);
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern "C" void func_002C5000(s32, s32, s32, s32);
extern "C" void func_0045D7B0(S45*);
extern "C" void func_0045CD40(S45* s) {
    D_00873810 = 0;
    if (D_00873760) {
        if (s->f2) return;
        if (!D_00872CC0) {
            if (!D_00872C34) {
                func_000E1670(D_00874C40);
                func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897CC0);
                D_00872C34 = 1;
            }
            D_00872CC0 = D_00874C40;
        }
        if (!(func_000E19A0(D_00872CC0)->w8 & 1)) return;
        func_002C5C30(0x304A9, 0x10, 1, 0);
        s32 h = s->w6C;
        if (h >= 0) {
            if (!D_00873264) {
                if (!D_00872C2C) {
                    func_002C2510(D_00874A00);
                    func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CF0);
                    D_00872C2C = 1;
                }
                D_00873264 = D_00874A00;
            }
            Mgr* m = D_00873264;
            if (m && m->b0 && m->w4) func_002C5000(m->w4, h, -1, -1);
            s->w6C = -1;
        }
        func_0045D7B0(s);
    } else {
        s->w7C++;
    }
}
