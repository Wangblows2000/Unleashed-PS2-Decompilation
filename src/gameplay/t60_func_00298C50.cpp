#include "common.h"
struct S { char p0[0x1B8]; int f1B8; int f1BC; u8 f1C0; char p1[0x208 - 0x1C1]; u8 f208; char p2[3]; f32 f20C; char p3[0x220 - 0x210]; int f220; int f224; char p4[4]; u8 f22C; };
extern "C" void func_00297BE0(S* s, int m);
extern "C" void func_00298C50(S* s, int id, u8 on) {
    s32 m = s->f1BC == id;
    if (m) {
        int o = on;
        if (!o && m) s->f1B8 = 0;
        if (s->f1C0 != o) {
            s->f1C0 = on;
            s->f22C = 0;
            func_00297BE0(s, 2);
            if (s->f1C0 == 0) {
                s->f220 = 0;
                s->f224 = 0;
                s->f208 = 0;
                s->f20C = 1.0f;
            }
        }
    }
}
