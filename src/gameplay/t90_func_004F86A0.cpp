#include "common.h"
struct O {
    void* u0; char p4[4]; s32 state; char pC[8]; char m14[0x714 - 0x14];
    s32 u714; u16 u718; char p71A[0x740 - 0x71A]; s32 u740;
};
extern "C" s32 func_004F8D90(O*, void*);
extern "C" s32 func_004FA060(void*, s32);
extern "C" s32* func_004FA360(void*);
extern "C" s32 func_004F7270(s32);
extern "C" void func_004F88E0(O*);
extern "C" void func_004F86A0(O* s) {
    switch (s->state) {
    case 0:
        s->state = 1;
    case 1:
        if (func_004F8D90(s, s->m14)) {
            u16 f = s->u718;
            if (f & 0x40) {
                s->state = 3;
            } else if (!(f & 1)) {
                s->u714 = -0x78;
                s->state = 4;
            } else if (f & 2) {
                s->u714 = -0x82;
                s->state = 4;
            } else if (f & 4) {
                s->u714 = -0x96;
                s->state = 4;
            } else {
                s->state = 2;
            }
        }
        break;
    case 2:
        s->u740 = 6;
        if (func_004FA060(s->u0, 0)) s->state = 3;
        break;
    case 3:
        s->u714 = func_004F7270(*func_004FA360(s->u0));
        if (s->u714 == -0x78) s->u714 = -0xA0;
    case 4:
        s->u740 = 0;
        func_004F88E0(s);
        break;
    }
}
