#include "common.h"
struct O { u8 unk0[0xD08]; s32 unkD08; };
extern "C" void func_009896A0(O*);
extern "C" void func_00989740(O*);
extern "C" void func_00989870(O*);
extern "C" void func_00989630(O* s) {
    switch (s->unkD08) {
    case 0: func_009896A0(s); break;
    case 1: func_00989740(s); break;
    case 2: func_00989870(s); break;
    }
}
