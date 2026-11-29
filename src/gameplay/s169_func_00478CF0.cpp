#include "common.h"
struct S { char pad[0x184]; s32 f184; char pad2[0x18C - 0x188]; u8 b18C; char pad3[0x194 - 0x18D]; s32 f194; };
extern "C" void func_004799B0(S*);
extern "C" void func_00478CF0(S* s) {
    switch (s->f184) {
    case 0:
        s->b18C = 0;
        s->f184++;
        break;
    case 1:
        if (s->b18C == 1) {
            s->f194 = 0;
            func_004799B0(s);
        }
        break;
    }
}
