#include "common.h"
struct T { u8 p0[0x994]; u32 unk994; };
extern "C" bool func_00998B80(T* s, u32 v) {
    return s->unk994 == v;
}
