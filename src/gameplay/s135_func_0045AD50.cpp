#include "common.h"
struct S135Rec { u32 a; u32 b; s32 c; s32 d; s32 e; };
struct S135In { char pad[0xF0]; void* fF0; };
struct S135Obj { char pad[0x18]; f32 f18; char pad2[0xEC]; S135In* f108; };
static const S135Rec s135_tbl[18] = {
{0, 4, 0, 25, 10},
{1000, 5, 1, 22, 7},
{2500, 3, 2, 26, 11},
{7500, 6, 3, 23, 8},
{10000, 2, 0, 0, 0},
{12500, 7, 4, 21, 6},
{15000, 1, 0, 0, 0},
{17500, 0, 0, 0, 0},
{20000, 2, 1, 0, 0},
{25000, 1, 1, 0, 0},
{30000, 0, 1, 0, 0},
{36000, 8, 5, 24, 9},
{42000, 2, 2, 0, 0},
{48000, 1, 2, 0, 0},
{54000, 0, 2, 0, 0},
{60000, 2, 3, 0, 0},
{66000, 1, 3, 0, 0},
{72000, 0, 3, 0, 0},
};
extern u8 D_008722B8;
extern "C" char D_007FBC60[];
extern "C" char D_007FBDE0[];
extern "C" char D_007FBDF0[];
extern "C" void func_00681230(void*, void*, s32);
extern "C" void func_00218A70(void*, void*, void*, s32);
extern "C" void func_0045AD50(S135Obj* self, s32 n) {
    char buf[0x20];
    u32 i;
    func_00681230(buf, D_007FBC60, n + 1);
    for (i = 0; i < 18; i++) {
        S135Rec r = s135_tbl[i];
        u32 k = r.b;
        if (k >= 3) k = 3;
        if ((s32)k == n) {
            if ((f32)r.a <= self->f18) {
                s32 s0 = r.c + 1;
                func_00218A70(self->f108->fF0, buf, D_007FBDE0, s0);
                if (D_008722B8) {
                    func_00218A70(self->f108->fF0, buf, D_007FBDF0, s0);
                }
            }
        }
    }
}
