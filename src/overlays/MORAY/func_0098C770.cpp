#include "common.h"
struct E { u8 p[0x290]; u8 u290; };
struct O { u8 p[4]; u16 h4; };
struct S { u8 p[0xDE8]; O* wDE8; E* e[4]; };
extern "C" void func_0099B860(O*, s32);
extern "C" void func_0098C770(S* s) {
    u8 n;
    O* o = s->wDE8;
    if (o) {
        if (o->h4 & 1) {
            s->wDE8 = 0;
        } else {
            n = 0;
            for (u8 i = 0; i < 4; i++) {
                if (s->e[i] && s->e[i]->u290 != 2) n++;
            }
            switch (n) {
            case 0: func_0099B860(o, 3); break;
            case 1: func_0099B860(o, 2); break;
            case 2: func_0099B860(o, 1); break;
            case 3: func_0099B860(o, 1); break;
            case 4: func_0099B860(o, 0); break;
            }
        }
    }
}
