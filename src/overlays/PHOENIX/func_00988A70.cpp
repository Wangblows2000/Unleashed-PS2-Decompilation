#include "common.h"
struct O { u8 unk0[0xA98]; s32 unkA98; s32 unkA9C; };
extern "C" void func_0023B100(O*, void*, s32, s32);
extern "C" void func_00990960(O*, s32);
extern "C" void func_00990AC0(O*);
extern "C" void func_00988A70(O* s, void* o) {
    func_0023B100(s, o, s->unkA98, 0);
    func_0023B100(s, o, s->unkA9C, 0);
    if (o) {
        func_00990960(s, 0x84);
    } else {
        func_00990AC0(s);
        func_00990960(s, 0x89);
    }
}
