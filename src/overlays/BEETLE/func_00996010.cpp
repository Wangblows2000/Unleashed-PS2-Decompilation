#include "common.h"
struct T { u8 p0[0x5C]; s32 unk5C; };
extern "C" s32 func_00164070(T* s);
extern "C" void func_00996010(T* s) {
    s->unk5C = func_00164070(s);
}
