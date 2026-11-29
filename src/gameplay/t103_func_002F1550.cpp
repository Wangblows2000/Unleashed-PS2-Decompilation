#include "common.h"
struct P { char pad[0x1350]; f32 f1350; char pad2[0x1394 - 0x1354]; f32 f1394; };
struct S { s8 b0, b1, b2, b3, b4; char pad[3]; f32 t8; f32 fC; char padC[0xC]; f32 f1C; char pad1C[0xC]; s32 cnt; };
extern "C" s32 func_002F1720(void* p, void* q);
extern "C" void func_002F1700(S* s);
extern "C" void func_002F1550(S* s, P* p, void* b, void* a, s32 flag, f32 dt) {
    s32 r1 = func_002F1720(&s->fC, a);
    s32 r2 = func_002F1720(&s->f1C, b);
    s->b1 = 3;
    if (r1 != 0 || r2 != 0 || flag != 0) {
        if (flag != 0 || (r1 == 1 && r2 == 1)) {
            s->b1 = 2; s->b0 = 2; s->b2 = 2; s->b3 = 0;
            s->cnt++;
        } else if (r1 != 0) {
            if (s->f1C < p->f1350) {
                s->b1 = 2; s->b0 = 2; s->b3 = 1;
            } else {
                s->b1 = 0; s->b0 = 0; s->b3 = 0;
                s->cnt++;
            }
            s->b2 = 0;
        } else if (r2 != 0) {
            if (s->fC < p->f1350) {
                s->b1 = 2; s->b0 = 2; s->b3 = 1;
            } else {
                s->b1 = 1; s->b0 = 1; s->b3 = 0;
                s->cnt++;
            }
            s->b2 = 1;
        }
        s->t8 = 0.0f;
    } else {
        s->t8 = s->t8 + dt / 60.0f;
        if (s->t8 > p->f1394) func_002F1700(s);
    }
    s->b4 = s->b0;
}
