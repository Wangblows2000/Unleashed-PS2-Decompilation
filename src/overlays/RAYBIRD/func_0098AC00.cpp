#include "common.h"
struct M { u8 p[0x70]; f32 f70; };
struct S { u8 p0[0x994]; u32 w994; u8 p1[0xAC4 - 0x998]; M* wAC4; };
extern "C" void func_00447460(M*, f32);
extern "C" void func_00987850(S*);
extern "C" void func_00988350(S*);
extern "C" void func_00988590(S*);
extern "C" void func_00988920(S*);
extern "C" void func_00988E40(S*);
extern "C" void func_00989900(S*);
extern "C" void func_0098A040(S*);
extern "C" void func_0098A3F0(S*);
extern "C" void func_0098AC00(S* s) {
    M* m = s->wAC4;
    if (!(m->f70 <= -1.0f)) func_00447460(m, 1.0f + m->f70);
    switch (s->w994) {
    case 0: func_00987850(s); break;
    case 1: func_00988350(s); break;
    case 2: func_00988590(s); break;
    case 3: func_00988920(s); break;
    case 4: func_00988E40(s); break;
    case 5: func_00989900(s); break;
    case 6: func_0098A040(s); break;
    case 7: func_0098A3F0(s); break;
    }
}
