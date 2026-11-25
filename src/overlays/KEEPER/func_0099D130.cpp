#include "common.h"
struct T { u8 p0[4]; u16 unk4; };
extern "C" bool func_0099D130(T* s) {
    return (s->unk4 & 1) == 0;
}
